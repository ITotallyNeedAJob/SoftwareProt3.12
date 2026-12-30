#ifndef R042_VM_ENTRY_HPP
#define R042_VM_ENTRY_HPP
#include <cstddef>
#include <cstdint>
namespace r042 {
namespace vm_entry {
inline constexpr std::uint32_t kImageSize          = 0x05848000u;
inline constexpr std::uint32_t kRuntimeImageBase   = 0x007C0000u;
inline constexpr std::uint32_t kOriginalImageBase  = 0x00400000u;
inline constexpr std::uint32_t kEPRva              = 0x053D8BF4u;
inline constexpr std::uint32_t kVmBandLo           = 0x044A0000u;
inline constexpr std::uint32_t kVmBandHi           = 0x044F8000u;
inline constexpr std::uint32_t kFoldEsi            = 0x5A1E4780u;
inline constexpr std::uint32_t kCtxBias            = 0x5A1E4780u;
inline constexpr std::uint32_t kFoldA              = 0x07E4DB66u;
inline constexpr std::uint32_t kFoldB              = 0x52396C1Eu;
inline constexpr std::uint32_t kTableBias          = kFoldA + kFoldB;
inline constexpr std::uint32_t kTableDisp          = 0x0000001Fu;
inline constexpr std::uint32_t kCtxMagic           = 0xBDB14F3Eu;
inline constexpr std::uint32_t kRekeyBias          = 0x67F0BCDBu;
inline constexpr std::uint32_t kKeySbb             = 0x1DA3D11Au;
inline constexpr std::uint32_t kEaxAdd             = 0x1D20CAB5u;
inline constexpr std::uint32_t kEspJunk            = 0x51265F8Du;
inline constexpr std::uint32_t kGuiAddend          = 0x00014A7Eu;
inline constexpr std::uint32_t kIretdRva            = 0x044B576Eu;
inline constexpr std::uint32_t kLauncherRva        = 0x0207B0B9u;
inline constexpr std::uint32_t kLauncherTargetRva  = 0x044B5763u;
inline constexpr std::uint32_t kFoldStubSRva       = 0x02CBACBBu;
inline constexpr std::uint32_t kFoldStubXRva       = 0x05778FFCu;
inline constexpr std::uint32_t kFoldStubInitArgRva = 0x02CBACB5u;
inline constexpr std::uint32_t kOpaqueJneRva       = 0x02CBACAFu;
inline constexpr std::uint32_t kNonReturnCallRva   = 0x05778FF1u;
inline constexpr std::uint32_t kCtxBlockBandRva    = 0x044EF036u;
inline constexpr std::uint32_t kCtxBlockMirrorRva  = 0x02021D36u;
inline constexpr std::uint32_t kCtxMagicStoreRva   = 0x044EF03Eu;
inline constexpr std::uint32_t kSelectorReadRva    = 0x044EF065u;
inline constexpr std::uint32_t kTableReadRva       = 0x044EF074u;
inline constexpr std::uint32_t kHelperRet8Rva      = 0x044EF10Bu;
inline constexpr std::uint32_t kDispatchTailRva    = 0x044B7A77u;
inline constexpr std::uint32_t kDispatchStubRva    = 0x044B7A83u;
inline constexpr std::uint32_t kOpaqueCallRva      = 0x044B7A12u;
inline constexpr std::uint32_t kOpaqueCallTarget   = 0x02D108ACu;
inline constexpr std::uint32_t kOpaqueTailRva      = 0x02D108D3u;
inline constexpr std::uint32_t kOpaqueTailTargetRva = 0x05455338u;
inline constexpr std::uint32_t kTrampolineCallRva  = 0x025528C2u;
inline constexpr std::uint32_t kTrampolineRva      = 0x02861E40u;
inline constexpr std::uint32_t kTrampolineJmpRva   = 0x02457775u;
inline constexpr std::uint32_t kDispatcherRva      = 0x02613666u;
inline constexpr std::uint32_t kResolverRva        = 0x02FEA333u;
inline constexpr std::uint32_t kBranchHandlerRva   = 0x044A0697u;
inline constexpr std::uint32_t kFlagRestoreRva     = 0x02861E7Fu;
inline constexpr std::uint32_t kFlagRestoreRetRva  = 0x022D9405u;
inline constexpr std::uint32_t kFakeCallDropRva    = 0x02F08B96u;
inline constexpr std::uint32_t kCtorArgMarker      = 0xED191F2Du;
inline constexpr std::uint32_t kSavedEdiMarker     = 0x799CB498u;
inline constexpr std::uint32_t kKeyResetMarker     = 0x9C3B50BFu;
inline constexpr std::uint32_t kEbxSeedCandidate   = 0xBD315729u;
inline constexpr std::uint32_t kCapturedEbx        = 0xDC5C812Bu;
inline constexpr std::uint32_t kCapturedTableWord  = 0xA153812Bu;
inline constexpr std::uint32_t kCapturedNextDisp   = 0x0477C4A7u;
extern const std::uint8_t kEpSeedChain[64];
extern const std::uint8_t kFakeCallGate[12];
extern const std::uint8_t kFakeCallDrop[8];
extern const std::uint8_t kLauncherCall[10];
extern const std::uint8_t kBandEntryStub[40];
extern const std::uint8_t kIretdGate[8];
extern const std::uint8_t kEbxSeedSite[8];
extern const std::uint8_t kTrampolineCall[16];
extern const std::uint8_t kTrampoline[16];
extern const std::uint8_t kTrampolineJmp[8];
extern const std::uint8_t kVmBytecodeTail[12];
extern const std::uint8_t kFoldStubS[32];
extern const std::uint8_t kFoldStubX[32];
extern const std::uint8_t kFoldInitArg[8];
extern const std::uint8_t kOpaqueJne[8];
extern const std::uint8_t kNonReturnCall[8];
extern const std::uint8_t kCtxBlock[208];
extern const std::uint8_t kCtxWindowCaptured[32];
extern const std::uint8_t kDispatchTail[24];
extern const std::uint8_t kOpaqueCall[8];
extern const std::uint8_t kOpaqueCallBody[40];
extern const std::uint8_t kOpaqueTailJmp[8];
extern const std::uint8_t kOpaqueTailTarget[176];
extern const std::uint8_t kBranchHandler[80];
extern const std::uint8_t kFlagRestore[12];
extern const std::uint8_t kFlagRestoreRet[12];
extern const std::uint8_t kResolverHelper[24];
extern const std::uint8_t kRet8[8];
extern const std::uint8_t kXutEntryStub[12];
extern const std::uint8_t kFoldSelectorByte[8];
extern const std::uint8_t kTableReadByte[8];
extern const std::uint8_t kRekeyByte[8];
extern const std::uint8_t kXorEbxByte[8];
extern const std::uint8_t kNotEaxByte[8];
extern const std::uint8_t kNegCtx8Byte[8];
extern const std::uint8_t kXaddByte[10];
extern const std::uint8_t kNegWordByte[10];
struct NativeEntry {
    std::uint32_t rva;
    std::uint32_t target_rva;
    std::uint8_t  opcode;
    bool          aligned;
    bool          credible;
    const char*   section;
};
inline constexpr std::size_t kNativeEntryCount = 9u;
extern const NativeEntry kNativeEntries[kNativeEntryCount];
inline constexpr std::size_t kXutEntryCount = 3u;
extern const NativeEntry kXutEntries[kXutEntryCount];
struct AddendStub {
    std::uint32_t rva;
    std::uint32_t addend;
    std::uint8_t  bytes[12];
};
inline constexpr std::size_t kKnownAddendCount = 6u;
extern const AddendStub kKnownAddends[kKnownAddendCount];
struct BandExit {
    std::uint32_t rva;
    std::uint8_t  opcode;
    std::uint32_t target_rva;
    bool          aligned;
    const char*   reading;
};
inline constexpr std::size_t kBandExitCount = 14u;
extern const BandExit kBandExits[kBandExitCount];
enum class ExitKind : std::uint8_t {
    IretGate,
    HelperRet8,
    FlagRestoreRet,
    ThreadedJmpEdi,
    BandToNativeCall,
    BandToNativeJmp,
    ResolverTailJmp,
    FakeCallFrameDrop,
    RetfMutation,
};
const char* exit_kind_name(ExitKind kind) noexcept;
struct ExitPath {
    std::uint32_t rva;
    ExitKind      kind;
    std::uint8_t  bytes[8];
    std::uint8_t  len;
    const char*   note;
};
inline constexpr std::size_t kExitPathCount = 14u;
extern const ExitPath kExitPaths[kExitPathCount];
struct CtxField {
    std::uint32_t raw_disp;
    std::uint8_t  off;
    std::uint8_t  drift;
    std::uint8_t  width;
    std::uint32_t captured;
    const char*   role;
};
inline constexpr std::size_t kCtxFieldCount = 9u;
extern const CtxField kCtxFields[kCtxFieldCount];
struct BlockingOp {
    std::uint8_t opcode;
    const char*  mnemonic;
    const char*  where;
};
inline constexpr std::size_t kBlockingOpCount = 6u;
extern const BlockingOp kBlockingOps[kBlockingOpCount];
std::uint32_t load32_le(const std::uint8_t* p) noexcept;
void          store32_le(std::uint8_t* p, std::uint32_t value) noexcept;
std::uint32_t ror32(std::uint32_t value, unsigned count) noexcept;
std::uint32_t rol32(std::uint32_t value, unsigned count) noexcept;
bool          in_vm_band(std::uint32_t rva) noexcept;
constexpr std::uint32_t rel32_target(std::uint32_t insn_rva,
                                     std::uint32_t rel32,
                                     std::uint32_t insn_len = 5u) noexcept {
    return insn_rva + insn_len + rel32;
}
constexpr std::uint32_t context_address(std::uint32_t base, std::uint32_t esi) noexcept {
    return base + esi - kCtxBias;
}
constexpr std::uint32_t folded_context(std::uint32_t base) noexcept {
    return context_address(base, kFoldEsi);
}
constexpr std::uint32_t table_base(std::uint32_t edi0, std::uint32_t esi) noexcept {
    return edi0 + esi - kTableBias;
}
constexpr std::uint32_t selector_read_addr(std::uint32_t table,
                                           std::uint8_t selector) noexcept {
    return table + static_cast<std::uint32_t>(selector) - 1u - kTableDisp;
}
constexpr std::uint32_t next_selector(std::uint32_t ctx8_word) noexcept {
    return (~ctx8_word + 1u) & 0xFFu;
}
constexpr std::uint32_t dispatch_target(std::uint32_t slot,
                                        std::uint32_t addend) noexcept {
    return slot + addend;
}
constexpr std::uint32_t rekey_ebx(std::uint32_t ecx, std::uint32_t edx) noexcept {
    return ecx + (edx << 1) - kRekeyBias;
}
constexpr std::uint32_t sbb_key(std::uint32_t ebx, bool cf) noexcept {
    return ebx - kKeySbb - (cf ? 1u : 0u);
}
inline std::uint32_t decode_word(std::uint32_t raw, std::uint32_t ebx,
                                 std::uint32_t edx) noexcept {
    const std::uint32_t a = raw ^ ebx;
    const std::uint32_t b = ~a;
    const std::uint32_t c = b + edx + kEaxAdd;
    const std::uint32_t d = ror32(c, 1);
    const std::uint32_t e = d + 1u;
    return ~e;
}
void init_context_window(std::uint8_t* ctx, std::uint32_t seed) noexcept;
std::uint8_t  context_selector(const std::uint8_t* ctx, bool drifted) noexcept;
std::uint32_t context_word(const std::uint8_t* ctx, std::uint8_t off) noexcept;
const NativeEntry* find_native_entry(std::uint32_t rva) noexcept;
const NativeEntry* find_xut_entry(std::uint32_t rva) noexcept;
const AddendStub*  find_addend(std::uint32_t addend) noexcept;
const BandExit*    find_band_exit(std::uint32_t rva) noexcept;
bool is_blocking_opcode(std::uint8_t opcode) noexcept;
const char* blocking_opcode_name(std::uint8_t opcode) noexcept;
bool is_iretd_gate(std::uint32_t rva) noexcept;
}
}
#endif
