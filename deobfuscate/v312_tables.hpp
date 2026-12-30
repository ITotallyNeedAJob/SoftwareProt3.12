#pragma once
#include "v312_evidence.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace v312 {
struct SectionView {
std::string name;
std::uint32_t rva = 0u;
std::uint32_t vsize = 0u;
std::uint32_t raw_ptr = 0u;
std::uint32_t raw_size = 0u;
std::uint32_t characteristics = 0u;
};
struct MaterializedImage {
std::vector<std::uint8_t> bytes;
std::vector<SectionView> sections;
std::uint32_t image_base_preferred = 0u;
std::uint32_t size_of_image = 0u;
std::size_t disk_size = 0u;
std::string disk_sha256;
std::string flat_sha256;
std::uint32_t relocs_applied = 0u;
std::array<std::uint32_t, kStreamCount> stream_out_len{};
std::array<std::uint32_t, kStreamCount> stream_consumed{};
};
struct V312Table {
bool loaded = false;
int interp = 0;
std::uint32_t table_rva = 0u;
std::string section;
std::array<std::uint32_t, kSelectorCount> entries{};
std::array<std::uint32_t, kSelectorCount> handlers{};
std::uint32_t distinct_handlers = 0u;
std::uint32_t null_entries = 0u;
std::array<std::uint32_t, 4u> handler_sections{};
std::string sha256;
bool evidence_matched = false;
std::uint32_t handler_rva(std::uint8_t selector) const noexcept {
return handlers[selector];
}
};
struct TableSet {
bool loaded = false;
std::array<V312Table, 2u> tables{};
std::vector<std::uint32_t> scan_candidates;
std::size_t total_entries = 0u;
};
std::string sha256_hex(const std::uint8_t* data, std::size_t size);
std::string hex32(std::uint32_t value);
bool read_binary_file(const std::string& path, std::vector<std::uint8_t>* out,
std::string* error);
const char* section_of_rva(std::uint32_t rva) noexcept;
bool rva_in_text(std::uint32_t rva) noexcept;
bool rva_in_vmp0(std::uint32_t rva) noexcept;
bool rva_in_vmp2(std::uint32_t rva) noexcept;
bool rva_in_exec_band(std::uint32_t rva) noexcept;
bool materialize_out_testapp(const std::string& path, MaterializedImage* out,
std::string* error);
std::vector<std::uint32_t> scan_table_candidates(const MaterializedImage& image);
bool validate_table_at(const MaterializedImage& image, std::uint32_t base_rva,
int interp, V312Table* out, std::string* error);
bool extract_tables_v312(const MaterializedImage& image, TableSet* out,
std::string* error);
}
