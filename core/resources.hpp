#ifndef VMP311_RESOURCES_HPP
#define VMP311_RESOURCES_HPP
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp311 {
namespace resources {
enum class Confidence : unsigned {
    Observed = 0u,
    Inferred = 1u,
    Clone = 2u,
    Unresolved = 4u,
};
const char* confidence_name(Confidence c) noexcept;
struct Evidence {
    const char* id;
    const char* source;
    std::uint64_t offset;
    const char* bytes_hex;
    const char* meaning;
    Confidence confidence;
};
const std::vector<Evidence>& evidence_catalog();
const Evidence* find_evidence(const char* id) noexcept;
std::size_t evidence_count() noexcept;
std::string evidence_summary();
inline constexpr std::uint32_t kPeOffset            = 0x00000080u;
inline constexpr std::uint32_t kRsrcRva             = 0x057F2000u;
inline constexpr std::uint32_t kRsrcSize            = 0x00054AEDu;
inline constexpr std::uint32_t kRelocRva            = 0x05847000u;
inline constexpr std::uint32_t kRelocSize           = 0x00000854u;
inline constexpr std::uint32_t kTlsRva              = 0x02EBD7C0u;
inline constexpr std::uint32_t kTlsSize             = 0x00000018u;
inline constexpr std::uint32_t kIatRva              = 0x02D09000u;
inline constexpr std::uint32_t kIatSize             = 0x00000064u;
inline constexpr std::uint16_t kRtIcon              = 3u;
inline constexpr std::uint16_t kRtGroupIcon         = 14u;
inline constexpr std::uint16_t kRtVersion           = 16u;
inline constexpr std::uint16_t kRtManifest          = 24u;
inline constexpr std::uint16_t kRtRdata             = 5u;
const char* resource_type_name(std::uint32_t type) noexcept;
bool is_system_resource_type(std::uint32_t type) noexcept;
struct ResourceLeaf {
    std::uint32_t type;
    std::uint32_t name;
    std::uint32_t size;
    std::uint32_t data_rva;
    const char* sha256;
    const char* head_hex;
};
struct ResourceTreeInfo {
    std::uint32_t directory_rva;
    std::uint32_t directory_size;
    std::vector<ResourceLeaf> leaves;
};
bool parse_resource_tree(const std::uint8_t* blob, std::size_t blob_size,
                         std::uint32_t base_rva,
                         std::vector<ResourceLeaf>& out,
                         std::string* err);
const std::vector<ResourceLeaf>& gui_x86_resource_leaves();
ResourceTreeInfo gui_x86_resource_tree();
std::size_t count_system_leaves(const std::vector<ResourceLeaf>& leaves) noexcept;
bool resource_sets_equal(const std::vector<ResourceLeaf>& a,
                         const std::vector<ResourceLeaf>& b) noexcept;
struct ResourceChange {
    std::uint32_t type;
    std::uint32_t name;
    std::uint32_t offset;
    std::uint32_t size;
};
std::uint32_t resource_stream_key(std::uint32_t key, std::uint32_t type,
                                  std::size_t offset) noexcept;
std::uint8_t resource_stream_byte(std::uint32_t key, std::uint32_t type,
                                  std::size_t offset, std::size_t index) noexcept;
bool transform_resource_data(std::vector<std::uint8_t>& rsrc,
                             std::uint32_t rsrc_va,
                             std::uint32_t key,
                             std::vector<ResourceChange>& changes,
                             std::string* err);
inline bool encrypt_resources(std::vector<std::uint8_t>& rsrc,
                              std::uint32_t rsrc_va, std::uint32_t key,
                              std::vector<ResourceChange>& changes,
                              std::string* err) {
    return transform_resource_data(rsrc, rsrc_va, key, changes, err);
}
inline bool decrypt_resources(std::vector<std::uint8_t>& rsrc,
                              std::uint32_t rsrc_va, std::uint32_t key,
                              std::vector<ResourceChange>& changes,
                              std::string* err) {
    return transform_resource_data(rsrc, rsrc_va, key, changes, err);
}
std::vector<std::uint8_t> encode_resource_flag(std::uint32_t key);
bool read_resource_flag(const std::uint8_t* tail, std::size_t n,
                        std::uint32_t& key) noexcept;
enum class WatermarkState : unsigned {
    Absent = 0u,
    Disabled = 1u,
    Used = 2u,
    NotFound = 3u,
};
const char* watermark_state_name(WatermarkState s) noexcept;
struct WatermarkEntry {
    std::string name;
    std::string value;
    std::size_t use_count;
    bool enabled;
};
struct WatermarkCatalog {
    std::vector<WatermarkEntry> entries;
};
struct WatermarkResolution {
    WatermarkState state;
    std::string name;
    std::string message;
    const WatermarkEntry* entry;
};
const char* const kMsgWatermarkDisabled =
    "Watermark \"%s\" is disabled for usage";
const char* const kMsgWatermarkUsed =
    "Watermark \"%s\" is used in protected files";
const char* const kMsgWatermarkNotFound =
    "Watermark \"%s\" not found";
std::string format_watermark_message(WatermarkState state,
                                     const std::string& name);
WatermarkResolution resolve_watermark(const WatermarkCatalog& catalog,
                                      const std::string& requested_name,
                                      bool edition_allows);
bool watermark_symbols_match(char a, char b) noexcept;
bool watermarks_similar(const std::string& a, const std::string& b);
std::string compile_watermark_pattern(const std::string& value,
                                      unsigned filler = 0u);
struct WatermarkPattern {
    std::vector<std::uint8_t> data;
    std::vector<std::uint8_t> mask;
};
WatermarkPattern make_watermark_pattern(const std::string& value,
                                        unsigned filler = 0u);
bool scan_bytes_for_watermark(const std::uint8_t* bytes, std::size_t n,
                              const WatermarkPattern& pattern) noexcept;
struct WatermarkSidecar {
    std::string name;
    std::uint32_t options;
    bool serial_lock;
    bool hwid_bind;
    std::uint32_t key;
};
std::vector<std::uint8_t> encode_watermark_sidecar(const WatermarkSidecar& w);
bool decode_watermark_sidecar(const std::uint8_t* blob, std::size_t n,
                              WatermarkSidecar& out, std::string* err);
inline constexpr std::uint32_t kOptStripDebug      = 0x00000010u;
inline constexpr std::uint32_t kOptStripRelocs     = 0x00000020u;
inline constexpr std::uint32_t kOptResourceProtect = 0x00000080u;
inline constexpr std::uint32_t kOptShadowStack     = 0x00002000u;
inline constexpr std::uint32_t kOptStackTrace      = 0x00004000u;
struct MetadataOptions {
    std::uint32_t raw;
    bool strip_debug;
    bool strip_relocs;
    bool resource_protection;
    bool shadow_stack;
    bool stack_trace;
};
MetadataOptions decode_metadata_options(std::uint32_t raw) noexcept;
const char* metadata_option_name(std::uint32_t bit) noexcept;
struct MetadataString {
    const char* key;
    const char* text;
    std::uint32_t rva;
    Confidence confidence;
};
const std::vector<MetadataString>& metadata_strings();
const MetadataString* find_metadata_string(const char* key) noexcept;
std::size_t metadata_string_count() noexcept;
std::vector<const char*> emitted_sidecar_sections(const MetadataOptions& o,
                                                  bool watermark_used);
std::string resource_manifest_text(const MetadataOptions& o,
                                   std::uint32_t key);
struct RelocationFacts {
    std::uint32_t rva;
    std::uint32_t size;
    bool section_present;
};
bool strip_relocations_permitted(bool is_exe, const RelocationFacts& facts);
std::string metadata_summary();
}
}
#endif
