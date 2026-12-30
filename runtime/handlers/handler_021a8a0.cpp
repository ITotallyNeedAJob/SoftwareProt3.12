#include "handlers/handler_021a8a0.hpp"
#include <cstddef>
namespace w216_h21a8a0 {
DecodeTrace decode_kernel(std::uint32_t operand, std::uint32_t key,
                          std::uint32_t ctx_pointer) noexcept {
    constexpr std::uint32_t kMask = 0xFFFFFFFFu;
    DecodeTrace t{};
    t.operand  = operand;
    t.xor_key  = (operand ^ key) & kMask;
    t.negated  = (0u - t.xor_key) & kMask;
    t.add1     = (t.negated + kEaxAfterDec - kLeaSub1) & kMask;
    t.rol1     = ((t.add1 << 1) | (t.add1 >> 31)) & kMask;
    t.decoded  = (t.rol1 + kEaxAfterDec - kLeaSub2) & kMask;
    t.next_key  = (key ^ t.decoded) & kMask;
    t.ctx_after = (ctx_pointer + t.decoded) & kMask;
    return t;
}
namespace {
std::uint32_t flags_after_adc4(std::uint32_t value_before,
                               std::uint32_t old_flags) noexcept {
    constexpr std::uint32_t kCF = 1u << 0u;
    constexpr std::uint32_t kPF = 1u << 2u;
    constexpr std::uint32_t kAF = 1u << 4u;
    constexpr std::uint32_t kZF = 1u << 6u;
    constexpr std::uint32_t kSF = 1u << 7u;
    constexpr std::uint32_t kOF = 1u << 11u;
    constexpr std::uint32_t kIF = 1u << 9u;
    const std::uint32_t result = (value_before + 4u) & 0xFFFFFFFFu;
    std::uint32_t f = old_flags & kIF;
    f |= 0x2u;
    if (((value_before & 0xFu) + 4u) > 0xFu) f |= kAF;
    const std::uint8_t low = static_cast<std::uint8_t>(result);
    std::uint32_t bits = 0u;
    for (unsigned i = 0u; i < 8u; ++i) bits += ((low >> i) & 1u);
    if ((bits & 1u) == 0u) f |= kPF;
    if (result == 0u) f |= kZF;
    if ((result & 0x80000000u) != 0u) f |= kSF;
    f &= ~(kCF | kOF);
    return f;
}
}
HandlerEffects handler_impl(devirt::vmctx::FullVmContext& ctx) {
    using devirt::vmctx::FullVmContext;
    using devirt::vmctx::VmStatus;
    HandlerEffects fx{};
    ctx.clear_error();
    const std::uint32_t operand_address = (ctx.edi - 4u) & 0xFFFFFFFFu;
    std::uint32_t operand = 0u;
    if (!ctx.read_bytes(operand_address, &operand, sizeof(operand))) {
        fx.ok = false;
        return fx;
    }
    ctx.edi = operand_address;
    const DecodeTrace d = decode_kernel(operand, ctx.ebx, ctx.ebp);
    fx.operand  = d.operand;
    fx.decoded  = d.decoded;
    fx.next_key = d.next_key;
    ctx.ebx = d.next_key;
    ctx.ebp = d.ctx_after;
    fx.ebp_after = d.ctx_after;
    const std::uint32_t S = ctx.esp;
    fx.workspace[0] = kAxXorDi;
    fx.workspace[1] = 0x8Cu;
    fx.workspace[2] = kXAddFold;
    fx.workspace[3] = 0xC6u;
    ctx.write_u32((S - 8u) & 0xFFFFFFFFu, fx.workspace[0]);
    ctx.write_u8 ((S - 7u) & 0xFFFFFFFFu, static_cast<std::uint8_t>(fx.workspace[1]));
    ctx.write_u32((S - 4u) & 0xFFFFFFFFu, fx.workspace[2]);
    ctx.write_u8 ((S - 3u) & 0xFFFFFFFFu, static_cast<std::uint8_t>(fx.workspace[3]));
    const std::uint32_t xchg_addr = (S - 8u) & 0xFFFFFFFFu;
    const std::uint32_t ecx_at_xchg = ctx.read_u16((S - 5u) & 0xFFFFFFFFu);
    const std::uint32_t mem_before_xchg = ctx.read_u32(xchg_addr);
    ctx.clear_error();
    ctx.write_u32(xchg_addr, ecx_at_xchg);
    ctx.ecx = mem_before_xchg;
    const std::uint32_t new_edi = (ctx.esi + 4u) & 0xFFFFFFFFu;
    ctx.eflags = flags_after_adc4(ctx.esi, ctx.eflags);
    ctx.vm_eflags = ctx.eflags;
    ctx.edi = new_edi;
    fx.edi_after = new_edi;
    fx.eflags_after = ctx.eflags;
    fx.next_handler = ctx.ebp;
    ctx.vm_eip = ctx.ebp;
    fx.ok = (ctx.last_error == VmStatus::Ok);
    return fx;
}
}
