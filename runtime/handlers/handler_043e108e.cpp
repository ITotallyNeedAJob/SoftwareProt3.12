#include "handlers/handler_043e108e.hpp"
#include <cstddef>
namespace w209 {
namespace h3e108e {
namespace {
using devirt::vmctx::FullVmContext;
using devirt::vmctx::VmStatus;
constexpr std::uint32_t kCF = 1u << 0u;
constexpr std::uint32_t kPF = 1u << 2u;
constexpr std::uint32_t kAF = 1u << 4u;
constexpr std::uint32_t kZF = 1u << 6u;
constexpr std::uint32_t kSF = 1u << 7u;
constexpr std::uint32_t kOF = 1u << 11u;
void set_flag(std::uint32_t& flags, std::uint32_t mask, bool on) noexcept {
    if (on) flags |= mask;
    else    flags &= ~mask;
}
bool even_parity(std::uint8_t v) noexcept {
    unsigned bits = 0u;
    for (unsigned i = 0u; i < 8u; ++i) bits ^= (static_cast<unsigned>(v >> i) & 1u);
    return bits == 0u;
}
void sign_zero_parity(std::uint32_t& flags, std::uint32_t result) noexcept {
    set_flag(flags, kSF, (result >> 31u) != 0u);
    set_flag(flags, kZF, result == 0u);
    set_flag(flags, kPF, even_parity(static_cast<std::uint8_t>(result)));
}
void xor_flags(std::uint32_t& flags, std::uint32_t result) noexcept {
    set_flag(flags, kCF, false);
    set_flag(flags, kOF, false);
    set_flag(flags, kAF, false);
    sign_zero_parity(flags, result);
}
void add_flags(std::uint32_t& flags, std::uint32_t a, std::uint32_t b,
               std::uint32_t result) noexcept {
    set_flag(flags, kCF, (static_cast<std::uint64_t>(a) + b) > 0xFFFFFFFFull);
    set_flag(flags, kAF, ((a & 0xFu) + (b & 0xFu)) > 0xFu);
    set_flag(flags, kOF, (((a ^ result) & (b ^ result) & 0x80000000u) != 0u));
    sign_zero_parity(flags, result);
}
void rol1_flags(std::uint32_t& flags, std::uint32_t before,
                std::uint32_t after) noexcept {
    const bool carry = (before >> 31u) != 0u;
    set_flag(flags, kCF, carry);
    set_flag(flags, kOF, (((after >> 31u) & 1u) != 0u) != carry);
}
void shr_flags(std::uint32_t& flags, std::uint32_t before,
               std::uint32_t after, unsigned count) noexcept {
    if (count == 0u) return;
    set_flag(flags, kCF, ((before >> (count - 1u)) & 1u) != 0u);
    set_flag(flags, kOF, count == 1u ? ((before >> 31u) & 1u) != 0u : false);
    sign_zero_parity(flags, after);
}
void dec_flags(std::uint32_t& flags, std::uint32_t result) noexcept {
    set_flag(flags, kOF, result == 0x7FFFFFFFu);
    set_flag(flags, kAF, (result & 0xFu) == 0xFu);
    sign_zero_parity(flags, result);
}
std::uint32_t bswap32(std::uint32_t v) noexcept {
    return ((v & 0x000000FFu) << 24u) | ((v & 0x0000FF00u) << 8u) |
           ((v & 0x00FF0000u) >> 8u)  | ((v & 0xFF000000u) >> 24u);
}
}
bool execute(FullVmContext& ctx) {
    const std::uint32_t folded_edx = kFoldedEdx;
    if (ctx.edi < kFetchStep) {
        ctx.last_error = VmStatus::InvalidRead;
        return false;
    }
    const std::uint32_t operand_va = ctx.edi - kFetchStep;
    const std::uint32_t ecx_fetch = folded_edx & 0xFFu;
    const std::uint32_t return_va = ctx.ebp + kReturnOffset;
    std::uint32_t sp = ctx.esp - 4u;
    if (!ctx.write_u32(sp, return_va)) return false;
    sp -= 4u;
    if (!ctx.write_u32(sp, ecx_fetch)) return false;
    ctx.clear_error();
    const std::uint32_t raw = ctx.read_u32(operand_va);
    if (ctx.last_error != VmStatus::Ok) return false;
    std::uint32_t flags = ctx.eflags;
    std::uint32_t edx = raw ^ ctx.ebx;
    xor_flags(flags, edx);
    const std::uint32_t before_rol = edx;
    edx = (edx << 1u) | (edx >> 31u);
    rol1_flags(flags, before_rol, edx);
    const std::uint32_t doubled = ecx_fetch + ecx_fetch;
    add_flags(flags, ecx_fetch, ecx_fetch, doubled);
    unsigned ecx = doubled;
    const unsigned masked_count = ecx & 0x1Fu;
    if (masked_count != 0u) {
        const std::uint32_t before_shr = ecx;
        ecx = before_shr >> masked_count;
        shr_flags(flags, before_shr, ecx, masked_count);
    }
    std::uint32_t eax = ecx * 2u - kEaxLeaBias;
    edx -= 1u;
    dec_flags(flags, edx);
    edx = bswap32(edx);
    edx = ~edx;
    const std::uint32_t new_edi =
        static_cast<std::uint32_t>(static_cast<std::int16_t>(
            static_cast<std::uint16_t>(ecx)));
    const bool bit10 = ((eax >> 10u) & 1u) != 0u;
    set_flag(flags, kCF, bit10);
    eax &= ~0x400u;
    if (!ctx.write_u32(sp, new_edi)) return false;
    ctx.ebx ^= edx;
    xor_flags(flags, ctx.ebx);
    ctx.clear_error();
    const std::uint32_t stacked_ret = ctx.read_u32(sp + 4u);
    if (ctx.last_error != VmStatus::Ok) return false;
    ctx.ecx = stacked_ret;
    xor_flags(flags, ctx.ecx);
    ctx.ecx = ctx.ecx + kTailBias;
    add_flags(flags, stacked_ret, kTailBias, ctx.ecx);
    ctx.eax = eax;
    ctx.edx = edx;
    ctx.edi = new_edi;
    ctx.esp = sp;
    ctx.eflags = flags;
    ctx.eip = ctx.ecx;
    ctx.clear_error();
    return true;
}
}
}
