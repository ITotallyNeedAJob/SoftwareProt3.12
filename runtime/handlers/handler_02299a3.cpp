#include "handlers/handler_02299a3.hpp"
#include <cstddef>
namespace w205_h2299a3 {
std::uint32_t rol32(std::uint32_t v, unsigned n) noexcept {
    n &= 31u;
    if (n == 0u) return v;
    return (v << n) | (v >> (32u - n));
}
std::uint32_t ror32(std::uint32_t v, unsigned n) noexcept {
    n &= 31u;
    if (n == 0u) return v;
    return (v >> n) | (v << (32u - n));
}
std::uint32_t bswap32(std::uint32_t v) noexcept {
    return ((v & 0x000000FFu) << 24u) |
           ((v & 0x0000FF00u) <<  8u) |
           ((v & 0x00FF0000u) >>  8u) |
           ((v & 0xFF000000u) >> 24u);
}
std::uint32_t decode_operand(std::uint32_t raw, std::uint32_t key) noexcept {
    return rol32(raw ^ key, kRotate);
}
std::uint32_t tail_delta(std::uint32_t d) noexcept {
    return bswap32(static_cast<std::uint32_t>(0u - ror32(d - kSbbImmediate, kRotate)));
}
namespace {
bool even_parity(std::uint8_t b) noexcept {
    unsigned v = static_cast<unsigned>(b);
    v ^= v >> 4u;
    v ^= v >> 2u;
    v ^= v >> 1u;
    return (v & 1u) == 0u;
}
}
void handler_h2299a3(Context& ctx) {
    using devirt::vmctx::Flag;
    using devirt::vmctx::VmStatus;
    const std::uint32_t edi0 = ctx.edi;
    const std::uint32_t esi0 = ctx.esi;
    const std::uint32_t esp0 = ctx.esp;
    const std::uint32_t ebp0 = ctx.ebp;
    const std::uint32_t ebx0 = ctx.ebx;
    const std::uint32_t operand_addr = edi0 - 4u;
    const std::uint32_t raw = ctx.read_u32(operand_addr);
    if (ctx.last_error != VmStatus::Ok) return;
    const std::uint32_t next_pointer = ctx.read_u32(esi0);
    if (ctx.last_error != VmStatus::Ok) return;
    const std::uint32_t d = decode_operand(raw, ebx0);
    const std::uint32_t key_delta = tail_delta(d);
    const std::uint32_t new_key = ebx0 ^ key_delta;
    const std::uint32_t staged_addr = esp0 - 4u;
    ctx.write_u32(staged_addr, kStagedDword);
    if (ctx.last_error != VmStatus::Ok) return;
    const std::uint32_t next_handler_va = ebp0 + key_delta;
    const std::uint32_t new_edi = next_pointer;
    const std::uint32_t new_esi = esi0 + 4u;
    ctx.write_u32(staged_addr, next_handler_va);
    if (ctx.last_error != VmStatus::Ok) return;
    ctx.eax = kStagedDword;
    ctx.ebx = new_key;
    ctx.ecx = 0xFFFFFFFFu;
    ctx.edx = kStagedDword;
    ctx.esi = new_esi;
    ctx.edi = new_edi;
    ctx.ebp = next_handler_va;
    ctx.esp = esp0;
    ctx.eip = next_handler_va;
    ctx.set_flag(Flag::CF, false);
    ctx.set_flag(Flag::OF, false);
    ctx.set_flag(Flag::SF, (new_edi >> 31u) != 0u);
    ctx.set_flag(Flag::ZF, new_edi == 0u);
    ctx.set_flag(Flag::PF, even_parity(static_cast<std::uint8_t>(new_edi)));
}
}
