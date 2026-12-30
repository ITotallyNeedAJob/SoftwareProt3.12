#ifndef VMP311_IMPORTS_HPP
#define VMP311_IMPORTS_HPP
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp311 {
namespace imports {
constexpr std::uint32_t kImageSize          = 0x05848000u;
constexpr std::uint32_t kOriginalImageBase  = 0x00400000u;
constexpr std::uint32_t kDumpImageBase      = 0x007C0000u;
constexpr std::uint32_t kLoadDelta          = 0x003C0000u;
constexpr std::uint32_t kImportDirRva       = 0x05424560u;
constexpr std::uint32_t kImportDirSize      = 0x00000104u;
constexpr std::uint32_t kImportCount        = 12u;
constexpr std::uint32_t kImportNullRva      = 0x05424650u;
constexpr std::uint32_t kIatRva             = 0x02D09000u;
constexpr std::uint32_t kIatSize            = 0x00000064u;
constexpr std::uint32_t kIatSlotStride      = 8u;
constexpr std::uint32_t kHiddenSlotRva      = 0x02D09060u;
constexpr std::uint32_t kHiddenNameRva      = 0x02D44066u;
constexpr std::uint32_t kKernel32NameRva    = 0x05428CA4u;
constexpr std::uint32_t kHiddenKeyRva       = 0x02D0906Cu;
constexpr std::uint32_t kHiddenC4Rva        = 0x02D09070u;
constexpr std::uint32_t kHiddenApiVasRva    = 0x02D09074u;
constexpr std::uint32_t kHiddenApiVasCount  = 6u;
constexpr std::uint32_t kNamePoolRva        = 0x01D2E000u;
constexpr std::uint32_t kNamePoolEndRva     = 0x01D37000u;
constexpr std::uint32_t kApiBookkeepingRva  = 0x01D36670u;
constexpr std::uint32_t kResolverXutRva     = 0x02D43FE6u;
constexpr std::uint32_t kResolverXutEnd     = 0x02D441E4u;
constexpr std::uint32_t kResolverSsegRva    = 0x054246C4u;
constexpr std::uint32_t kResolverSsegEnd    = 0x05424824u;
constexpr std::uint32_t kHashClusterRva     = 0x02D44090u;
constexpr std::uint32_t kHashClusterEnd     = 0x02D440F0u;
constexpr std::uint32_t kHiddenKeyMarker    = 0x80000000u;
constexpr std::uint32_t kHiddenC4Value      = 0x008002C0u;
constexpr std::uint32_t kOrdinalWs2         = 0x80000065u;
constexpr std::uint32_t kOrdinalOle         = 0x80000002u;
constexpr std::uint32_t kHashCandidates[] = {
    0x9A2B9182u, 0xD90E0D07u, 0x65D46E8Au,
    0x65D46E82u, 0xA7346F81u, 0xBB273D27u, 0xC9B59609u,
};
constexpr std::size_t kHashCandidateCount =
    sizeof(kHashCandidates) / sizeof(kHashCandidates[0]);
extern const std::uint8_t kEvImportDesc[];      extern const std::size_t kEvImportDescLen;
extern const std::uint8_t kEvImportNull[];      extern const std::size_t kEvImportNullLen;
extern const std::uint8_t kEvOrdinalWs2[];      extern const std::size_t kEvOrdinalWs2Len;
extern const std::uint8_t kEvOrdinalOle[];      extern const std::size_t kEvOrdinalOleLen;
extern const std::uint8_t kEvIatRuntime[];      extern const std::size_t kEvIatRuntimeLen;
extern const std::uint8_t kEvHiddenTail[];      extern const std::size_t kEvHiddenTailLen;
extern const std::uint8_t kEvHiddenName[];      extern const std::size_t kEvHiddenNameLen;
extern const std::uint8_t kEvKernel32Name[];    extern const std::size_t kEvKernel32NameLen;
extern const std::uint8_t kEvNamePoolHead[];    extern const std::size_t kEvNamePoolHeadLen;
extern const std::uint8_t kEvHashCluster[];     extern const std::size_t kEvHashClusterLen;
extern const std::uint8_t kEvBookkeeping[];     extern const std::size_t kEvBookkeepingLen;
extern const std::uint8_t kEvDdImport[];        extern const std::size_t kEvDdImportLen;
extern const std::uint8_t kEvDdIat[];           extern const std::size_t kEvDdIatLen;
struct EvidenceRun {
    const char*          name;
    const std::uint8_t*  data;
    std::size_t          size;
    std::uint32_t        rva;
    const char*          evidence_id;
};
std::size_t evidence_run_count();
const EvidenceRun* evidence_runs();
enum class RotateDir : std::uint8_t  { Left, Right };
enum class CombineOp : std::uint8_t  { Add, Xor, Sub };
enum class CaseFold : std::uint8_t   { AsIs, Upper, Lower };
enum class StringEncoding : std::uint8_t { Ascii, Utf16Le };
struct HashSpec {
    std::uint32_t  init         = 0u;
    unsigned       rotation     = 13u;
    RotateDir      dir          = RotateDir::Right;
    CombineOp      op           = CombineOp::Add;
    CaseFold       fold         = CaseFold::AsIs;
    bool           include_nul  = false;
    StringEncoding encoding     = StringEncoding::Ascii;
};
struct ImportSlot {
    std::uint32_t index;
    std::uint32_t descriptor_rva;
    std::uint32_t oft_rva;
    std::uint32_t first_thunk_rva;
    std::uint32_t thunk_value;
    std::string   dll;
    std::string   api;
    bool          by_ordinal;
    std::uint16_t ordinal;
    std::uint32_t resolved_va;
};
struct HiddenApi {
    std::uint32_t slot_rva;
    std::uint32_t value;
    std::string   dll;
    std::string   api;
    bool          catalog_verified;
};
struct XorImportRecord {
    std::uint32_t name_rva;
    std::uint32_t slot_rva;
    std::int32_t  key;
    std::uint32_t emu_address;
    bool          by_ordinal;
    std::uint16_t ordinal;
};
struct ArxState {
    std::uint32_t a;
    std::uint32_t b;
};
struct ArxImportRecord {
    std::uint32_t name_rva;
    std::uint32_t slot_rva;
    std::int32_t  key;
    std::uint32_t api_va;
};
struct CatalogExport {
    std::string   name;
    std::uint16_t ordinal;
};
struct ImportLayerReport {
    std::vector<ImportSlot>      visible;
    std::vector<ImportSlot>      hidden;
    std::vector<HiddenApi>       hidden_tail;
    std::uint32_t                descriptor_count;
    std::uint32_t                iat_destroyed;
    std::uint32_t                rebuilt_slots;
    bool                         hidden_resolved;
};
using ApiResolver = bool (*)(const char* dll, const char* api, bool by_ordinal,
                             std::uint16_t ordinal, void* ctx,
                             std::uint32_t* out_va);
std::uint32_t ror32(std::uint32_t value, unsigned n);
std::uint32_t rol32(std::uint32_t value, unsigned n);
std::uint32_t signed_to_u32(std::int32_t value);
std::int32_t  u32_to_signed(std::uint32_t value);
std::uint32_t hash_bytes(const HashSpec& spec, const std::uint8_t* data,
                         std::size_t len);
std::size_t encode_name(const HashSpec& spec, const std::string& name,
                        std::uint8_t* out, std::size_t cap);
std::uint32_t hidden_import_hash(const HashSpec& spec, const std::string& name);
std::uint32_t vmp_ror13_add(const std::string& name);
std::uint32_t vmp_ror13_xor(const std::string& name);
bool is_hash_candidate(std::uint32_t value);
std::size_t hash_candidate_count();
const std::uint32_t* hash_candidates();
std::uint32_t hash_candidate_image_offset(std::size_t index);
std::uint32_t hash_candidate_fullmem_offset(std::size_t index);
bool read_u32(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, std::uint32_t* out);
bool write_u32(std::uint8_t* image, std::size_t image_size,
               std::uint32_t rva, std::uint32_t value);
bool read_bytes(const std::uint8_t* image, std::size_t image_size,
                std::uint32_t rva, std::uint8_t* dst, std::size_t n);
bool read_import_by_name(const std::uint8_t* image, std::size_t image_size,
                         std::uint32_t rva, std::string* dll_hint_unused,
                         std::string* name);
bool parse_import_descriptors(const std::uint8_t* image, std::size_t image_size,
                              std::vector<ImportSlot>* out, std::string* err);
bool detect_iat_destruction(const std::uint8_t* image, std::size_t image_size,
                            bool* destroyed, std::string* err);
bool rebuild_iat_from_int(const std::uint8_t* image, std::size_t image_size,
                          std::uint8_t* iat_out, std::size_t iat_cap,
                          std::uint32_t* slots_written, std::string* err);
bool resolve_imports(const std::uint8_t* image, std::size_t image_size,
                     ApiResolver resolver, void* resolver_ctx,
                     ImportLayerReport* out, std::string* err);
bool resolve_hidden_tail(const std::vector<HiddenApi>& tail,
                         std::uint32_t module_base,
                         const std::vector<CatalogExport>& exports,
                         std::vector<HiddenApi>* out);
const std::vector<HiddenApi>& recovered_hidden_tail();
bool xor_decode_name(const std::uint8_t* image, std::size_t image_size,
                     std::uint32_t rva, std::uint32_t key,
                     std::string* name);
bool xor_decode_record(const std::uint8_t* image, std::size_t image_size,
                       std::uint32_t record_rva, std::uint8_t string_key,
                       std::size_t slot_size, std::uint32_t module_base,
                       const std::vector<CatalogExport>& exports,
                       XorImportRecord* out);
void arx_advance(std::uint32_t a, std::uint32_t b,
                 std::uint32_t* next_a, std::uint32_t* next_b);
bool arx_decode_words(const std::uint8_t* image, std::size_t image_size,
                      std::uint32_t rva, ArxState state, std::size_t count,
                      std::vector<std::uint32_t>* words, ArxState* after);
bool arx_decode_row(const std::uint8_t* image, std::size_t image_size,
                    std::uint32_t rva, ArxState state, std::size_t slot_size,
                    std::uint32_t* api_va, ArxImportRecord* out,
                    std::uint32_t* next_rva, ArxState* next_state);
bool selftest();
}
}
#endif
