#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>
namespace vmsections {
constexpr std::size_t kOpcodeCount = 256;
constexpr std::uint32_t kTableBytes = kOpcodeCount * 4u;
constexpr std::size_t kSectionNameBytes = 8;
constexpr std::size_t kSectionHeaderBytes = 40;
enum class SectionRole : std::uint8_t {
    Original,
    VmCode0,
    VmData1,
    VmCode2,
    VmMapOnly,
    VmExternal,
};
enum class SeedTransform : std::uint8_t {
    C2A10,
    C2B01,
    C2B14,
    EvidenceOnly,
};
struct ByteView {
    const std::uint8_t* data = nullptr;
    std::size_t size = 0;
    constexpr ByteView() = default;
    constexpr ByteView(const std::uint8_t* p, std::size_t n) : data(p), size(n) {}
    bool empty() const noexcept { return size == 0 || data == nullptr; }
    bool contains(std::size_t off, std::size_t n) const noexcept {
        return data != nullptr && off <= size && n <= size - off;
    }
    std::uint8_t u8(std::size_t off) const noexcept {
        return contains(off, 1) ? data[off] : 0u;
    }
    std::uint16_t u16le(std::size_t off) const noexcept {
        if (!contains(off, 2)) return 0u;
        return static_cast<std::uint16_t>(data[off]) |
               static_cast<std::uint16_t>(data[off + 1] << 8);
    }
    std::uint32_t u32le(std::size_t off) const noexcept {
        if (!contains(off, 4)) return 0u;
        return static_cast<std::uint32_t>(data[off]) |
               (static_cast<std::uint32_t>(data[off + 1]) << 8) |
               (static_cast<std::uint32_t>(data[off + 2]) << 16) |
               (static_cast<std::uint32_t>(data[off + 3]) << 24);
    }
};
struct NameRecord {
    std::array<std::uint8_t, kSectionNameBytes> raw;
    SectionRole role;
    const char* text;
    const char* where;
};
struct PeSectionRecord {
    std::array<std::uint8_t, kSectionNameBytes> name;
    std::array<std::uint8_t, kSectionHeaderBytes> header;
    std::uint32_t va;
    std::uint32_t vs;
    std::uint32_t raw_size;
    std::uint32_t raw_ptr;
    std::uint32_t ch;
    SectionRole role;
    std::uint8_t pe_index;
};
struct PeRecord {
    const char* artifact;
    const char* file;
    const char* sha256;
    std::uint32_t size;
    std::uint16_t machine;
    std::uint32_t fa;
    std::uint32_t sa;
    std::uint32_t ib;
    std::uint32_t eop;
    std::uint32_t soh;
    std::uint32_t soi;
    std::uint8_t nsec;
    const PeSectionRecord* sections;
    std::uint8_t section_count;
};
struct MapRecord {
    const char* artifact;
    const char* file;
    const char* fixture_sha256;
    const char* section;
    std::uint32_t rva;
    std::uint32_t exec_hits;
    std::uint32_t distinct;
    std::uint32_t null_entries;
    bool accepted;
    bool math_ok;
    std::array<std::uint8_t, 64> first64;
    std::array<std::uint32_t, 8> handlers0_7;
    const std::uint8_t* full_table;
    std::size_t full_table_size;
};
struct StreamRecord {
    const char* artifact;
    const char* label;
    std::uint32_t seed;
    std::uint32_t head_rva;
    std::uint32_t stub_off;
    std::array<std::uint8_t, 32> head_bytes;
    std::array<std::uint8_t, 16> stub_bytes;
};
struct SeedPair {
    std::uint32_t seed;
    std::uint32_t expected_va;
    std::uint32_t head_rva;
    bool ok;
};
struct TransformRecord {
    const char* artifact;
    SeedTransform kind;
    const char* formula;
    std::uint32_t prologue_rva;
    std::array<std::uint8_t, 48> prologue_bytes;
    const SeedPair* pairs;
    std::size_t pair_count;
};
struct LengthRecord {
    std::uint8_t interpreter;
    std::uint8_t opcode;
    std::uint8_t length;
};
namespace evidence {
std::size_t pe_count();
const PeRecord& pe(std::size_t i);
std::size_t name_count();
const NameRecord& name(std::size_t i);
std::size_t map_count();
const MapRecord& map(std::size_t i);
std::size_t stream_count();
const StreamRecord& stream(std::size_t i);
std::size_t transform_count();
const TransformRecord& transform(std::size_t i);
const std::uint8_t* length_table_c2a10_i1();
const std::uint8_t* length_table_c2a10_i2();
std::size_t length_c2b06_count();
const LengthRecord& length_c2b06(std::size_t i);
}
struct PeSection {
    std::array<std::uint8_t, kSectionNameBytes> name{};
    std::uint32_t va = 0;
    std::uint32_t vs = 0;
    std::uint32_t raw_size = 0;
    std::uint32_t raw_ptr = 0;
    std::uint32_t ch = 0;
};
struct PeHeader {
    std::uint16_t machine = 0;
    std::uint16_t number_of_sections = 0;
    std::uint32_t fa = 0;
    std::uint32_t sa = 0;
    std::uint32_t ib = 0;
    std::uint32_t eop = 0;
    std::uint32_t soh = 0;
    std::uint32_t soi = 0;
    std::vector<PeSection> sections;
};
struct OpcodeTable {
    std::uint32_t rva = 0;
    std::array<std::int32_t, kOpcodeCount> offsets{};
    std::array<std::uint32_t, kOpcodeCount> handlers{};
};
struct VmLayout {
    bool found = false;
    std::size_t code0 = 0;
    std::size_t data1 = 0;
    std::size_t code2 = 0;
};
struct DecodedInsn {
    std::uint32_t rva = 0;
    std::uint8_t opcode = 0;
    std::uint8_t length = 0;
    std::uint8_t operand_size = 0;
    std::array<std::uint8_t, 4> operand{};
};
class Validator {
public:
    static bool is_executable(std::uint32_t characteristics) noexcept;
    static std::optional<PeHeader> parse_pe(ByteView image);
    static std::optional<std::uint32_t> rva_to_offset(const PeHeader& pe,
                                                      std::uint32_t rva);
    static VmLayout detect_vm_layout(const PeHeader& pe);
    static bool check_alignment(ByteView image, const PeHeader& pe);
    static bool read_table(ByteView image, const PeHeader& pe,
                           std::uint32_t table_rva, OpcodeTable& out);
    static std::vector<std::uint32_t> scan_tables(ByteView image,
                                                  const PeHeader& pe);
    static bool verify_table_evidence(const MapRecord& rec, ByteView image,
                                      const PeHeader& pe);
    static bool verify_section_evidence(const PeSectionRecord& rec,
                                        ByteView image, const PeHeader& pe);
    static std::optional<std::uint32_t> unfold_seed(SeedTransform kind,
                                                    std::uint32_t seed,
                                                    std::uint32_t image_base);
    static bool decode_stream(ByteView image, const PeHeader& pe,
                              std::uint32_t head_rva,
                              const std::uint8_t* lengths,
                              std::vector<DecodedInsn>& out,
                              std::size_t max_insns);
    static int selftest();
};
}
