#ifndef VMP312_RUNTIME_LOADER_HPP
#define VMP312_RUNTIME_LOADER_HPP
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp312 {
namespace loader {
constexpr std::uint32_t kImageSize            = 0x05848000u;
constexpr std::uint32_t kOriginalImageBase    = 0x00400000u;
constexpr std::uint32_t kDumpImageBase        = 0x007C0000u;
constexpr std::uint32_t kPeOffset             = 0x00000080u;
constexpr std::uint32_t kEntryRva             = 0x053D8BF4u;
constexpr std::uint32_t kFirstCallTarget      = 0x044C09BAu;
constexpr std::uint32_t kImportDirRva         = 0x05424560u;
constexpr std::uint32_t kImportDirSize        = 0x00000104u;
constexpr std::uint32_t kImportCount          = 12u;
constexpr std::uint32_t kIatRva               = 0x02D09000u;
constexpr std::uint32_t kIatSize              = 0x00000064u;
constexpr std::uint32_t kHiddenSlotRva        = 0x02D09060u;
constexpr std::uint32_t kHiddenNameRva        = 0x02D44066u;
constexpr std::uint32_t kKernel32NameRva      = 0x05428CA4u;
constexpr std::uint32_t kTlsDirRva            = 0x02EBD7C0u;
constexpr std::uint32_t kTlsDirSize           = 0x00000018u;
constexpr std::uint32_t kTlsRawStartRva       = 0x02D09064u;
constexpr std::uint32_t kTlsRawEndRva         = 0x02D09070u;
constexpr std::uint32_t kTlsIndexRva          = 0x01E286D4u;
constexpr std::uint32_t kTlsCharacteristics   = 0x00300000u;
constexpr std::uint32_t kRelocRva             = 0x05847000u;
constexpr std::uint32_t kRelocSize            = 0x00000854u;
constexpr std::uint32_t kRelocBlocks          = 174u;
constexpr std::uint32_t kRelocEntries         = 370u;
constexpr std::uint32_t kRelocHighLow         = 228u;
constexpr std::uint32_t kRelocAbsolute        = 142u;
constexpr std::uint32_t kLoadDelta            = 0x003C0000u;
constexpr std::uint32_t kDispatchRva          = 0x044B7A77u;
constexpr std::uint32_t kDispatchAddend       = 0x00014A7Eu;
constexpr std::uint32_t kLookupRva            = 0x044EF065u;
constexpr std::uint32_t kLookupFoldRva        = 0x044EF056u;
constexpr std::uint32_t kLookupMagicRva       = 0x044EF03Eu;
constexpr std::uint32_t kRekeyRva             = 0x044EF089u;
constexpr std::uint32_t kCtxBias              = 0x5A1E4780u;
constexpr std::uint32_t kFoldA                = 0x07E4DB66u;
constexpr std::uint32_t kFoldB                = 0x52396C1Eu;
constexpr std::uint32_t kTableDisp            = 0x0000001Fu;
constexpr std::uint32_t kRekeyBias            = 0x67F0BCDBu;
constexpr std::uint32_t kKeySbb               = 0x1DA3D11Au;
constexpr std::uint32_t kEaxAdd1              = 0x1D20CAB5u;
constexpr std::uint32_t kEspBias              = 0x51265F8Du;
constexpr std::uint32_t kEaxSub               = 0x79993BA5u;
constexpr std::uint32_t kEaxMul9              = 0x3D862D37u;
constexpr std::uint32_t kCtxMagic             = 0xBDB14F3Eu;
constexpr std::uint32_t kCtxSlotMagic         = 0x00u;
constexpr std::uint32_t kCtxSlotStage         = 0x05u;
constexpr std::uint32_t kCtxSlotNextSel       = 0x08u;
constexpr std::uint32_t kCtxSlotSelector      = 0x09u;
constexpr std::uint32_t kEntryMarker          = 0x799CB498u;
extern const std::uint8_t kEvPeSignature[];       extern const std::size_t kEvPeSignatureLen;
extern const std::uint8_t kEvSectionText[];       extern const std::size_t kEvSectionTextLen;
extern const std::uint8_t kEvImportDesc[];        extern const std::size_t kEvImportDescLen;
extern const std::uint8_t kEvImportNull[];        extern const std::size_t kEvImportNullLen;
extern const std::uint8_t kEvOrdinalWs2[];        extern const std::size_t kEvOrdinalWs2Len;
extern const std::uint8_t kEvOrdinalOle[];        extern const std::size_t kEvOrdinalOleLen;
extern const std::uint8_t kEvIatDisk[];           extern const std::size_t kEvIatDiskLen;
extern const std::uint8_t kEvIatRuntime[];        extern const std::size_t kEvIatRuntimeLen;
extern const std::uint8_t kEvHiddenTail0[];       extern const std::size_t kEvHiddenTail0Len;
extern const std::uint8_t kEvHiddenTail1[];       extern const std::size_t kEvHiddenTail1Len;
extern const std::uint8_t kEvHiddenName[];        extern const std::size_t kEvHiddenNameLen;
extern const std::uint8_t kEvTlsDir[];            extern const std::size_t kEvTlsDirLen;
extern const std::uint8_t kEvTlsRaw[];            extern const std::size_t kEvTlsRawLen;
extern const std::uint8_t kEvRelocBlock[];        extern const std::size_t kEvRelocBlockLen;
extern const std::uint8_t kEvEntryStub[];         extern const std::size_t kEvEntryStubLen;
extern const std::uint8_t kEvDispatch[];          extern const std::size_t kEvDispatchLen;
extern const std::uint8_t kEvLookup[];            extern const std::size_t kEvLookupLen;
extern const std::uint8_t kEvLookupFold[];        extern const std::size_t kEvLookupFoldLen;
extern const std::uint8_t kEvLookupMagic[];       extern const std::size_t kEvLookupMagicLen;
extern const std::uint8_t kEvRekey[];             extern const std::size_t kEvRekeyLen;
extern const std::uint8_t kEvSbb[];               extern const std::size_t kEvSbbLen;
extern const std::uint8_t kEvSetno[];             extern const std::size_t kEvSetnoLen;
struct PeHeaderInfo {
    std::uint32_t image_base;
    std::uint32_t size_of_image;
    std::uint32_t size_of_headers;
    std::uint32_t entry_rva;
    std::uint16_t section_count;
    std::uint16_t dll_characteristics;
};
struct SectionInfo {
    char          name[9];
    std::uint32_t virtual_address;
    std::uint32_t virtual_size;
    std::uint32_t raw_size;
    std::uint32_t raw_ptr;
    std::uint32_t characteristics;
};
struct HeaderInfo {
    PeHeaderInfo            pe;
    std::vector<SectionInfo> sections;
};
struct ImportSlot {
    std::string   dll;
    std::string   api;
    bool          by_ordinal;
    std::uint16_t ordinal;
    std::uint32_t thunk_rva;
    std::uint32_t iat_rva;
    std::uint32_t resolved_va;
};
struct IatResult {
    std::vector<ImportSlot> slots;
    std::uint32_t descriptor_count;
    std::uint32_t hidden_count;
};
struct TlsResult {
    std::uint32_t start_rva;
    std::uint32_t end_rva;
    std::uint32_t index_rva;
    std::uint32_t callbacks;
    std::uint32_t characteristics;
    std::uint32_t size_of_zero_fill;
    std::uint32_t raw_size;
    std::uint32_t index_value;
    bool          rebuilt;
};
struct RelocResult {
    std::uint32_t blocks;
    std::uint32_t entries;
    std::uint32_t highlow;
    std::uint32_t absolute;
    std::uint32_t applied;
    std::uint32_t delta;
};
struct EntryResult {
    std::uint32_t stub_va;
    std::uint32_t first_call_target;
    std::uint32_t marker;
    bool          bytes_match;
};
struct VmLookupResult {
    std::uint32_t table_base_delta;
    std::uint32_t selector_disp;
    std::uint32_t table_disp;
    std::uint32_t rekey_bias;
    std::uint32_t key_sbb;
    std::uint32_t ctx_magic;
    std::uint32_t staged_word;
    std::uint32_t eax_final;
    std::uint32_t next_rolling_key;
    bool          bytes_match;
};
struct VmKeyInputs {
    std::uint32_t ecx;
    std::uint32_t edx;
    std::uint32_t ebp;
    std::uint32_t staged_word;
    std::uint32_t current_key;
    bool          carry;
    bool          overflow;
};
struct VmStartupResult {
    std::uint32_t dispatch_va;
    std::uint32_t addend;
    std::uint32_t handler_target;
    std::uint32_t lookup_va;
    VmLookupResult lookup;
    bool           dispatch_match;
};
struct LoaderReport {
    std::vector<std::string> stages;
    HeaderInfo    header;
    IatResult     iat;
    TlsResult     tls;
    RelocResult   reloc;
    EntryResult   entry;
    VmStartupResult vm;
};
using ApiResolver = bool (*)(const char* dll, const char* api, bool by_ordinal,
                             std::uint16_t ordinal, void* ctx,
                             std::uint32_t* out_va);
bool image_read(const std::uint8_t* image, std::size_t image_size,
                std::uint32_t rva, void* dst, std::size_t n);
bool image_write(std::uint8_t* image, std::size_t image_size,
                 std::uint32_t rva, const void* src, std::size_t n);
bool read_u32(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, std::uint32_t* out);
bool write_u32(std::uint8_t* image, std::size_t image_size,
               std::uint32_t rva, std::uint32_t value);
bool parse_header(const std::uint8_t* image, std::size_t image_size,
                  HeaderInfo* out, std::string* err);
bool materialize_sections(const std::uint8_t* src, std::size_t src_size,
                          const HeaderInfo& header,
                          std::uint8_t* dst, std::size_t dst_size,
                          std::string* err);
bool resolve_imports(std::uint32_t image_base,
                     const std::uint8_t* image, std::size_t image_size,
                     std::uint8_t* mutable_image, std::size_t mutable_size,
                     ApiResolver resolver, void* resolver_ctx,
                     IatResult* out, std::string* err);
bool initialize_tls(std::uint32_t image_base,
                    const std::uint8_t* image, std::size_t image_size,
                    std::uint8_t* mutable_image, std::size_t mutable_size,
                    std::uint32_t tls_index_value,
                    TlsResult* out, std::string* err);
bool apply_relocations(std::uint32_t image_base,
                       const std::uint8_t* image, std::size_t image_size,
                       std::uint8_t* mutable_image, std::size_t mutable_size,
                       RelocResult* out, std::string* err);
bool verify_entry_stub(std::uint32_t image_base,
                       const std::uint8_t* image, std::size_t image_size,
                       EntryResult* out, std::string* err);
bool init_vm_interpreter(std::uint32_t image_base,
                         const std::uint8_t* image, std::size_t image_size,
                         std::uint32_t handler_base, const VmKeyInputs& key,
                         VmStartupResult* out, std::string* err);
std::uint32_t ror32(std::uint32_t v, unsigned n);
std::uint32_t table_word_address(std::uint32_t tbl, std::uint8_t selector);
std::uint32_t next_selector(std::uint32_t ctx_next_sel);
std::uint32_t evolve_key(std::uint32_t key, std::uint32_t ecx,
                         std::uint32_t edx, std::uint32_t ebp,
                         bool carry, bool overflow);
bool run_loader(const std::uint8_t* image, std::size_t image_size,
                std::uint8_t* mutable_image, std::size_t mutable_size,
                std::uint32_t image_base, std::uint32_t handler_base,
                const VmKeyInputs& key,
                ApiResolver resolver, void* resolver_ctx,
                LoaderReport* out, std::string* err);
}
}
#endif
