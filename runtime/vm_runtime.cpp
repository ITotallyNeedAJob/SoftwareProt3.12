#include "vm_runtime.hpp"
#include "devirt/vm_context_full.hpp"
#include "devirt/types.hpp"
#include "handlers/vm_runtime/handler_04284b13.hpp"
#include "handlers/vm_runtime/handler_034a9cf.hpp"
#include "handlers/vm_runtime/handler_0408d303.hpp"
#include "handlers/vm_runtime/handler_0426232a.hpp"
#include "handlers/vm_runtime/handler_02299a3.hpp"
#include "handlers/vm_runtime/handler_04390720.hpp"
#include "handlers/vm_runtime/handler_02f1ab0.hpp"
#include "handlers/vm_runtime/handler_0450fd74.hpp"
#include "handlers/vm_runtime/handler_043e108e.hpp"
#include "handlers/vm_runtime/handler_042d46e6.hpp"
#include "handlers/vm_runtime/handler_0200790.hpp"
#include "handlers/vm_runtime/handler_0418652.hpp"
#include "handlers/vm_runtime/handler_0363b0f.hpp"
#include "handlers/vm_runtime/handler_042f851b.hpp"
#include "handlers/vm_runtime/handler_0428043d.hpp"
#include "handlers/vm_runtime/handler_021a8a0.hpp"
#include "handlers/vm_runtime/handler_031312c.hpp"
#include "helpers/vm_runtime/func_a.hpp"
#include "helpers/vm_runtime/resolver_state.hpp"
#include "helpers/vm_runtime/f08_helper.hpp"
#include "helpers/vm_runtime/f10_addr_helper.hpp"
#include "helpers/vm_runtime/f11_helper.hpp"
#include "helpers/vm_runtime/f16_byte_helper.hpp"
#include "helpers/vm_runtime/f16stream.hpp"
#include "tails/vm_runtime/tail_03344ca8.hpp"
#include "tails/vm_runtime/tail_042928e2.hpp"
#include "tails/vm_runtime/tail_pair_424e30a_4370583.hpp"
#include <algorithm>
#include <cstring>
#include <limits>
namespace vmp311 {
namespace runtime {
const u8 kEvGuiDispatch[24] = {
    0x0F,0xB6,0x44,0x25,0xFA,0x83,0xD5,0xFA,0xF7,0x5C,0x24,0x0C,
    0x87,0x4C,0x24,0x04,0x81,0xC1,0x7E,0x4A,0x01,0x00,0xFF,0xE1,
};
const u8 kEvGuiSecondaryDispatch[24] = {
    0x0F,0xB6,0x44,0x25,0xFA,0x83,0xD5,0xFA,0xF7,0x5C,0x24,0x0C,
    0x87,0x4C,0x24,0x04,0x81,0xC1,0x52,0xBE,0xFF,0xFF,0xFF,0xE1,
};
const u8 kEvGuiLookupCore[208] = {
    0xC7,0x84,0x34,0x80,0xB8,0xE1,0xA5,0x3E,0x4F,0xB1,0xBD,0xFF,0xC1,0x36,0x66,0x44,
    0x89,0x84,0x33,0x80,0xB8,0xE1,0xA5,0x48,0x8D,0x86,0x9A,0x24,0x1B,0xF8,0x4D,0x8D,
    0xBC,0x07,0xE2,0x93,0xC6,0xAD,0x44,0x0F,0xB6,0x84,0x34,0x89,0xB8,0xE1,0xA5,0x48,
    0x99,0x44,0x0F,0xBE,0xE8,0x43,0x8B,0x44,0x07,0xE1,0x0F,0xBE,0xBC,0x34,0x8C,0xB8,
    0xE1,0xA5,0x4C,0x87,0x84,0x34,0x85,0xB8,0xE1,0xA5,0x48,0x8D,0x9C,0x51,0x25,0x43,
    0x0F,0x98,0x41,0x33,0xC3,0x44,0x09,0x6C,0x14,0x08,0xF7,0xD0,0xF7,0x9C,0x34,0x88,
    0xB8,0xE1,0xA5,0x8D,0x84,0x10,0xB5,0xCA,0x20,0x1D,0x0F,0xB7,0xEE,0xC1,0x4C,0x94,
    0x07,0x69,0x4E,0x8D,0xA4,0x47,0x8D,0x5F,0x26,0x51,0xD1,0xC8,0xFF,0xC0,0x0F,0xC0,
    0xAC,0x34,0x87,0xB8,0xE1,0xA5,0x49,0x0F,0xA3,0xD4,0xC0,0x6C,0x94,0x01,0x62,0xF7,
    0xD0,0x13,0xCD,0x48,0x81,0xDB,0x1A,0xD1,0xA3,0x1D,0x8D,0x84,0x08,0x5B,0xC4,0x66,
    0x86,0x0F,0x91,0xC3,0x4C,0x8D,0x84,0xED,0x37,0x2D,0x86,0x3D,0x4C,0x33,0xD8,0x48,
    0x63,0xC0,0x45,0x23,0xC5,0x4C,0x13,0xF0,0x66,0xF7,0x9C,0x34,0x83,0xB8,0xE1,0xA5,
    0x66,0x0F,0xBA,0xFB,0x24,0x4C,0x89,0xB4,0x34,0x80,0xB8,0xE1,0xA5,0xC2,0x08,0x00,
};
const std::size_t kEvGuiLookupCoreLen = 208u;
const u8 kEvConDispatch[20] = {
    0xBA,0x2D,0x1B,0x2C,0x15,0x0F,0xB6,0xCA,0xFF,0xE5,
    0x2B,0xD1,0x8D,0x7C,0x8F,0xF7,0xFE,0xC9,0x0F,0xA3,
};
const u8 kEvConJmpEbp[4] = { 0xFF,0xE5,0x2B,0xD1 };
const u8 kEvW212Fetch[16] = {
    0x0F,0xB6,0x4F,0xFF,0x83,0xC7,0xFF,0x32,0xCB,0xD0,0xC9,
    0xF6,0xD1,0x80,0xC1,0x97,
};
const u8 kEvG208Tail[89] = {
    0x81,0xB4,0x0C,0xC0,0x87,0x66,0xD4,0x93,0x35,0x8C,0xD5,0xFE,0xC8,0xD0,0xCA,0xC0,
    0xF1,0x45,0xF6,0xD2,0x40,0x80,0xD2,0x97,0x58,0x80,0xE9,0x1E,0xD0,0xC2,0x32,0xDA,
    0xB8,0x8E,0x5C,0xB0,0x29,0x8B,0x84,0x06,0x72,0xA3,0x4F,0xD6,0xB9,0xAC,0xD6,0x97,
    0xD7,0x8D,0x8C,0x89,0x0E,0x0E,0xA8,0xC8,0x8B,0x4C,0x26,0x04,0x68,0x14,0xB7,0x02,
    0x44,0x81,0xC6,0x04,0x00,0x00,0x00,0xC0,0x6C,0x24,0x03,0xC5,0x13,0xC1,0x89,0x06,
    0xF7,0x54,0x24,0x00,0xE8,0x98,0x74,0xF8,0x00,
};
const u8 kEvG212Tail[15] = {
    0xFE,0x4C,0x24,0x01,0x03,0xC2,0xF6,0x54,0x24,0x02,0xE9,0xC7,0x87,0x24,0x00,
};
const u8 kEvKeyRoll[2] = { 0x33u, 0xD9u };
const u8 kEvAdcEbp[2]  = { 0x13u, 0xE9u };
namespace {
constexpr HandlerEntry kHandlers[] = {
    {HandlerId::H201, 0x04284B13u, "h284b13", "F08",    "W201 S05-01 196 live captures"},
    {HandlerId::H202, 0x0434A9CFu, "h34a9cf", "F12",    "W202 S05-02 2 W1C + Unicorn"},
    {HandlerId::H203, 0x0408D303u, "h408d303","tramp",  "W203 S05-03 4 W1C"},
    {HandlerId::H204, 0x0426232Au, "h26232a", "scatter","W204 S05-04 191 W1C"},
    {HandlerId::H205, 0x042299A3u, "h2299a3", "F07",    "W205 S05-05 6 W1C"},
    {HandlerId::H206, 0x04390720u, "h390720", "F03+",   "W206 S05-06 1269 W1C"},
    {HandlerId::H207, 0x042F1AB0u, "h2f1ab0", "F06",    "W207 S05-07 108 W1C"},
    {HandlerId::H208, 0x0450FD74u, "h450fd74","F03",    "W208 S05-08 8 KAT + G208 tail"},
    {HandlerId::H209, 0x043E108Eu, "h3e108e", "F11cls", "W209 S05-09 118 W1C"},
    {HandlerId::H210, 0x042D46E6u, "h2d46e6", "F13tail","W210 S05-10 229 W1A"},
    {HandlerId::H211, 0x04200790u, "h200790", "F14",    "W211 S05-11 2 W1C"},
    {HandlerId::H212, 0x04418652u, "h418652", "F03ext", "W212 S05-12 1013 + G212 tail"},
    {HandlerId::H213, 0x04363B0Fu, "h363b0f", "ADD",    "W213 S05-13 7 states + G213 tails"},
    {HandlerId::H214, 0x042F851Bu, "h2f851b", "F09gate","W214 S05-14 11 W1C"},
    {HandlerId::H215, 0x0428043Du, "h28043d", "F03",    "W215 S05-15 70 W1C"},
    {HandlerId::H216, 0x0421A8A0u, "h21a8a0", "F09",    "W216 S05-16 167 W1C"},
    {HandlerId::H217, 0x0431312Cu, "h31312c", "F09/F10","W217 S05-17 92 W1C"},
};
static_assert(sizeof(kHandlers) / sizeof(kHandlers[0]) ==
              static_cast<std::size_t>(HandlerId::Count), "handler catalogue size");
constexpr HelperEntry kHelpers[] = {
    {HelperId::FuncA,     0x02BE7305u, "func_a",         "W218 s06 6 captures + G218 closure"},
    {HelperId::Resolver,  0x02FEA333u, "resolver",       "W219 s07 6 captures"},
    {HelperId::F08,       0x053B9B57u, "f08_helper",     "W220 s08 12 vectors"},
    {HelperId::F10,       0x056126D7u, "f10_addr",       "W221 s09 10 captures"},
    {HelperId::F11,       0x0559B717u, "f11_helper",     "W222 s10 12 vectors"},
    {HelperId::F16Byte,   0x05705080u, "f16_byte",       "W223 s11 7 captures + G223 closure"},
    {HelperId::F16Stream, 0x056BDD96u, "f16_stream",     "W224 s12 11 captures"},
};
static_assert(sizeof(kHelpers) / sizeof(kHelpers[0]) ==
              static_cast<std::size_t>(HelperId::Count), "helper catalogue size");
struct KnownTransition { u8 opcode; u32 rvas[5]; std::size_t count; };
constexpr KnownTransition kKnownTransitions[] = {
    {0x01u, {0x04284B13u,0x0434A9CFu,0x0426232Au,0x042299A3u,0x04390720u}, 5u},
};
}
const char* status_name(Status s) noexcept {
    switch (s) {
        case Status::Ok:              return "ok";
        case Status::BadArgument:     return "bad-argument";
        case Status::UnmappedRead:    return "unmapped-read";
        case Status::UnmappedWrite:   return "unmapped-write";
        case Status::StackOverflow:   return "stack-overflow";
        case Status::StackUnderflow:  return "stack-underflow";
        case Status::BudgetExhausted: return "budget-exhausted";
        case Status::UnknownOpcode:   return "unknown-opcode";
        case Status::UnknownHandler:  return "unknown-handler";
        case Status::UnknownHelper:   return "unknown-helper";
        case Status::SelectorMissing: return "selector-missing";
        case Status::KeyStateInvalid: return "key-state-invalid";
        case Status::EntryGateBlocked:return "entry-gate-blocked";
        case Status::FrameOverflow:   return "frame-overflow";
        case Status::FrameUnderflow:  return "frame-underflow";
        case Status::EvidenceMismatch:return "evidence-mismatch";
    }
    return "unknown";
}
const char* dispatch_mode_name(DispatchMode m) noexcept {
    switch (m) {
        case DispatchMode::ThreadedJmpEbp:  return "threaded-jmp-ebp";
        case DispatchMode::GuiAddendJmpEcX: return "gui-addend-jmp-ecx";
        case DispatchMode::SelectorWindow:  return "selector-window";
    }
    return "unknown";
}
std::size_t VmRuntime::handler_count() noexcept {
    return sizeof(kHandlers) / sizeof(kHandlers[0]);
}
const HandlerEntry& VmRuntime::handler_entry(std::size_t i) noexcept {
    return kHandlers[std::min(i, handler_count() - 1u)];
}
const HandlerEntry* VmRuntime::handler_by_rva(u32 rva) noexcept {
    for (const auto& h : kHandlers) if (h.rva == rva) return &h;
    return nullptr;
}
const HandlerEntry* VmRuntime::handler_by_id(HandlerId id) noexcept {
    const auto i = static_cast<std::size_t>(id);
    return i < handler_count() ? &kHandlers[i] : nullptr;
}
std::size_t VmRuntime::helper_count() noexcept {
    return sizeof(kHelpers) / sizeof(kHelpers[0]);
}
const HelperEntry& VmRuntime::helper_entry(std::size_t i) noexcept {
    return kHelpers[std::min(i, helper_count() - 1u)];
}
const HelperEntry* VmRuntime::helper_by_id(HelperId id) noexcept {
    const auto i = static_cast<std::size_t>(id);
    return i < helper_count() ? &kHelpers[i] : nullptr;
}
const char* VmRuntime::chain_name(HelperChain c) noexcept {
    switch (c) {
        case HelperChain::W212FetchToDispatch: return "w212-fetch->g212-tail->jmp-ebp";
        case HelperChain::W208FetchToRelay:    return "w208-fetch->g208-tail->relay";
        case HelperChain::W213AddToTail:       return "w213-add->g213-tail->sibling";
        case HelperChain::F08Loop:             return "f08-loop";
        case HelperChain::F10Address:          return "f10-address";
        case HelperChain::F11Branch:           return "f11-branch";
        case HelperChain::F16ByteLoop:         return "f16-byte-loop";
        case HelperChain::F16StreamLoop:       return "f16-stream-loop";
        case HelperChain::FuncALoop:           return "func-a-loop";
        case HelperChain::ResolverCall:        return "resolver-call";
        case HelperChain::Count:               break;
    }
    return "unknown";
}
const char* VmRuntime::branch_name(BranchKind k) noexcept {
    switch (k) {
        case BranchKind::Jb:  return "jb";
        case BranchKind::Jae: return "jae";
        case BranchKind::Je:  return "je";
        case BranchKind::Jne: return "jne";
        case BranchKind::Jl:  return "jl";
        case BranchKind::Jle: return "jle";
        case BranchKind::Ja:  return "ja";
        case BranchKind::Jno: return "jno";
        case BranchKind::Jo:  return "jo";
        case BranchKind::Js:  return "js";
        case BranchKind::Jns: return "jns";
    }
    return "unknown";
}
u32 ror32(u32 v, unsigned n) noexcept {
    n &= 31u;
    return n == 0u ? v : ((v >> n) | (v << (32u - n)));
}
u32 rol32(u32 v, unsigned n) noexcept {
    n &= 31u;
    return n == 0u ? v : ((v << n) | (v >> (32u - n)));
}
u32 bswap32(u32 v) noexcept {
    return ((v & 0x000000FFu) << 24u) | ((v & 0x0000FF00u) << 8u) |
           ((v & 0x00FF0000u) >> 8u)  | ((v & 0xFF000000u) >> 24u);
}
u32 load32_le(const u8* p) noexcept {
    return static_cast<u32>(p[0]) | (static_cast<u32>(p[1]) << 8u) |
           (static_cast<u32>(p[2]) << 16u) | (static_cast<u32>(p[3]) << 24u);
}
void store32_le(u8* p, u32 v) noexcept {
    for (unsigned i = 0u; i < 4u; ++i)
        p[i] = static_cast<u8>(v >> (8u * i));
}
bool in_vm_band(u32 rva) noexcept { return rva >= kVmBandLo && rva < kVmBandHi; }
bool even_parity8(u8 v) noexcept {
    v = static_cast<u8>(v ^ (v >> 4u));
    v = static_cast<u8>(v ^ (v >> 2u));
    v = static_cast<u8>(v ^ (v >> 1u));
    return (v & 1u) == 0u;
}
u32 flags_after_xor8(u32 eflags, u8 result) noexcept {
    u32 f = eflags & ~0x08D5u;
    if (even_parity8(result))        f |= 0x004u;
    if (result == 0u)                f |= 0x040u;
    if ((result & 0x80u) != 0u)      f |= 0x080u;
    return f;
}
u32 flags_after_sub32(u32 eflags, u32 old, u32 sub, u32 result) noexcept {
    u32 f = eflags & ~0x08D5u;
    if (old < sub) f |= 0x001u;
    if (even_parity8(static_cast<u8>(result))) f |= 0x004u;
    if (((old ^ sub ^ result) & 0x10u) != 0u) f |= 0x010u;
    if (result == 0u) f |= 0x040u;
    if ((result & 0x80000000u) != 0u) f |= 0x080u;
    if (((old ^ sub) & (old ^ result) & 0x80000000u) != 0u) f |= 0x800u;
    return f;
}
u32 flags_after_add32(u32 eflags, u32 a, u32 b, u32 result) noexcept {
    u32 f = eflags & ~0x08D5u;
    if (result < a) f |= 0x001u;
    if (even_parity8(static_cast<u8>(result))) f |= 0x004u;
    if (((a ^ b ^ result) & 0x10u) != 0u) f |= 0x010u;
    if (result == 0u) f |= 0x040u;
    if ((result & 0x80000000u) != 0u) f |= 0x080u;
    if (((a ^ b) & (a ^ result) & 0x80000000u) != 0u) f |= 0x800u;
    return f;
}
u8 decode8(u8 raw, u8 key) noexcept { return devirt::w212::decode8(raw, key); }
u8 inverse_decode8(u8 opcode, u8 key) noexcept {
    const u8 x = static_cast<u8>((opcode >> 1u) | (opcode << 7u));
    const u8 y = static_cast<u8>(~static_cast<u8>(x - 0x97u));
    return static_cast<u8>((y << 1u) | (y >> 7u)) ^ key;
}
u32 evolve_key(u32 key, u32 ecx, u32 edx, u32 ebp,
               bool carry, bool overflow) noexcept {
    u32 ebx = ecx + (edx << 1u) - kRekeyBias;
    u32 eax = (key - 1u) ^ ebx;
    eax = ~eax;
    eax = eax + edx + kEaxAdd1;
    eax = rol32(eax, 31u) + 1u;
    eax = ~eax - 1u;
    ebx -= kKeySbb + (carry ? 1u : 0u);
    ebx = (ebx & 0xFFFFFF00u) | (overflow ? 0u : 1u);
    eax = eax + ecx - kEaxSub;
    const u32 mix = (ebp & 0xFFFFu) * 9u + kEaxMul9;
    ebx ^= mix;
    (void)eax;
    return ebx;
}
u32 selector_read_address(u32 table_base, u32 selector) noexcept {
    return table_base + selector - 1u - kTableDisp;
}
u32 next_selector_from(u32 ctx_next_sel_dword) noexcept {
    return (0u - ctx_next_sel_dword) & 0xFFu;
}
VmRuntime::VmRuntime(RuntimeConfig cfg) noexcept : cfg_(cfg) {}
bool VmRuntime::verify_evidence() const noexcept {
    return kEvGuiDispatch[0] == 0x0Fu && kEvGuiDispatch[23] == 0xE1u &&
           kEvGuiSecondaryDispatch[18] == 0x52u &&
           kEvGuiLookupCoreLen == 208u &&
           kEvGuiLookupCore[0] == 0xC7u && kEvGuiLookupCore[207] == 0x00u &&
           kEvConDispatch[8] == 0xFFu && kEvConJmpEbp[0] == 0xFFu &&
           kEvConJmpEbp[1] == 0xE5u &&
           kEvW212Fetch[0] == 0x0Fu && kEvG208Tail[88] == 0x00u &&
           kEvG212Tail[0] == 0xFEu &&
           kEvKeyRoll[0] == 0x33u && kEvKeyRoll[1] == 0xD9u &&
           kEvAdcEbp[0] == 0x13u && kEvAdcEbp[1] == 0xE9u &&
           handler_count() == 17u && helper_count() == 7u;
}
Status VmRuntime::load_key_context(VmContext& ctx, const u8* stream,
                                   std::size_t stream_len,
                                   const u8* ctx_window,
                                   std::size_t ctx_window_len) noexcept {
    if (stream == nullptr || ctx_window == nullptr ||
        stream_len < kStreamBytes || ctx_window_len < kCtxBytes)
        return Status::BadArgument;
    std::memcpy(stream_.data(), stream, kStreamBytes);
    std::memcpy(window_.data(), ctx_window, kCtxBytes);
    stream_len_ = kStreamBytes;
    key_.rolling_key = ctx.ebx;
    key_.ecx = ctx.ecx;
    key_.edx = ctx.edx;
    key_.ebp = ctx.ebp;
    key_.esi = ctx.esi;
    key_.staged = load32_le(window_.data() + kCtxSlotStage);
    key_.table_base = ctx.edi + ctx.esi - kFoldSum;
    key_.selector = window_[kCtxSlotSelector];
    key_.next_selector =
        next_selector_from(load32_le(window_.data() + kCtxSlotNextSel));
    key_.carry = ctx.flag(devirt::vmctx::Flag::CF);
    key_.overflow = ctx.flag(devirt::vmctx::Flag::OF);
    key_.valid = true;
    return Status::Ok;
}
Status VmRuntime::decode_selector(u32* raw_word, u32* selector) const noexcept {
    if (!key_.valid || raw_word == nullptr || selector == nullptr)
        return Status::KeyStateInvalid;
    const u32 s = key_.selector & 0xFFu;
    if (s >= kStreamBytes) return Status::SelectorMissing;
    *raw_word = load32_le(stream_.data() + s);
    *selector = s;
    return Status::Ok;
}
Status VmRuntime::check_entry_gate(const VmContext& ctx) const noexcept {
    if (ctx.eip != 0u && ctx.eip - cfg_.image_base != kConIretdGateRva &&
        ctx.eip - cfg_.image_base > kImageSize)
        return Status::EntryGateBlocked;
    return Status::Ok;
}
Status VmRuntime::enter(VmContext& ctx, u32 entry_rva) noexcept {
    if (frames_.size() >= 64u) return Status::FrameOverflow;
    const Status gate = check_entry_gate(ctx);
    if (gate != Status::Ok) return gate;
    VmFrame f;
    f.eax = ctx.eax; f.ebx = ctx.ebx; f.ecx = ctx.ecx; f.edx = ctx.edx;
    f.esi = ctx.esi; f.edi = ctx.edi; f.ebp = ctx.ebp; f.esp = ctx.esp;
    f.eip = ctx.eip; f.eflags = ctx.eflags;
    f.vm_eip = ctx.vm_eip; f.vm_eflags = ctx.vm_eflags;
    f.vm_esp = ctx.vm_esp; f.vm_ebp = ctx.vm_ebp;
    f.key = key_;
    frames_.push_back(f);
    ctx.eip = cfg_.image_base + entry_rva;
    ctx.vm_eip = ctx.edi;
    ctx.vm_ebp = ctx.ebp;
    ctx.vm_esp = ctx.esp;
    ctx.vm_eflags = ctx.eflags;
    ctx.last_error = devirt::vmctx::VmStatus::Ok;
    return Status::Ok;
}
Status VmRuntime::leave(VmContext& ctx) noexcept {
    if (frames_.empty()) return Status::FrameUnderflow;
    const VmFrame f = frames_.back();
    frames_.pop_back();
    ctx.eax = f.eax; ctx.ebx = f.ebx; ctx.ecx = f.ecx; ctx.edx = f.edx;
    ctx.esi = f.esi; ctx.edi = f.edi; ctx.ebp = f.ebp; ctx.esp = f.esp;
    ctx.eip = f.eip; ctx.eflags = f.eflags;
    ctx.vm_eip = f.vm_eip; ctx.vm_eflags = f.vm_eflags;
    ctx.vm_esp = f.vm_esp; ctx.vm_ebp = f.vm_ebp;
    key_ = f.key;
    return Status::Ok;
}
Status VmRuntime::switch_context(VmContext& ctx, u32 next_rva) noexcept {
    if (next_rva >= kImageSize) return Status::BadArgument;
    const u32 va = cfg_.image_base + next_rva;
    ctx.eip = va;
    ctx.vm_eip = ctx.edi;
    ctx.vm_ebp = ctx.ebp;
    ctx.vm_eflags = ctx.eflags;
    if (cfg_.mode == DispatchMode::ThreadedJmpEbp) ctx.ebp = va;
    return Status::Ok;
}
void VmRuntime::mirror_vm_state(VmContext& ctx) noexcept {
    ctx.vm_eflags = ctx.eflags;
    ctx.vm_ebp = ctx.ebp;
    ctx.vm_esp = ctx.esp;
}
bool VmRuntime::branch_taken(BranchKind kind, const VmContext& ctx) const noexcept {
    const bool cf = ctx.flag(devirt::vmctx::Flag::CF);
    const bool pf = ctx.flag(devirt::vmctx::Flag::PF);
    const bool zf = ctx.flag(devirt::vmctx::Flag::ZF);
    const bool sf = ctx.flag(devirt::vmctx::Flag::SF);
    const bool of = ctx.flag(devirt::vmctx::Flag::OF);
    switch (kind) {
        case BranchKind::Jb:  return cf;
        case BranchKind::Jae: return !cf;
        case BranchKind::Je:  return zf;
        case BranchKind::Jne: return !zf;
        case BranchKind::Jl:  return sf != of;
        case BranchKind::Jle: return zf || (sf != of);
        case BranchKind::Ja:  return !cf && !zf;
        case BranchKind::Jno: return !of;
        case BranchKind::Jo:  return of;
        case BranchKind::Js:  return sf;
        case BranchKind::Jns: return !sf;
    }
    (void)pf;
    return false;
}
Status VmRuntime::invoke_helper(HelperId id, VmContext& ctx) noexcept {
    const Status gate = check_entry_gate(ctx);
    if (gate != Status::Ok) return gate;
    switch (id) {
        case HelperId::FuncA:     devirt::native::func_a(ctx); break;
        case HelperId::Resolver:  devirt::native::vm_native_call_resolver(ctx); break;
        case HelperId::F08:       devirt::native::vm_f08_helper(ctx); break;
        case HelperId::F10:       devirt::native::vm_f10_addr_helper(ctx); break;
        case HelperId::F11:       devirt::native::vm_f11_helper(ctx); break;
        case HelperId::F16Byte:   devirt::native::vm_f16_byte_helper(ctx); break;
        case HelperId::F16Stream: devirt::native::vm_f16_stream_helper(ctx); break;
        case HelperId::Count:     return Status::UnknownHelper;
    }
    ++helpers_;
    mirror_vm_state(ctx);
    return ctx.last_error == devirt::vmctx::VmStatus::Ok
         ? Status::Ok : Status::UnmappedRead;
}
namespace {
bool add_g213_page(VmContext& ctx, u32 page_base, g213::Mem32& out) {
    if (!ctx.memory.is_mapped(page_base)) return false;
    std::array<u8, 4096u> buf{};
    if (!ctx.memory.read(page_base, buf.data(), buf.size())) return false;
    return out.add_window(page_base, buf.data(), buf.size());
}
g213::Regs to_g213_regs(const VmContext& ctx) {
    g213::Regs r{};
    r.eax = ctx.eax; r.ebx = ctx.ebx; r.ecx = ctx.ecx; r.edx = ctx.edx;
    r.esi = ctx.esi; r.edi = ctx.edi; r.ebp = ctx.ebp; r.esp = ctx.esp;
    r.eflags = ctx.eflags;
    return r;
}
void from_g213_regs(VmContext& ctx, const g213::Regs& r) {
    ctx.eax = r.eax; ctx.ebx = r.ebx; ctx.ecx = r.ecx; ctx.edx = r.edx;
    ctx.esi = r.esi; ctx.edi = r.edi; ctx.ebp = r.ebp; ctx.esp = r.esp;
    ctx.eflags = r.eflags;
}
}
Status VmRuntime::run_chain(HelperChain chain, VmContext& ctx) noexcept {
    switch (chain) {
        case HelperChain::W212FetchToDispatch: {
            u8 opcode = 0u;
            if (!devirt::w212::execute_fetch(ctx, opcode))
                return Status::UnmappedRead;
            if (!devirt::g212::execute_tail_042928E2(ctx))
                return Status::UnmappedRead;
            ++helpers_;
            break;
        }
        case HelperChain::W208FetchToRelay: {
            if (!devirt::vmctx::h450fd74(ctx)) return Status::UnmappedRead;
            if (!devirt::vmctx::h3344ca8(ctx)) return Status::UnmappedRead;
            ++helpers_;
            break;
        }
        case HelperChain::W213AddToTail: {
            (void)devirt::wave2::w213::h363b0f_execute(ctx);
            if (ctx.last_error != devirt::vmctx::VmStatus::Ok)
                return Status::UnmappedRead;
            g213::Mem32 mem;
            const u32 pages[8] = {
                ctx.esi & 0xFFFFF000u, (ctx.esi & 0xFFFFF000u) + 0x1000u,
                ctx.esp & 0xFFFFF000u, (ctx.esp & 0xFFFFF000u) + 0x1000u,
                ctx.edi & 0xFFFFF000u, (ctx.edi & 0xFFFFF000u) + 0x1000u,
                ctx.ebp & 0xFFFFF000u, (ctx.ebp & 0xFFFFF000u) + 0x1000u,
            };
            for (u32 p : pages) (void)add_g213_page(ctx, p, mem);
            g213::Regs out{};
            g213::TailCheckpoints cp{};
            if (!g213::helper_tail_424e30a(to_g213_regs(ctx), mem, out, cp))
                return Status::UnmappedRead;
            from_g213_regs(ctx, out);
            g213::SiblingEffects se{};
            if (!g213::sibling_core_4370583(out, mem, out, se))
                return Status::UnmappedRead;
            from_g213_regs(ctx, out);
            ++helpers_;
            break;
        }
        case HelperChain::F08Loop:             return invoke_helper(HelperId::F08, ctx);
        case HelperChain::F10Address:          return invoke_helper(HelperId::F10, ctx);
        case HelperChain::F11Branch:           return invoke_helper(HelperId::F11, ctx);
        case HelperChain::F16ByteLoop:         return invoke_helper(HelperId::F16Byte, ctx);
        case HelperChain::F16StreamLoop:       return invoke_helper(HelperId::F16Stream, ctx);
        case HelperChain::FuncALoop:           return invoke_helper(HelperId::FuncA, ctx);
        case HelperChain::ResolverCall:        return invoke_helper(HelperId::Resolver, ctx);
        case HelperChain::Count:               return Status::BadArgument;
    }
    ++branches_;
    mirror_vm_state(ctx);
    return ctx.last_error == devirt::vmctx::VmStatus::Ok
         ? Status::Ok : Status::UnmappedRead;
}
Status VmRuntime::dispatch(HandlerId id, VmContext& ctx, StepRecord* rec) noexcept {
    const HandlerEntry* e = handler_by_id(id);
    if (e == nullptr) return Status::UnknownHandler;
    const u32 key_before = ctx.ebx;
    const u32 opcode = rec != nullptr ? rec->opcode : 0u;
    (void)opcode;
    switch (id) {
        case HandlerId::H201:
            (void)devirt::vmctx::ebp_pop_bswap(ctx); break;
        case HandlerId::H202:
            devirt::h34a9cf::run(ctx); break;
        case HandlerId::H203:
            w203::handler_0408d303(ctx); break;
        case HandlerId::H204:
            w204::handler_0426232a(ctx); break;
        case HandlerId::H205:
            w205_h2299a3::handler_h2299a3(ctx); break;
        case HandlerId::H206:
            devirt::w206::execute_handler_04390720(ctx, nullptr); break;
        case HandlerId::H207:
            (void)devirt::w207::h2f1ab0_branch(ctx); break;
        case HandlerId::H208:
            if (!devirt::vmctx::h450fd74(ctx)) return Status::UnmappedRead;
            if (ctx.eip == kG208TailRva || ctx.eip == 0x042CC199u)
                ctx.eip = cfg_.image_base + ctx.eip;
            break;
        case HandlerId::H209:
            if (!w209::h3e108e::execute(ctx)) return Status::UnmappedRead;
            break;
        case HandlerId::H210:
            (void)devirt::h2d46e6::handler_042d46e6(ctx); break;
        case HandlerId::H211: {
            const w211::F14Result r = w211::handler_f14_decode(ctx);
            if (!r.ok) return Status::UnmappedRead;
            break;
        }
        case HandlerId::H212: {
            u8 op = 0u;
            if (!devirt::w212::execute_fetch(ctx, op)) return Status::UnmappedRead;
            (void)op;
            break;
        }
        case HandlerId::H213:
            (void)devirt::wave2::w213::h363b0f_execute(ctx); break;
        case HandlerId::H214: {
            const devirt::handlers::H2F851BResult r =
                devirt::handlers::handle_0x042F851B(ctx);
            if (!r.ok) return Status::UnmappedRead;
            break;
        }
        case HandlerId::H215:
            (void)devirt::vm::operand_fetch_0428043d(ctx); break;
        case HandlerId::H216:
            (void)w216_h21a8a0::handler_impl(ctx); break;
        case HandlerId::H217:
            vmprotect::w217::h31312c(ctx); break;
        case HandlerId::Count:
            return Status::UnknownHandler;
    }
    ++handlers_;
    mirror_vm_state(ctx);
    if (rec != nullptr) {
        rec->handler = id;
        rec->handler_rva = e->rva;
        rec->key_before = key_before;
        rec->key_after = ctx.ebx;
    }
    return ctx.last_error == devirt::vmctx::VmStatus::Ok
         ? Status::Ok : Status::UnmappedRead;
}
Status VmRuntime::fetch_and_decode(VmContext& ctx, StepRecord& rec) noexcept {
    if (cfg_.mode == DispatchMode::ThreadedJmpEbp) {
        u8 op = 0u;
        const u8 key_before = static_cast<u8>(ctx.ebx);
        if (!devirt::w212::execute_fetch(ctx, op)) return Status::UnmappedRead;
        rec.raw_byte = inverse_decode8(op, key_before);
        rec.opcode = op;
        ++fetched_;
        return Status::Ok;
    }
    if (cfg_.mode == DispatchMode::GuiAddendJmpEcX) {
        if (ctx.ebp < 6u) return Status::UnmappedRead;
        if (!ctx.memory.is_mapped(ctx.ebp - 6u)) return Status::UnmappedRead;
        const u8 raw = ctx.read_u8(ctx.ebp - 6u);
        if (!ctx.memory.is_mapped(ctx.esp + 4u) ||
            !ctx.memory.is_mapped(ctx.esp + 0xCu)) return Status::UnmappedRead;
        const u32 slot = ctx.read_u32(ctx.esp + 4u);
        const u32 stack_c = ctx.read_u32(ctx.esp + 0xCu);
        const bool cf = ctx.flag(devirt::vmctx::Flag::CF);
        ctx.write_u32(ctx.esp + 4u, ctx.ecx);
        ctx.write_u32(ctx.esp + 0xCu, 0u - stack_c);
        ctx.ecx = slot + cfg_.addend;
        ctx.ebp = ctx.ebp + 0xFFFFFFFAu + (cf ? 1u : 0u);
        ctx.eip = ctx.ecx;
        rec.raw_byte = raw;
        rec.opcode = raw;
        ++fetched_;
        return Status::Ok;
    }
    u32 raw_word = 0u, selector = 0u;
    const Status s = decode_selector(&raw_word, &selector);
    if (s != Status::Ok) return s;
    if (key_.valid) {
        ctx.ebx = evolve_key(key_.rolling_key, key_.ecx, key_.edx, key_.ebp,
                             key_.carry, key_.overflow);
        key_.rolling_key = ctx.ebx;
        key_.selector = key_.next_selector;
        window_[kCtxSlotSelector] = static_cast<u8>(key_.selector);
        window_[kCtxSlotNextSel] = static_cast<u8>(0u - key_.selector);
    }
    rec.raw_byte = static_cast<u8>(raw_word);
    rec.opcode = static_cast<u8>(raw_word & 0xFFu);
    rec.opcode_rva = selector_read_address(key_.table_base, selector);
    ++fetched_;
    return Status::Ok;
}
Status VmRuntime::choose_handler(u8 opcode, const VmContext& ctx,
                                 HandlerId* id, u32* rva) const noexcept {
    if (id == nullptr || rva == nullptr) return Status::BadArgument;
    if (cfg_.resolver != nullptr) {
        u32 resolved = 0u;
        if (!cfg_.resolver(opcode, ctx, &resolved, cfg_.resolver_user))
            return Status::UnknownOpcode;
        const HandlerEntry* e = handler_by_rva(resolved);
        if (e == nullptr) return Status::UnknownHandler;
        *id = e->id;
        *rva = resolved;
        return Status::Ok;
    }
    for (const auto& t : kKnownTransitions) {
        if (t.opcode != opcode) continue;
        bool seeded_observed = false;
        for (std::size_t i = 0u; i < t.count; ++i)
            if (t.rvas[i] == cfg_.entry_rva) seeded_observed = true;
        const u32 chosen = seeded_observed ? cfg_.entry_rva : t.rvas[0];
        const HandlerEntry* e = handler_by_rva(chosen);
        if (e == nullptr) return Status::UnknownHandler;
        *id = e->id;
        *rva = chosen;
        return Status::Ok;
    }
    return Status::UnknownOpcode;
}
Status VmRuntime::resolve_next_rva(const VmContext& ctx, u32* rva) const noexcept {
    if (rva == nullptr) return Status::BadArgument;
    if (cfg_.image_base == 0u) return Status::BadArgument;
    if (ctx.eip > cfg_.image_base && (ctx.eip - cfg_.image_base) < kImageSize) {
        *rva = ctx.eip - cfg_.image_base;
        return Status::Ok;
    }
    if (ctx.ebp > cfg_.image_base && (ctx.ebp - cfg_.image_base) < kImageSize) {
        *rva = ctx.ebp - cfg_.image_base;
        return Status::Ok;
    }
    *rva = 0u;
    return Status::BadArgument;
}
Status VmRuntime::step(VmContext& ctx, StepRecord* rec) noexcept {
    StepRecord local{};
    StepRecord& r = rec != nullptr ? *rec : local;
    r.step = step_index_++;
    const Status f = fetch_and_decode(ctx, r);
    if (f != Status::Ok) { r.status = f; return f; }
    HandlerId id = HandlerId::Count;
    u32 handler_rva = 0u;
    const Status c = choose_handler(r.opcode, ctx, &id, &handler_rva);
    if (c != Status::Ok) { r.status = c; return c; }
    const Status d = dispatch(id, ctx, &r);
    if (d != Status::Ok) { r.status = d; return d; }
    u32 next = 0u;
    const Status n = resolve_next_rva(ctx, &next);
    if (n != Status::Ok) { r.status = n; return n; }
    r.opcode_rva = handler_rva;
    r.next_rva = next;
    r.status = Status::Ok;
    return switch_context(ctx, next);
}
Status VmRuntime::run(VmContext& ctx, RunResult* result) noexcept {
    step_index_ = 0u;
    fetched_ = 0u;
    handlers_ = 0u;
    helpers_ = 0u;
    branches_ = 0u;
    RunResult local{};
    RunResult& out = result != nullptr ? *result : local;
    out.trace.clear();
    const Status gate = check_entry_gate(ctx);
    if (gate != Status::Ok) { out.status = gate; return gate; }
    for (u32 i = 0u; i < cfg_.max_steps; ++i) {
        StepRecord rec{};
        const Status s = step(ctx, &rec);
        out.trace.push_back(rec);
        if (s != Status::Ok) { out.status = s; break; }
        if (cfg_.exit_rva != 0u && rec.next_rva == cfg_.exit_rva) break;
        if (rec.next_rva == 0u) { out.status = Status::UnknownHandler; break; }
    }
    if (out.status == Status::Ok && out.trace.size() >= cfg_.max_steps)
        out.status = Status::BudgetExhausted;
    out.steps = static_cast<u32>(out.trace.size());
    out.fetch_count = fetched_;
    out.handler_count = handlers_;
    out.helper_count = helpers_;
    out.branch_count = branches_;
    out.final_key = ctx.ebx;
    out.final_rva = ctx.eip > cfg_.image_base ? ctx.eip - cfg_.image_base : 0u;
    return out.status;
}
}
}
