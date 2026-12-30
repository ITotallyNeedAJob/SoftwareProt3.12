#include "handlers/handler_0363b0f.hpp"
#include <cstddef>
namespace devirt {
namespace wave2 {
namespace w213 {
namespace {
using devirt::vmctx::Flag;
using devirt::vmctx::FullVmContext;
using devirt::vmctx::VmStatus;
std::uint32_t parity8(std::uint32_t v) noexcept {
    v &= 0xffu;
    std::uint32_t p = 0u;
    for (std::size_t i = 0u; i < 8u; ++i) p ^= (v >> i) & 1u;
    return p ^ 1u;
}
void set_szp(FullVmContext& ctx, std::uint32_t result) noexcept {
    ctx.set_flag(Flag::ZF, result == 0u);
    ctx.set_flag(Flag::SF, (result & 0x80000000u) != 0u);
    ctx.set_flag(Flag::PF, parity8(result) != 0u);
}
void flags_add(FullVmContext& ctx, std::uint32_t a, std::uint32_t b,
               std::uint32_t carry_in, std::uint32_t r) noexcept {
    const std::uint64_t wide = static_cast<std::uint64_t>(a) +
                               static_cast<std::uint64_t>(b) + carry_in;
    ctx.set_flag(Flag::CF, wide > 0xffffffffull);
    ctx.set_flag(Flag::OF, ((~(a ^ b) & (a ^ r)) & 0x80000000u) != 0u);
    ctx.set_flag(Flag::AF, ((a ^ b ^ r) & 0x10u) != 0u);
    set_szp(ctx, r);
}
void flags_sub(FullVmContext& ctx, std::uint32_t a, std::uint32_t b,
               std::uint32_t r) noexcept {
    ctx.set_flag(Flag::CF, a < b);
    ctx.set_flag(Flag::OF, ((a ^ b) & (a ^ r) & 0x80000000u) != 0u);
    ctx.set_flag(Flag::AF, ((a ^ b ^ r) & 0x10u) != 0u);
    set_szp(ctx, r);
}
void flags_logic(FullVmContext& ctx, std::uint32_t r) noexcept {
    ctx.set_flag(Flag::CF, false);
    ctx.set_flag(Flag::OF, false);
    ctx.set_flag(Flag::AF, false);
    set_szp(ctx, r);
}
void flags_shr16_const(FullVmContext& ctx) noexcept {
    constexpr std::uint32_t kDx  = 0x0000d734u;
    constexpr std::uint32_t kCnt = 0xe8u & 0x1fu;
    constexpr std::uint32_t kRes = kDx >> kCnt;
    constexpr std::uint32_t kCf  = (kDx >> (kCnt - 1u)) & 1u;
    ctx.set_flag(Flag::CF, kCf != 0u);
    ctx.set_flag(Flag::OF, (kDx & 0x8000u) != 0u);
    ctx.set_flag(Flag::ZF, kRes == 0u);
    ctx.set_flag(Flag::SF, false);
    ctx.set_flag(Flag::PF, parity8(kRes) != 0u);
}
}
AddEffects h363b0f_execute(FullVmContext& ctx) {
    AddEffects e;
    e.key_in     = ctx.ebx;
    e.esi_before = ctx.esi;
    e.edi_before = ctx.edi;
    ctx.clear_error();
    const std::uint32_t a = ctx.read_u32(e.esi_before);
    if (ctx.last_error != VmStatus::Ok) return e;
    const std::uint32_t b = ctx.read_u32(e.esi_before + 4u);
    if (ctx.last_error != VmStatus::Ok) return e;
    e.operand_a = a;
    e.operand_b = b;
    e.stack_slot_addr = e.esi_before + 4u;
    flags_shr16_const(ctx);
    e.carry_in = ctx.flag(Flag::CF) ? 1u : 0u;
    const std::uint32_t sum = a + b + e.carry_in;
    flags_add(ctx, a, b + e.carry_in, e.carry_in, sum);
    ctx.eax = sum;
    e.result = sum;
    e.adc_cf = ctx.flag(Flag::CF) ? 1u : 0u;
    e.adc_zf = ctx.flag(Flag::ZF) ? 1u : 0u;
    e.adc_sf = ctx.flag(Flag::SF) ? 1u : 0u;
    e.adc_of = ctx.flag(Flag::OF) ? 1u : 0u;
    e.adc_af = ctx.flag(Flag::AF) ? 1u : 0u;
    if (!ctx.write_u32(e.stack_slot_addr, sum)) return e;
    e.bytecode_addr = e.edi_before - 4u;
    const std::uint32_t raw = ctx.read_u32(e.bytecode_addr);
    if (ctx.last_error != VmStatus::Ok) return e;
    e.raw_operand = raw;
    const std::uint32_t new_edi = e.edi_before - 4u;
    flags_sub(ctx, e.edi_before, 4u, new_edi);
    ctx.edi = new_edi;
    e.edi_after = new_edi;
    e.sub_cf = ctx.flag(Flag::CF) ? 1u : 0u;
    e.sub_zf = ctx.flag(Flag::ZF) ? 1u : 0u;
    e.sub_sf = ctx.flag(Flag::SF) ? 1u : 0u;
    e.sub_of = ctx.flag(Flag::OF) ? 1u : 0u;
    e.sub_af = ctx.flag(Flag::AF) ? 1u : 0u;
    const std::uint32_t dec = raw ^ e.key_in;
    flags_logic(ctx, dec);
    ctx.edx = dec;
    e.decrypted = dec;
    e.xor_zf = ctx.flag(Flag::ZF) ? 1u : 0u;
    e.xor_sf = ctx.flag(Flag::SF) ? 1u : 0u;
    e.xor_pf = ctx.flag(Flag::PF) ? 1u : 0u;
    e.esi_after = e.esi_before + 4u;
    ctx.esi = e.esi_after;
    ctx.clear_error();
    return e;
}
ShiftEffects h363b14_shift(FullVmContext& ctx) {
    ShiftEffects e;
    e.esi_before = ctx.esi;
    ctx.clear_error();
    const std::uint32_t a = ctx.read_u32(e.esi_before);
    if (ctx.last_error != VmStatus::Ok) return e;
    e.operand = a;
    const std::uint32_t count = ctx.read_u8(e.esi_before + 4u);
    if (ctx.last_error != VmStatus::Ok) return e;
    e.raw_count = count;
    const std::uint32_t n = count & 0x1fu;
    const std::uint32_t r = (n == 0u) ? a : (a >> n);
    e.result = r;
    if (n != 0u) {
        ctx.set_flag(Flag::CF, ((a >> (n - 1u)) & 1u) != 0u);
        ctx.set_flag(Flag::OF, (a & 0x80000000u) != 0u);
    }
    set_szp(ctx, r);
    e.dest_addr = e.esi_before + 2u;
    if (!ctx.write_u32(e.dest_addr, r)) return e;
    ctx.clear_error();
    return e;
}
}
}
}
