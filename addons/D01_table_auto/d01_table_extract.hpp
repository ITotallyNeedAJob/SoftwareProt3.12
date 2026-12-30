#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace te {
constexpr std::size_t kSelectorCount = 256u;
constexpr std::uint32_t kClusterWindow = 0x200u;
struct Section {
    std::string name;
    std::uint32_t rva = 0u;
    std::uint32_t vsize = 0u;
    std::uint32_t raw_ptr = 0u;
    std::uint32_t raw_size = 0u;
    std::uint32_t characteristics = 0u;
    bool executable() const noexcept { return (characteristics & 0x20000000u) != 0u; }
    std::uint32_t span() const noexcept {
        return vsize > raw_size ? vsize : raw_size;
    }
};
struct Candidate {
    std::uint32_t base_rva = 0u;
    std::array<std::uint32_t, kSelectorCount> handlers{};
    std::uint32_t exec_hits = 0u;
    std::uint32_t distinct = 0u;
    std::uint32_t nulls = 0u;
    std::uint32_t distinct_gaps = 0u;
    bool idiom_backed = false;
};
struct VerifyReport {
    bool base_match = false;
    std::size_t compared = 0u;
    std::size_t order_matches = 0u;
    std::size_t set_matches = 0u;
    std::size_t mismatches = 0u;
    std::vector<std::pair<std::size_t, std::pair<std::uint32_t, std::uint32_t>>> first_diffs;
    std::string error;
};
class PEImage {
public:
    bool load_file(const std::string& path, std::string* error);
    bool adopt(std::vector<std::uint8_t> bytes, std::string* error);
    bool parse(std::string* error);
    std::uint32_t image_base() const noexcept { return image_base_; }
    std::uint32_t size_of_image() const noexcept { return size_of_image_; }
    void override_image_base(std::uint32_t base) noexcept { image_base_ = base; }
    bool memory_layout() const noexcept { return memory_layout_; }
    const std::vector<Section>& sections() const noexcept { return sections_; }
    const std::vector<std::uint8_t>& bytes() const noexcept { return bytes_; }
    bool rva_to_offset(std::uint32_t rva, std::size_t* offset) const;
    bool read_u32_rva(std::uint32_t rva, std::uint32_t* value) const;
    bool rva_in_exec(std::uint32_t rva) const noexcept;
    const Section* section_of_rva(std::uint32_t rva) const;
private:
    std::vector<std::uint8_t> bytes_;
    std::vector<Section> sections_;
    std::vector<std::uint8_t> exec_map_;
    std::uint32_t image_base_ = 0u;
    std::uint32_t size_of_image_ = 0u;
    std::uint32_t size_of_headers_ = 0u;
    bool memory_layout_ = false;
};
std::vector<std::uint32_t> detect_idiom_bases(const PEImage& image);
std::vector<std::uint32_t> detect_structural_bases(const PEImage& image);
bool verify_table(const PEImage& image, std::uint32_t base_rva, Candidate* out);
bool extract_tables(const PEImage& image, std::vector<Candidate>* out,
                    std::string* error);
const Candidate* select_base(const std::vector<Candidate>& tables,
                             std::uint32_t base_rva);
std::string to_canonical_json(const Candidate& table);
bool write_table_directory(const std::vector<Candidate>& tables,
                           const std::string& directory, std::string* error);
struct XutSection {
    std::string name;
    std::uint32_t plaintext_rva = 0u;
    std::uint32_t size = 0u;
    std::uint32_t cipher_file_offset = 0u;
    std::uint32_t key_offset = 0u;
    bool recovered = false;
};
struct XutManifest {
    std::vector<XutSection> sections;
};
bool load_xut_manifest(const std::string& path, XutManifest* out,
                       std::string* error);
bool materialize_xut(const std::vector<std::uint8_t>& protected_bytes,
                     const std::vector<std::uint8_t>& keystream,
                     const XutManifest& manifest, const PEImage& protected_image,
                     std::vector<std::uint8_t>* out, std::string* error);
bool load_map_expectation(const std::string& path, std::uint32_t* base_rva,
                          std::array<std::uint32_t, kSelectorCount>* handlers,
                          std::string* error);
VerifyReport compare_table(const Candidate& table, std::uint32_t expected_base,
                           const std::array<std::uint32_t, kSelectorCount>& expected);
bool read_binary_file(const std::string& path, std::vector<std::uint8_t>* out,
                      std::string* error);
bool write_text_file(const std::string& path, const std::string& text,
                     std::string* error);
bool write_binary_file(const std::string& path,
                       const std::vector<std::uint8_t>& bytes,
                       std::string* error);
struct MapExpectation {
    std::string path;
    std::uint32_t base_rva = 0u;
    std::array<std::uint32_t, kSelectorCount> handlers{};
};
struct ProvenTable {
    std::uint32_t base_rva = 0u;
    std::size_t order_matches = 0u;
    std::size_t set_matches = 0u;
    std::string map_path;
    Candidate table;
};
struct AutoResult {
    enum class Status { Fail, Proven };
    Status status = Status::Fail;
    std::string code;
    std::size_t candidates = 0u;
    std::vector<ProvenTable> proven;
};
bool validate_candidate(const PEImage& image, const Candidate& table);
bool load_map_directory(const std::string& directory, std::vector<MapExpectation>* out, std::string* error);
bool auto_extract(const PEImage& image, const std::vector<MapExpectation>& maps, AutoResult* out, std::string* error);
std::string auto_status_json(const AutoResult& result);
int auto_cli(const std::vector<std::string>& args, std::string* stdout_text, std::string* stderr_text);
}
