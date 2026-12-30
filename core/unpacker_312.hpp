#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp311::unpack312 {
inline constexpr std::uint32_t kDictSize = 0x01000000u;
inline constexpr unsigned kLc = 3u;
inline constexpr unsigned kLp = 0u;
inline constexpr unsigned kPb = 2u;
inline constexpr std::size_t kDefaultMaxOutput = 0x04000000u;
inline constexpr std::uint32_t kSectionCount = 12u;
inline constexpr bool kRelocTableStaticallyExtracted = false;
inline constexpr bool kRuntimePointerTableRecovered = false;
struct SectionStream {
    const char* binary;
    const char* name;
    std::uint32_t dst_rva;
    std::uint32_t virtual_size;
    std::uint32_t stream_rva;
    std::uint32_t stream_file_off;
    std::uint8_t prebyte;
    bool eos;
    std::uint32_t lzma_out_len;
    std::uint32_t compressed_used;
    bool exact_after_reloc;
    bool pure_lzma_exact;
    std::uint32_t reloc_qwords;
    std::uint32_t residual_bytes;
    std::uint32_t residual_ranges;
    const char* lzma_out_sha256;
    const char* truncated_sha256;
    const char* applied_sha256;
    const char* final_sha256;
};
struct BinaryStatus {
    const char* binary;
    const char* exe;
    const char* payload_section;
    std::uint32_t zero_raw_sections;
    std::uint32_t streams;
    std::uint32_t eos_streams;
    std::uint32_t pure_lzma_exact;
    std::uint32_t exact_after_reloc;
    std::uint32_t residual_sections;
    std::uint64_t stream_bytes;
    std::uint64_t lzma_out_bytes;
    std::uint64_t section_vbytes;
    std::uint64_t reloc_qwords;
    std::uint64_t residual_bytes;
    std::uint64_t residual_ranges;
    std::uint64_t payload_rva;
    std::uint64_t payload_raw_ptr;
    std::uint64_t runtime_base;
    std::uint64_t relocation_delta;
    const char* disk_sha256;
    const char* flat_sha256;
};
struct StatusRow {
    const char* item;
    const char* status;
    const char* detail;
};
const std::vector<SectionStream>& sections() noexcept;
const SectionStream* find_section(const char* binary, const char* name) noexcept;
const BinaryStatus* binary_status(const char* binary) noexcept;
const std::vector<StatusRow>& status_table();
std::uint64_t total_stream_bytes() noexcept;
std::uint64_t total_lzma_out_bytes() noexcept;
std::uint64_t total_reloc_qwords() noexcept;
bool unpack_section(const std::uint8_t* payload, std::size_t payload_size, std::size_t stream_off, std::vector<std::uint8_t>& out, std::size_t max_out = kDefaultMaxOutput, std::size_t* consumed = nullptr, std::string* err = nullptr);
bool unpack_section(const std::vector<std::uint8_t>& payload, std::size_t stream_off, std::vector<std::uint8_t>& out, std::size_t max_out = kDefaultMaxOutput, std::size_t* consumed = nullptr, std::string* err = nullptr);
bool apply_base_relocations(std::uint8_t* data, std::size_t size, const std::uint32_t* offsets, std::size_t count, std::uint64_t delta, std::string* err = nullptr);
bool apply_base_relocations(std::vector<std::uint8_t>& data, const std::vector<std::uint32_t>& offsets, std::uint64_t delta, std::string* err = nullptr);
void fit_section_bytes(std::vector<std::uint8_t>& data, std::uint32_t virtual_size);
}
