#include "helpers/vm_runtime/f08_helper.hpp"
#include <cstddef>
#include <cstdint>
namespace devirt::native {
namespace {
using devirt::vmctx::Flag;
using devirt::vmctx::VmStatus;
using std::uint32_t;
using std::uint8_t;
constexpr uint32_t kEntry            = 0x053B9B57u;
constexpr uint32_t kJmpTail          = 0x055BBA82u;
constexpr uint32_t kTailCallRet      = 0x055BBA87u;
constexpr uint32_t kTailSubEsi       = 0x05559244u;
constexpr uint32_t kJleSite          = 0x0555924Eu;
constexpr uint32_t kJleFallthrough   = 0x05559254u;
constexpr uint32_t kPushSite         = 0x0558215Bu;
constexpr uint32_t kJneSite          = 0x05582167u;
constexpr uint32_t kHandlerLoopback  = 0x044A05DAu;
constexpr uint32_t kHandlerCallRet   = 0x044A05F7u;
constexpr uint32_t kExitSite         = 0x0558216Du;
constexpr uint32_t kTerminal         = 0x0544958Au;
constexpr uint32_t kStackWriteImm    = 0xB9A521ACu;
constexpr uint32_t kHandlerEaxImm    = 0x138DC39Bu;
constexpr uint32_t kExitEdxImm       = 0x8E22F83Cu;
constexpr std::size_t kMaxCycles     = 65536u;
inline bool even_parity8(uint8_t v) noexcept {
    v ^= static_cast<uint8_t>(v >> 4u);
    v ^= static_cast<uint8_t>(v >> 2u);
    v ^= static_cast<uint8_t>(v >> 1u);
    return (v & 1u) == 0u;
}
inline void set_dec8_flags(X86Context& ctx, uint8_t before, uint8_t after) noexcept {
    ctx.set_flag(Flag::OF, before == 0x80u);
    ctx.set_flag(Flag::SF, (after & 0x80u) != 0u);
    ctx.set_flag(Flag::ZF, after == 0u);
    ctx.set_flag(Flag::AF, (before & 0x0Fu) == 0u);
    ctx.set_flag(Flag::PF, even_parity8(after));
}
inline void set_sub32_flags(X86Context& ctx, uint32_t old, uint32_t sub,
                            uint32_t result) noexcept {
    ctx.set_flag(Flag::CF, old < sub);
    ctx.set_flag(Flag::OF, ((old ^ sub) & (old ^ result) & 0x80000000u) != 0u);
    ctx.set_flag(Flag::SF, (result & 0x80000000u) != 0u);
    ctx.set_flag(Flag::ZF, result == 0u);
    ctx.set_flag(Flag::AF, ((old ^ sub ^ result) & 0x10u) != 0u);
    ctx.set_flag(Flag::PF, even_parity8(static_cast<uint8_t>(result)));
}
inline uint32_t bswap32(uint32_t v) noexcept {
    return ((v & 0x000000FFu) << 24u) | ((v & 0x0000FF00u) << 8u) |
           ((v & 0x00FF0000u) >> 8u)  | ((v & 0xFF000000u) >> 24u);
}
inline uint32_t cwde16(uint32_t v) noexcept {
    return static_cast<uint32_t>(
        static_cast<int32_t>(static_cast<int16_t>(v & 0xFFFFu)));
}
inline uint32_t rol1(uint32_t v) noexcept {
    return (v << 1u) | (v >> 31u);
}
inline bool native_call_push(X86Context& ctx, uint32_t ret) {
    const uint32_t sp = ctx.esp - 4u;
    if (!ctx.write_u32(sp, ret)) return false;
    ctx.esp = sp;
    return true;
}
inline bool entry_block(X86Context& ctx) {
    ctx.eip = kEntry;
    ctx.eax = 0u - ctx.eax;
    if (!ctx.write_u32(ctx.esp, kStackWriteImm)) return false;
    ctx.ebx ^= ctx.eax;
    ctx.eip = kJmpTail;
    return true;
}
}
void vm_f08_helper(X86Context& ctx) {
    ctx.clear_error();
    if (!entry_block(ctx)) return;
    for (std::size_t cycle = 0u; cycle < kMaxCycles; ++cycle) {
        ctx.eip = kJmpTail;
        if (!native_call_push(ctx, kTailCallRet)) return;
        ctx.eip = kTailSubEsi;
        ctx.esi = ctx.esi - 4u;
        const uint32_t dec_addr = ctx.esp + 6u;
        const uint8_t before = ctx.read_u8(dec_addr);
        if (ctx.last_error != VmStatus::Ok) return;
        const uint8_t after = static_cast<uint8_t>(before - 1u);
        if (!ctx.write_u8(dec_addr, after)) return;
        set_dec8_flags(ctx, before, after);
        ctx.eip = kJleSite;
        const bool zf = ctx.flag(Flag::ZF);
        const bool sf = ctx.flag(Flag::SF);
        const bool of = ctx.flag(Flag::OF);
        if (!(zf || (sf != of))) {
            ctx.eip = kJleFallthrough;
            return;
        }
        ctx.eip = kPushSite;
        if (!ctx.write_u32(ctx.esi, ctx.eax)) return;
        const uint32_t old_ecx = ctx.ecx;
        ctx.ecx = old_ecx - 1u;
        set_sub32_flags(ctx, old_ecx, 1u, ctx.ecx);
        ctx.esp = ctx.esp + 8u;
        ctx.eip = kJneSite;
        if (ctx.ecx != 0u) {
            ctx.eip = kHandlerLoopback;
            ctx.eax = cwde16(kHandlerEaxImm);
            ctx.ebp = ctx.ebp - 4u;
            const uint32_t operand = ctx.read_u32(ctx.ebp);
            if (ctx.last_error != VmStatus::Ok) return;
            ctx.eax = bswap32(operand ^ ctx.ebx);
            ctx.eax = ~ctx.eax;
            ctx.eax = rol1(ctx.eax);
            if (!native_call_push(ctx, kHandlerCallRet)) return;
            if (!entry_block(ctx)) return;
            continue;
        }
        ctx.eip = kExitSite;
        ctx.edx = kExitEdxImm;
        ctx.eip = kTerminal;
        return;
    }
    ctx.last_error = VmStatus::StackOverflow;
    ctx.eip = kJleFallthrough;
}
}
