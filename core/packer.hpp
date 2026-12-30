#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>
#include <vector>
namespace vmp311::packer {
enum class Variant : unsigned {
    GuiX86 = 0u,
    GuiX64 = 1u,
    ConX86 = 2u,
    ConX64 = 3u,
};
struct SectionSpec {
    const char* name;
    std::uint32_t rva;
    std::uint32_t virtual_size;
    std::uint32_t raw_size;
    std::uint32_t raw_ptr;
    std::uint32_t flags;
};
struct VariantSpec {
    Variant id;
    const char* file_name;
    const char* label;
    std::uint32_t machine;
    std::uint64_t image_base;
    std::uint32_t entry_rva;
    std::uint32_t entry_file_offset;
    std::uint32_t section_table_offset;
    std::uint32_t size_of_image;
    std::uint32_t size_of_headers;
    std::uint32_t section_alignment;
    std::uint32_t file_alignment;
    std::uint32_t import_rva;
    std::uint32_t import_size;
    std::uint32_t iat_rva;
    std::uint32_t iat_size;
    std::uint32_t tls_rva;
    std::uint32_t tls_size;
    std::uint32_t reloc_rva;
    std::uint32_t reloc_size;
    std::uint32_t section_count;
    const SectionSpec* sections;
    const char* payload_name;
    const char* iat_section_name;
    const char* reloc_section_name;
};
const VariantSpec& spec(Variant v);
const char* variant_name(Variant v);
std::array<std::uint8_t, 40u> encode_section_header(const SectionSpec& s);
std::array<std::uint8_t, 4u> encode_entry_point(std::uint32_t rva);
std::array<std::uint8_t, 8u> encode_image_base(std::uint64_t base, bool pe32_plus);
std::vector<std::array<std::uint8_t, 40u>> emit_section_headers(Variant v);
std::uint32_t file_offset_for_rva(const VariantSpec& s, std::uint32_t rva);
bool rva_in_section(const VariantSpec& s, const char* name, std::uint32_t rva);
const SectionSpec* find_section(const VariantSpec& s, const char* name);
bool entry_inside_payload(Variant v);
struct ByteRun {
    const char* source;
    std::string where;
    std::uint64_t offset;
    std::vector<std::uint8_t> bytes;
};
std::vector<ByteRun> byte_runs(Variant v);
std::vector<ByteRun> gui_x86_layout_runs();
using ByteTransform = std::function<std::uint8_t(std::uint8_t, std::size_t)>;
ByteTransform identity_transform();
ByteTransform xor_transform(std::uint8_t key);
enum class RegionKind : unsigned { Encrypted = 0u, Plaintext = 1u };
struct PayloadRegion {
    std::uint32_t file_offset;
    std::uint32_t dest_rva;
    RegionKind kind;
    std::vector<std::uint8_t> bytes;
};
bool emit_payload(std::vector<std::uint8_t>& packed, const VariantSpec& s,
                  const std::vector<PayloadRegion>& regions,
                  const ByteTransform& enc, std::string* err);
bool materialize_sections(const std::vector<std::uint8_t>& packed,
                          const VariantSpec& s,
                          const std::vector<PayloadRegion>& regions,
                          const ByteTransform& dec,
                          std::vector<std::uint8_t>& image, std::string* err);
struct XutSection {
    const char* name;
    std::uint32_t plaintext_rva;
    std::uint32_t cipher_file_offset;
    std::uint32_t key_offset;
    std::uint32_t size;
    std::uint8_t cipher_anchor;
    std::uint8_t plain_anchor;
    std::uint8_t key_anchor;
    bool recovered;
    const char* expected_sha256;
};
struct XutSectionResult {
    const XutSection* section;
    std::vector<std::uint8_t> bytes;
};
const std::vector<XutSection>& xut_sections();
inline constexpr std::uint64_t kXutKeystreamBytes = 0x02d04120ull;
inline constexpr std::uint64_t kXutMaterializedBytes = 0x02d04244ull;
inline constexpr std::uint64_t kXutUnanchoredBytes = 0x00000124ull;
bool load_xut_keystream(const std::filesystem::path& path,
                        std::vector<std::uint8_t>& key, std::string* err);
bool xut_decrypt(const std::vector<std::uint8_t>& on_disk,
                 const std::vector<std::uint8_t>& key,
                 const std::vector<XutSection>& sections,
                 std::vector<XutSectionResult>& out, std::string* err);
double shannon_entropy(const std::uint8_t* p, std::size_t n);
struct StubEvidence {
    Variant variant;
    std::uint32_t entry_rva;
    std::uint32_t file_offset;
    const char* hex;
};
StubEvidence startup_stub(Variant v);
std::vector<std::uint8_t> decode_hex(const char* hex);
bool emit_startup_stub(std::vector<std::uint8_t>& image, Variant v,
                       std::string* err);
struct ImportSlot {
    const char* module;
    const char* api;
    std::uint32_t name_or_ordinal;
    std::uint32_t iat_rva;
    bool by_ordinal;
    std::uint32_t resolved_va;
};
const std::vector<ImportSlot>& gui_x86_imports();
const std::vector<ImportSlot>& gui_x86_on_disk_thunks();
std::uint32_t hidden_import_name_rva();
bool rewrite_iat(std::vector<std::uint8_t>& image,
                 const std::vector<ImportSlot>& slots, std::string* err);
bool destroy_import_directory(std::vector<std::uint8_t>& image, Variant v,
                              std::uint8_t fill, std::string* err);
struct RelocStats {
    std::uint32_t blocks;
    std::uint32_t entries;
    std::uint32_t highlow;
    std::uint32_t absolute;
    std::uint32_t dir64;
    std::uint32_t other;
    std::uint32_t consumed;
};
bool parse_relocations(const std::uint8_t* p, std::size_t n,
                       RelocStats& stats, std::string* err);
std::uint32_t apply_highlow(std::uint32_t value, std::uint64_t old_base,
                            std::uint64_t new_base) noexcept;
bool apply_relocations(std::vector<std::uint8_t>& image, Variant v,
                       std::uint64_t old_base, std::uint64_t new_base,
                       std::string* err, RelocStats* stats = nullptr);
struct TlsFields {
    std::uint64_t start_address;
    std::uint64_t end_address;
    std::uint64_t address_of_index;
    std::uint64_t address_of_callbacks;
    std::uint32_t size_of_zero_fill;
    std::uint32_t characteristics;
};
bool read_tls(const std::uint8_t* p, std::size_t n, bool pe32_plus,
              TlsFields& out, std::string* err);
std::vector<std::uint8_t> encode_tls(const TlsFields& t, bool pe32_plus);
bool rewrite_tls(std::vector<std::uint8_t>& image, Variant v,
                 std::uint64_t old_base, std::uint64_t new_base,
                 std::string* err);
struct UnpackPlan {
    Variant variant;
    const char* payload_section;
    std::uint32_t materialized_bytes;
    std::uint32_t highlow_fixups;
    std::uint32_t dir64_fixups;
    std::uint32_t iat_slots;
    std::uint32_t tls_vas;
    const char* untouched[3];
};
UnpackPlan unpack_plan(Variant v);
std::string summary(Variant v);
}
