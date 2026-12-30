#include "handlers/handler_031312c.hpp"
#include <cstddef>
namespace vmprotect {
namespace w217 {
namespace {
using devirt::vmctx::FullVmContext;
using std::uint16_t;
using std::uint32_t;
using std::uint8_t;
using std::uint64_t;
constexpr uint32_t kCf = 1u << 0u;
constexpr uint32_t kPf = 1u << 2u;
constexpr uint32_t kAf = 1u << 4u;
constexpr uint32_t kZf = 1u << 6u;
constexpr uint32_t kSf = 1u << 7u;
constexpr uint32_t kOf = 1u << 11u;
uint32_t low_mask(unsigned bits) {
    return bits >= 32u ? 0xffffffffu : ((uint32_t{1u} << bits) - 1u);
}
void write_flag(uint32_t& f, uint32_t mask, bool on) {
    if (on) f |= mask;
    else f &= ~mask;
}
void set_szp(uint32_t& f, uint32_t value, unsigned bits) {
    const uint32_t mask = low_mask(bits);
    const uint32_t r = value & mask;
    write_flag(f, kSf, (r & (uint32_t{1u} << (bits - 1u))) != 0u);
    write_flag(f, kZf, r == 0u);
    unsigned parity = 0u;
    for (unsigned i = 0u; i < 8u; ++i) {
        parity ^= (r >> i) & 1u;
    }
    write_flag(f, kPf, parity == 0u);
}
uint32_t add_generic(uint32_t a, uint32_t b, uint32_t& f, uint32_t cin,
                     unsigned bits) {
    const uint32_t mask = low_mask(bits);
    const uint64_t wide = static_cast<uint64_t>(a & mask) +
                          static_cast<uint64_t>(b & mask) + cin;
    const uint32_t r = static_cast<uint32_t>(wide) & mask;
    write_flag(f, kCf, (wide >> bits) != 0u);
    write_flag(f, kAf, ((a ^ b ^ r) & 0x10u) != 0u);
    const uint32_t sign = uint32_t{1u} << (bits - 1u);
    write_flag(f, kOf, ((a ^ r) & (b ^ r) & sign) != 0u);
    set_szp(f, r, bits);
    return (a & ~mask) | r;
}
uint32_t sub_generic(uint32_t a, uint32_t b, uint32_t& f, uint32_t cin,
                     unsigned bits) {
    const uint32_t mask = low_mask(bits);
    const uint64_t rhs = static_cast<uint64_t>(b & mask) + cin;
    const uint64_t lhs = a & mask;
    const uint32_t r = static_cast<uint32_t>(lhs - rhs) & mask;
    write_flag(f, kCf, lhs < rhs);
    write_flag(f, kAf, ((a ^ b ^ r) & 0x10u) != 0u);
    const uint32_t sign = uint32_t{1u} << (bits - 1u);
    write_flag(f, kOf, ((a ^ b) & (a ^ r) & sign) != 0u);
    set_szp(f, r, bits);
    return (a & ~mask) | r;
}
uint32_t shr32(uint32_t v, uint32_t& f, unsigned count) {
    count &= 31u;
    if (count == 0u) return v;
    const uint32_t r = v >> count;
    write_flag(f, kCf, ((v >> (count - 1u)) & 1u) != 0u);
    write_flag(f, kOf, count == 1u ? ((v >> 31u) & 1u) != 0u : false);
    write_flag(f, kAf, false);
    set_szp(f, r, 32u);
    return r;
}
uint32_t sar16(uint32_t v, uint32_t& f, unsigned count) {
    count &= 31u;
    if (count == 0u) return v;
    const uint16_t a = static_cast<uint16_t>(v);
    const uint16_t shift = static_cast<uint16_t>(count & 15u);
    const uint16_t r = static_cast<uint16_t>(static_cast<int16_t>(a) >> shift);
    write_flag(f, kCf, ((static_cast<uint32_t>(a) >> (count - 1u)) & 1u) != 0u);
    write_flag(f, kOf, false);
    set_szp(f, r, 16u);
    return (v & 0xffff0000u) | r;
}
uint32_t sar_low8(uint32_t v, uint32_t& f, unsigned count) {
    count &= 31u;
    if (count == 0u) return v;
    const uint8_t a = static_cast<uint8_t>(v);
    const uint8_t r = static_cast<uint8_t>(static_cast<int8_t>(a) >> (count & 7u));
    write_flag(f, kCf, ((static_cast<uint32_t>(a) >> (count - 1u)) & 1u) != 0u);
    write_flag(f, kOf, false);
    set_szp(f, r, 8u);
    return (v & 0xffffff00u) | r;
}
uint32_t rol(uint32_t v, uint32_t& f, unsigned count, unsigned bits) {
    count &= (bits - 1u);
    if (count == 0u) return v;
    const uint32_t mask = low_mask(bits);
    const uint32_t r = ((v << count) | (v >> (bits - count))) & mask;
    write_flag(f, kCf, ((v >> (bits - count)) & 1u) != 0u);
    if (count == 1u) {
        write_flag(f, kOf, ((r >> (bits - 1u)) & 1u) ^ ((f & kCf) != 0u));
    }
    return (v & ~mask) | r;
}
uint32_t ror(uint32_t v, uint32_t& f, unsigned count, unsigned bits) {
    count &= (bits - 1u);
    if (count == 0u) return v;
    const uint32_t mask = low_mask(bits);
    const uint32_t r = ((v >> count) | (v << (bits - count))) & mask;
    write_flag(f, kCf, ((v >> (count - 1u)) & 1u) != 0u);
    if (count == 1u) {
        const bool msb = ((r >> (bits - 1u)) & 1u) != 0u;
        const bool next = ((r >> (bits - 2u)) & 1u) != 0u;
        write_flag(f, kOf, msb != next);
    }
    return (v & ~mask) | r;
}
bool bit_test(uint32_t v, uint32_t index, unsigned bits) {
    return ((v >> (index & (bits - 1u))) & 1u) != 0u;
}
uint32_t btc32(uint32_t v, uint32_t index, uint32_t& f) {
    const uint32_t b = 1u << (index & 31u);
    write_flag(f, kCf, (v & b) != 0u);
    return v ^ b;
}
uint32_t btr32(uint32_t v, uint32_t index, uint32_t& f) {
    const uint32_t b = 1u << (index & 31u);
    write_flag(f, kCf, (v & b) != 0u);
    return v & ~b;
}
uint32_t bswap32(uint32_t v) {
    return ((v & 0x000000ffu) << 24u) | ((v & 0x0000ff00u) << 8u) |
           ((v & 0x00ff0000u) >> 8u) | ((v & 0xff000000u) >> 24u);
}
uint32_t xor_logic(uint32_t a, uint32_t b, uint32_t& f) {
    const uint32_t r = a ^ b;
    write_flag(f, kCf, false);
    write_flag(f, kOf, false);
    write_flag(f, kAf, false);
    set_szp(f, r, 32u);
    return r;
}
uint32_t or_logic(uint32_t a, uint32_t b, uint32_t& f) {
    const uint32_t r = a | b;
    write_flag(f, kCf, false);
    write_flag(f, kOf, false);
    write_flag(f, kAf, false);
    set_szp(f, r, 32u);
    return r;
}
void native_push(FullVmContext& ctx, uint32_t value) {
    ctx.esp -= 4u;
    ctx.vm_esp = ctx.esp;
    ctx.stack.push(value);
    ctx.write_u32(ctx.esp, value);
}
}
void h31312c(FullVmContext& ctx) {
    const uint32_t esi0 = ctx.esi;
    const uint32_t edi0 = ctx.edi;
    const uint32_t esp0 = ctx.esp;
    ctx.clear_error();
    const uint32_t o = ctx.read_u32(esi0);
    const uint8_t shift = ctx.read_u8(esi0 + 4u);
    const uint32_t o2 = ctx.read_u32(esi0 + 6u);
    const uint32_t v = ctx.read_u32(edi0 - 4u);
    if (ctx.last_error != devirt::vmctx::VmStatus::Ok) return;
    uint32_t f = ctx.eflags;
    uint32_t eax = 0xf214c73cu;
    eax = sar16(eax, f, 11u);
    eax = add_generic(eax, (eax >> 8u) & 0xffu, f, 0u, 8u);
    const uint32_t d0 = shr32(o, f, shift);
    ctx.write_u32(esi0 + 2u, d0);
    const uint32_t pushed = eax;
    ctx.stack.set_base(esp0);
    native_push(ctx, pushed);
    const uint32_t d1 = add_generic(d0, o2, f, 0u, 32u);
    ctx.write_u32(esi0 + 6u, d1);
    const uint32_t sx = static_cast<uint32_t>(static_cast<int32_t>(
        static_cast<int16_t>(static_cast<uint16_t>(eax))));
    uint32_t edx = ctx.read_u32(ctx.esp);
    if (ctx.last_error != devirt::vmctx::VmStatus::Ok) return;
    edx = ror(edx, f, 6u, 8u);
    edx = btc32(edx, 13u, f);
    const bool cf_btc = (f & kCf) != 0u;
    ctx.esi = sub_generic(esi0, 0xfffffff9u, f, cf_btc ? 1u : 0u, 32u);
    const uint32_t wa = ctx.esp + 1u;
    const uint16_t w1 = static_cast<uint16_t>(ctx.read_u16(wa));
    const uint16_t w1r = static_cast<uint16_t>(ror(w1, f, 6u, 16u));
    ctx.write_u16(wa, w1r);
    uint32_t ecx = v;
    ctx.edi = sub_generic(edi0, 3u, f, (f & kCf) != 0u ? 1u : 0u, 32u);
    uint32_t eax2 = static_cast<uint32_t>(static_cast<int32_t>(
        static_cast<int8_t>(static_cast<uint8_t>(sx))));
    edx = xor_logic(edx, 0x7bbd8c3fu, f);
    const uint16_t w0 = static_cast<uint16_t>(ctx.read_u16(ctx.esp));
    const uint16_t w0r = static_cast<uint16_t>(rol(w0, f, 1u, 16u));
    ctx.write_u16(ctx.esp, w0r);
    ecx = xor_logic(ecx, ctx.ebx, f);
    if (ctx.last_error != devirt::vmctx::VmStatus::Ok) return;
    edx = (eax2 & 0x80000000u) ? 0xffffffffu : 0u;
    native_push(ctx, eax2);
    ecx = bswap32(ecx);
    ecx = add_generic(ecx, edx, f, 0u, 32u);
    const uint32_t sa = ctx.esp + 4u;
    uint32_t scratch = ctx.read_u32(sa);
    scratch = rol(scratch, f, 0xaau, 32u);
    ctx.write_u32(sa, scratch);
    edx = sar_low8(edx, f, 0x22u);
    ecx = sub_generic(0u, ecx, f, 0u, 32u);
    ecx = xor_logic(ecx, edx, f);
    const bool cf_bt = bit_test(eax2 & 0xffffu, eax2 & 0xffffu, 16u);
    write_flag(f, kCf, cf_bt);
    ecx = sub_generic(ecx, 0xde846502u, f, cf_bt ? 1u : 0u, 32u);
    eax2 = or_logic(eax2, edx, f);
    ecx = rol(ecx, f, 3u, 32u);
    scratch = ctx.read_u32(sa);
    scratch = sub_generic(0u, scratch, f, 0u, 32u);
    ctx.write_u32(sa, scratch);
    eax2 = btr32(eax2, edx, f);
    ctx.ebx = xor_logic(ctx.ebx, ecx, f);
    edx = xor_logic(edx, 0xd63a84a8u, f);
    ctx.ebp = add_generic(ctx.ebp, ecx, f, (f & kCf) != 0u ? 1u : 0u, 32u);
    ecx = static_cast<uint32_t>(static_cast<int32_t>(
        static_cast<int16_t>(static_cast<uint16_t>(eax2))));
    edx = xor_logic(edx, edx, f);
    native_push(ctx, ecx);
    const uint32_t store_addr = ctx.esp + eax2 - 0x7fffffffu;
    ctx.write_u32(store_addr, ctx.ebp);
    if (ctx.last_error != devirt::vmctx::VmStatus::Ok) return;
    const uint32_t next_handler = ctx.read_u32(ctx.esp);
    if (ctx.last_error != devirt::vmctx::VmStatus::Ok) return;
    for (unsigned i = 0u; i < 3u; ++i) {
        uint32_t discard = 0u;
        ctx.stack.pop(discard);
    }
    ctx.esp = esp0;
    ctx.vm_esp = esp0;
    ctx.eip = next_handler;
    ctx.vm_eip = next_handler;
    ctx.eax = eax2;
    ctx.ecx = ecx;
    ctx.edx = edx;
    ctx.eflags = f;
    ctx.vm_eflags = f;
}
}
}
