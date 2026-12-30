#ifndef R015_DISPATCHER_HPP
#define R015_DISPATCHER_HPP
#include <cstddef>
#include <cstdint>
namespace r015 {
namespace dispatcher {
inline constexpr std::uint32_t kGuiDispatchTailRva   = 0x044B7A77u;
inline constexpr std::uint32_t kGuiStubRva           = 0x044B7A83u;
inline constexpr std::uint32_t kGuiAddend            = 0x00014A7Eu;
inline constexpr std::uint32_t kGuiSecondaryTailRva  = 0x0202E05Au;
inline constexpr std::uint32_t kGuiSecondaryStubRva  = 0x0202E066u;
inline constexpr std::uint32_t kGuiSecondaryAddend   = 0xFFFFBE52u;
inline constexpr std::uint32_t kGuiLookupRva         = 0x044EF065u;
inline constexpr std::uint32_t kGuiTableReadRva      = 0x044EF074u;
inline constexpr std::uint32_t kGuiRekeyRva          = 0x044EF089u;
inline constexpr std::uint32_t kGuiLookupMirrorRva   = 0x02021D65u;
inline constexpr std::uint32_t kGuiTableReadMirrorRva= 0x02021D74u;
inline constexpr std::uint32_t kConDispatchRva       = 0x0435FEEDu;
inline constexpr std::uint32_t kConPrefixRva         = 0x0435FEE5u;
inline constexpr std::uint32_t kConIretdRva          = 0x044B576Eu;
inline constexpr std::uint32_t kConResolverRva       = 0x044A41D2u;
inline constexpr std::uint32_t kConFetchDecoyRva     = 0x04418652u;
inline constexpr std::uint32_t kConLookupDecoyRva    = 0x044188A0u;
inline constexpr std::uint32_t kTail3344ca8Rva       = 0x03344CA8u;
inline constexpr std::uint32_t kTail42928e2Rva       = 0x042928E2u;
inline constexpr std::uint32_t kHelperKeyRollRva     = 0x0427A249u;
inline constexpr std::uint32_t kHelperAdcEbpRva      = 0x0427A25Du;
inline constexpr std::uint32_t kHelperStoreEbpRva    = 0x0427A25Fu;
inline constexpr std::uint32_t kHelperRetRva         = 0x0427A266u;
inline constexpr std::uint32_t kW201EbpAdvanceRva    = 0x042ADEF6u;
inline constexpr std::uint32_t kDecoyStubRvaA        = 0x0565796Eu;
inline constexpr std::uint32_t kDecoyStubRvaB        = 0x055B39CEu;
inline constexpr std::uint32_t kVmBandLo             = 0x044A0000u;
inline constexpr std::uint32_t kVmBandHi             = 0x044F8000u;
inline constexpr std::uint32_t kCtxBias      = 0x5A1E4780u;
inline constexpr std::uint32_t kFoldA        = 0x07E4DB66u;
inline constexpr std::uint32_t kFoldB        = 0x52396C1Eu;
inline constexpr std::uint32_t kTableDisp    = 0x0000001Fu;
inline constexpr std::uint32_t kRekeyBias    = 0x67F0BCDBu;
inline constexpr std::uint32_t kKeySbb       = 0x1DA3D11Au;
inline constexpr std::uint32_t kEaxAdd1      = 0x1D20CAB5u;
inline constexpr std::uint32_t kEspBias      = 0x51265F8Du;
inline constexpr std::uint32_t kEaxSub       = 0x79993BA5u;
inline constexpr std::uint32_t kEaxMul9      = 0x3D862D37u;
inline constexpr std::uint32_t kCtxMagic     = 0xBDB14F3Eu;
inline constexpr std::uint32_t kEsiConstant  = 0x5A1E4780u;
inline constexpr std::size_t kStreamBytes = 259u;
inline constexpr std::size_t kCtxBytes    = 12u;
extern const std::uint8_t kGuiDispatchBytes[24];
extern const std::uint8_t kGuiSecondaryDispatchBytes[24];
extern const std::uint8_t kGuiLookupCoreBytes[208];
extern const std::uint8_t kConDispatchBytes[20];
extern const std::uint8_t kConJmpEbpBytes[4];
extern const std::uint8_t kTail3344ca8Bytes[89];
extern const std::uint8_t kTail42928e2Bytes[15];
extern const std::uint8_t kKeyRollBytes[2];
extern const std::uint8_t kAdcEbpBytes[2];
extern const std::uint8_t kStoreEbpBytes[6];
extern const std::uint8_t kRelayRetBytes[1];
extern const std::uint8_t kEbpPopAdvanceBytes[2];
struct AddendStub {
    std::uint32_t rva;
    std::uint32_t addend;
    std::uint8_t  bytes[12];
};
inline constexpr std::size_t kAddendStubCount = 100u;
extern const AddendStub kAddendStubs[kAddendStubCount];
inline constexpr std::uint8_t kSrcS01       = 0x01u;
inline constexpr std::uint8_t kSrcW1cPrimary= 0x02u;
inline constexpr std::uint8_t kSrcW1cWide   = 0x04u;
inline constexpr std::uint8_t kSrcS04Emu    = 0x08u;
struct HandlerTarget {
    std::uint32_t rva;
    std::uint32_t s01_hits;
    std::uint8_t  source_mask;
};
inline constexpr std::size_t kHandlerTargetCount = 92u;
extern const HandlerTarget kHandlerTargets[kHandlerTargetCount];
enum class DispatchPath : std::uint8_t {
    SelectorLookup,
    GuiAddendJmpEcX,
    GuiMirrorStub,
    ThreadedJmpEbp,
    HelperRelay,
    HandlerTail,
    Decoy
};
const char* path_name(DispatchPath path) noexcept;
std::uint32_t ror32(std::uint32_t value, unsigned count) noexcept;
std::uint32_t rol32(std::uint32_t value, unsigned count) noexcept;
std::uint32_t load32_le(const std::uint8_t* p) noexcept;
void store32_le(std::uint8_t* p, std::uint32_t value) noexcept;
bool in_vm_band(std::uint32_t rva) noexcept;
struct GuiDispatchResult {
    std::uint8_t  opcode_byte;
    std::uint32_t ebp_after;
    std::uint32_t stack_c_negated;
    std::uint32_t slot_after;
    std::uint32_t target_va;
};
GuiDispatchResult dispatch_gui(std::uint8_t opcode_byte, std::uint32_t ebp,
                               std::uint32_t slot_value, std::uint32_t stack_c_value,
                               std::uint32_t ecx_in, bool cf_in,
                               std::uint32_t addend) noexcept;
inline std::uint32_t threaded_rva(std::uint32_t ebp_va, std::uint32_t image_base) noexcept {
    return ebp_va - image_base;
}
inline std::uint32_t threaded_target_va(std::uint32_t handler_rva, std::uint32_t image_base) noexcept {
    return image_base + handler_rva;
}
std::uint8_t ror8(std::uint8_t value, unsigned count) noexcept;
std::uint8_t rol8(std::uint8_t value, unsigned count) noexcept;
struct FetchResult {
    std::uint8_t  opcode;
    std::uint8_t  next_key;
    std::uint32_t edi_after;
};
FetchResult fetch_decode_con(std::uint8_t encoded, std::uint8_t key_low,
                             std::uint32_t edi) noexcept;
std::uint32_t helper_relay_ebp(std::uint32_t ebp, std::uint32_t ecx,
                               bool cf_in) noexcept;
std::uint32_t ebp_pop_advance(std::uint32_t ebp, std::uint32_t delta) noexcept;
std::uint32_t rel32_target(std::uint32_t next_va, std::int32_t rel32) noexcept;
bool is_decoy_rva(std::uint32_t rva) noexcept;
const AddendStub* find_stub_by_rva(std::uint32_t rva) noexcept;
const AddendStub* find_stub_by_addend(std::uint32_t addend) noexcept;
bool stub_bytes_valid(const AddendStub& stub) noexcept;
bool is_known_handler(std::uint32_t rva) noexcept;
struct DecodeInputs {
    std::uint32_t edi0;
    std::uint32_t esi;
    std::uint32_t esp;
    std::uint32_t ebp;
    std::uint32_t ecx;
    std::uint32_t edx;
    bool          cf_after_neg;
    bool          of_in;
};
struct DecodeResult {
    std::uint32_t context_address;
    std::uint32_t table_base;
    std::uint8_t  selector;
    std::uint32_t selector_index;
    std::uint32_t raw_word;
    std::uint32_t staged_word;
    std::uint32_t next_selector;
    std::uint32_t key_after_lea;
    std::uint32_t key_after_sbb;
    std::uint32_t key_final;
    std::uint32_t mix;
    std::uint32_t selector_update;
    std::uint32_t esi_final;
    std::uint32_t eax_chain;
};
DecodeResult decode_selector_window(const DecodeInputs& inputs,
                                    std::uint8_t* ctx,
                                    const std::uint8_t* stream) noexcept;
inline std::uint32_t opcode_value(std::uint8_t opcode_byte) noexcept {
    return static_cast<std::uint32_t>(opcode_byte);
}
inline std::uint32_t selector_read_address(std::uint32_t table_base, std::uint8_t selector) noexcept {
    return table_base + static_cast<std::uint32_t>(selector) - 1u - kTableDisp;
}
inline std::uint32_t context_selector_mix(std::uint32_t ebp) noexcept {
    return ebp * 9u + kEaxMul9;
}
}
}
#endif
