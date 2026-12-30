#ifndef VMP312_VM_RUNTIME_HPP
#define VMP312_VM_RUNTIME_HPP
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include "../third-party/devirt/vm_context_full.hpp"
namespace vmp312 {
namespace runtime {
using VmContext = devirt::vmctx::FullVmContext;
using u8  = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
inline constexpr u32 kImageSize          = 0x05848000u;
inline constexpr u32 kDumpImageBase      = 0x007C0000u;
inline constexpr u32 kOriginalImageBase  = 0x00400000u;
inline constexpr u32 kGuiDispatchRva     = 0x044B7A77u;
inline constexpr u32 kGuiStubRva         = 0x044B7A83u;
inline constexpr u32 kGuiAddend          = 0x00014A7Eu;
inline constexpr u32 kGuiMirrorDispatchRva = 0x0202E05Au;
inline constexpr u32 kGuiMirrorAddend    = 0xFFFFBE52u;
inline constexpr u32 kGuiLookupRva       = 0x044EF065u;
inline constexpr u32 kGuiTableReadRva    = 0x044EF074u;
inline constexpr u32 kGuiRekeyRva        = 0x044EF089u;
inline constexpr u32 kGuiLookupMirrorRva = 0x02021D65u;
inline constexpr u32 kGuiCtxMagicRva     = 0x044EF03Eu;
inline constexpr u32 kGuiFoldRva         = 0x044EF056u;
inline constexpr u32 kConPrefixRva       = 0x0435FEE5u;
inline constexpr u32 kConDispatchRva     = 0x0435FEEDu;
inline constexpr u32 kConIretdGateRva    = 0x044B576Eu;
inline constexpr u32 kConFetchRva        = 0x04418652u;
inline constexpr u32 kVmBandLo           = 0x044A0000u;
inline constexpr u32 kVmBandHi           = 0x044F8000u;
inline constexpr u32 kCtxBias            = 0x5A1E4780u;
inline constexpr u32 kFoldA              = 0x07E4DB66u;
inline constexpr u32 kFoldB              = 0x52396C1Eu;
inline constexpr u32 kFoldSum            = kFoldA + kFoldB;
inline constexpr u32 kTableDisp          = 0x0000001Fu;
inline constexpr u32 kRekeyBias          = 0x67F0BCDBu;
inline constexpr u32 kKeySbb             = 0x1DA3D11Au;
inline constexpr u32 kEaxAdd1            = 0x1D20CAB5u;
inline constexpr u32 kEspBias            = 0x51265F8Du;
inline constexpr u32 kEaxSub             = 0x79993BA5u;
inline constexpr u32 kEaxMul9            = 0x3D862D37u;
inline constexpr u32 kCtxMagic           = 0xBDB14F3Eu;
inline constexpr u32 kCtxSlotMagic        = 0x00u;
inline constexpr u32 kCtxSlotStage        = 0x05u;
inline constexpr u32 kCtxSlotNextSel      = 0x08u;
inline constexpr u32 kCtxSlotSelector     = 0x09u;
inline constexpr u32 kCtxSlotSignByte     = 0x0Cu;
inline constexpr std::size_t kStreamBytes = 259u;
inline constexpr std::size_t kCtxBytes    = 13u;
inline constexpr std::size_t kCtxCaptureBytes = 32u;
inline constexpr u32 kG208TailRva        = 0x03344CA8u;
inline constexpr u32 kG212TailRva        = 0x042928E2u;
inline constexpr u32 kG213HelperTailRva  = 0x0424E30Au;
inline constexpr u32 kG213SiblingRva     = 0x04370583u;
inline constexpr u32 kG210Ror2Rva        = 0x042D4718u;
extern const u8 kEvGuiDispatch[24];
extern const u8 kEvGuiSecondaryDispatch[24];
extern const u8 kEvGuiLookupCore[208];
extern const u8 kEvConDispatch[20];
extern const u8 kEvConJmpEbp[4];
extern const u8 kEvW212Fetch[16];
extern const u8 kEvG208Tail[89];
extern const u8 kEvG212Tail[15];
extern const u8 kEvKeyRoll[2];
extern const u8 kEvAdcEbp[2];
extern const std::size_t kEvGuiLookupCoreLen;
enum class Status : u32 {
    Ok = 0u,
    BadArgument,
    UnmappedRead,
    UnmappedWrite,
    StackOverflow,
    StackUnderflow,
    BudgetExhausted,
    UnknownOpcode,
    UnknownHandler,
    UnknownHelper,
    SelectorMissing,
    KeyStateInvalid,
    EntryGateBlocked,
    FrameOverflow,
    FrameUnderflow,
    EvidenceMismatch,
};
const char* status_name(Status s) noexcept;
enum class DispatchMode : u8 {
    ThreadedJmpEbp = 0u,
    GuiAddendJmpEcX = 1u,
    SelectorWindow  = 2u,
};
const char* dispatch_mode_name(DispatchMode m) noexcept;
enum class HandlerId : u8 {
    H201 = 0u,
    H202,
    H203,
    H204,
    H205,
    H206,
    H207,
    H208,
    H209,
    H210,
    H211,
    H212,
    H213,
    H214,
    H215,
    H216,
    H217,
    Count
};
enum class HelperId : u8 {
    FuncA = 0u,
    Resolver,
    F08,
    F10,
    F11,
    F16Byte,
    F16Stream,
    Count
};
enum class HelperChain : u8 {
    W212FetchToDispatch,
    W208FetchToRelay,
    W213AddToTail,
    F08Loop,
    F10Address,
    F11Branch,
    F16ByteLoop,
    F16StreamLoop,
    FuncALoop,
    ResolverCall,
    Count
};
enum class BranchKind : u8 {
    Jb, Jae, Je, Jne, Jl, Jle, Ja, Jno, Jo, Js, Jns,
};
struct KeyState {
    u32 rolling_key{0u};
    u32 ecx{0u};
    u32 edx{0u};
    u32 ebp{0u};
    u32 esi{0u};
    u32 staged{0u};
    u32 table_base{0u};
    u32 selector{0u};
    u32 next_selector{0u};
    bool carry{false};
    bool overflow{false};
    bool valid{false};
};
struct VmFrame {
    u32 eax{0u}, ebx{0u}, ecx{0u}, edx{0u};
    u32 esi{0u}, edi{0u}, ebp{0u}, esp{0u}, eip{0u}, eflags{0u};
    u32 vm_eip{0u}, vm_eflags{0u}, vm_esp{0u}, vm_ebp{0u};
    KeyState key{};
};
struct StepRecord {
    u32 step{0u};
    u32 opcode_rva{0u};
    u8  raw_byte{0u};
    u8  opcode{0u};
    HandlerId handler{HandlerId::Count};
    u32 handler_rva{0u};
    u32 next_rva{0u};
    u32 key_before{0u};
    u32 key_after{0u};
    Status status{Status::Ok};
};
using OpcodeResolver = bool (*)(u8 opcode, const VmContext& ctx,
                                u32* handler_rva, void* user);
struct RuntimeConfig {
    DispatchMode mode{DispatchMode::ThreadedJmpEbp};
    u32 image_base{0u};
    u32 entry_rva{kConFetchRva};
    u32 exit_rva{0u};
    u32 max_steps{4096u};
    u32 addend{kGuiAddend};
    OpcodeResolver resolver{nullptr};
    void* resolver_user{nullptr};
};
struct RunResult {
    u32 steps{0u};
    u32 fetch_count{0u};
    u32 handler_count{0u};
    u32 helper_count{0u};
    u32 branch_count{0u};
    u32 final_rva{0u};
    u32 final_key{0u};
    Status status{Status::Ok};
    std::vector<StepRecord> trace;
};
struct HandlerEntry {
    HandlerId id;
    u32 rva;
    const char* name;
    const char* family;
    const char* evidence;
};
struct HelperEntry {
    HelperId id;
    u32 rva;
    const char* name;
    const char* evidence;
};
u32 ror32(u32 v, unsigned n) noexcept;
u32 rol32(u32 v, unsigned n) noexcept;
u32 bswap32(u32 v) noexcept;
u32 load32_le(const u8* p) noexcept;
void store32_le(u8* p, u32 v) noexcept;
bool in_vm_band(u32 rva) noexcept;
bool even_parity8(u8 v) noexcept;
u32 flags_after_xor8(u32 eflags, u8 result) noexcept;
u32 flags_after_sub32(u32 eflags, u32 old, u32 sub, u32 result) noexcept;
u32 flags_after_add32(u32 eflags, u32 a, u32 b, u32 result) noexcept;
u8 decode8(u8 raw, u8 key) noexcept;
u8 inverse_decode8(u8 opcode, u8 key) noexcept;
u32 evolve_key(u32 key, u32 ecx, u32 edx, u32 ebp,
               bool carry, bool overflow) noexcept;
u32 selector_read_address(u32 table_base, u32 selector) noexcept;
u32 next_selector_from(u32 ctx_next_sel_dword) noexcept;
class VmRuntime {
public:
    explicit VmRuntime(RuntimeConfig cfg = RuntimeConfig{}) noexcept;
    bool verify_evidence() const noexcept;
    static std::size_t handler_count() noexcept;
    static const HandlerEntry& handler_entry(std::size_t i) noexcept;
    static const HandlerEntry* handler_by_rva(u32 rva) noexcept;
    static const HandlerEntry* handler_by_id(HandlerId id) noexcept;
    static std::size_t helper_count() noexcept;
    static const HelperEntry& helper_entry(std::size_t i) noexcept;
    static const HelperEntry* helper_by_id(HelperId id) noexcept;
    static const char* chain_name(HelperChain chain) noexcept;
    static const char* branch_name(BranchKind kind) noexcept;
    Status load_key_context(VmContext& ctx, const u8* stream,
                            std::size_t stream_len,
                            const u8* ctx_window,
                            std::size_t ctx_window_len) noexcept;
    const KeyState& key_state() const noexcept { return key_; }
    KeyState& key_state() noexcept { return key_; }
    Status decode_selector(u32* raw_word, u32* selector) const noexcept;
    Status enter(VmContext& ctx, u32 entry_rva) noexcept;
    Status leave(VmContext& ctx) noexcept;
    std::size_t frame_depth() const noexcept { return frames_.size(); }
    Status switch_context(VmContext& ctx, u32 next_rva) noexcept;
    bool branch_taken(BranchKind kind, const VmContext& ctx) const noexcept;
    Status invoke_helper(HelperId id, VmContext& ctx) noexcept;
    Status run_chain(HelperChain chain, VmContext& ctx) noexcept;
    Status dispatch(HandlerId id, VmContext& ctx, StepRecord* rec = nullptr) noexcept;
    Status step(VmContext& ctx, StepRecord* rec = nullptr) noexcept;
    Status run(VmContext& ctx, RunResult* result = nullptr) noexcept;
    const RuntimeConfig& config() const noexcept { return cfg_; }
    void set_config(const RuntimeConfig& cfg) noexcept { cfg_ = cfg; }
private:
    RuntimeConfig cfg_;
    KeyState key_{};
    std::array<u8, kStreamBytes> stream_{};
    std::size_t stream_len_{0u};
    std::array<u8, kCtxBytes> window_{};
    std::vector<VmFrame> frames_{};
    u32 step_index_{0u};
    u32 fetched_{0u};
    u32 handlers_{0u};
    u32 helpers_{0u};
    u32 branches_{0u};
    Status fetch_and_decode(VmContext& ctx, StepRecord& rec) noexcept;
    Status choose_handler(u8 opcode, const VmContext& ctx,
                          HandlerId* id, u32* rva) const noexcept;
    Status resolve_next_rva(const VmContext& ctx, u32* rva) const noexcept;
    Status check_entry_gate(const VmContext& ctx) const noexcept;
    void mirror_vm_state(VmContext& ctx) noexcept;
};
}
}
#endif
