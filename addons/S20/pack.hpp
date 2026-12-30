#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp311::packer {
enum class RegionKind : unsigned { Encrypted = 0u, Plaintext = 1u };
struct SectionSpec {
    std::string name;
    std::uint32_t rva;
    std::uint32_t virtual_size;
    std::uint32_t raw_size;
    std::uint32_t raw_ptr;
    std::uint32_t flags;
};
struct VariantSpec {
    std::uint32_t machine;
    std::uint64_t image_base;
    std::uint32_t entry_rva;
    std::uint32_t pe_offset;
    std::uint32_t optional_offset;
    std::uint32_t section_table_offset;
    std::uint32_t size_of_image;
    std::uint32_t size_of_headers;
    std::uint32_t section_alignment;
    std::uint32_t file_alignment;
    std::uint32_t section_count;
    const SectionSpec* sections;
    const char* payload_name;
    const char* label;
};
struct PayloadRegion {
    std::uint32_t file_offset;
    std::uint32_t dest_rva;
    std::uint32_t key_offset;
    RegionKind kind;
    std::vector<std::uint8_t> bytes;
};
struct PeInfo {
    std::uint32_t machine;
    std::uint32_t magic;
    std::uint64_t image_base;
    std::uint32_t entry_rva;
    std::uint32_t pe_offset;
    std::uint32_t optional_offset;
    std::uint32_t optional_size;
    std::uint32_t section_table_offset;
    std::uint32_t size_of_image;
    std::uint32_t size_of_headers;
    std::uint32_t section_alignment;
    std::uint32_t file_alignment;
    std::uint32_t section_count;
    std::vector<SectionSpec> sections;
};
struct XutAnchor {
    const char* name;
    std::uint32_t plaintext_rva;
    std::uint32_t size;
    std::uint32_t cipher_file_offset;
    std::uint32_t key_offset;
    std::uint8_t cipher_anchor;
    std::uint8_t plain_anchor;
    std::uint8_t key_anchor;
    const char* sha256;
};
std::vector<XutAnchor> evidence_anchors();
std::uint32_t evidence_payload_raw_ptr();
std::uint64_t evidence_keystream_size();
bool load_file(const std::string& path, std::vector<std::uint8_t>& data, std::string* err);
bool parse_pe(const std::vector<std::uint8_t>& file, PeInfo& out, std::string* err);
bool build_artifact_spec(const PeInfo& pe, VariantSpec& spec, std::vector<SectionSpec>& sections, std::string* err);
bool build_arbitrary_spec(const PeInfo& pe, std::size_t plaintext_size, std::size_t compressed_size, std::size_t file_size, VariantSpec& spec, std::vector<SectionSpec>& sections, std::uint32_t& dest_rva, std::uint32_t& payload_raw_ptr, std::uint32_t& region_delta, std::string* err);
bool apply_header_fixes(std::vector<std::uint8_t>& packed, const PeInfo& pe, const VariantSpec& spec, const std::vector<SectionSpec>& sections, std::string* err);
bool emit_payload(std::vector<std::uint8_t>& packed, const VariantSpec& spec, const std::vector<PayloadRegion>& regions, const std::vector<std::uint8_t>& key, std::string* err);
bool materialize_sections(const std::vector<std::uint8_t>& packed, const VariantSpec& spec, const std::vector<PayloadRegion>& regions, const std::vector<std::uint8_t>& key, std::vector<std::uint8_t>& image, std::string* err);
std::vector<std::uint8_t> rle_compress(const std::vector<std::uint8_t>& input);
bool rle_decompress(const std::vector<std::uint8_t>& input, std::size_t expected, std::vector<std::uint8_t>& output, std::string* err);
bool sha256(const std::uint8_t* data, std::size_t size, std::array<std::uint8_t, 32u>& out);
std::string hex_string(const std::array<std::uint8_t, 32u>& hash);
const SectionSpec* find_section(const VariantSpec& spec, const std::string& name);
bool anchored_decrypt_ok(const std::vector<std::uint8_t>& cipher, const std::vector<std::uint8_t>& key, const XutAnchor& anchor, std::string* err);
}
