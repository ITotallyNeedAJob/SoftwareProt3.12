#include "tails/tail_042928e2.hpp"
#include <cstdint>
namespace devirt {
namespace g212 {
namespace {
using vmctx::FullVmContext;
using vmctx::VmStatus;
StepHook g_hook = nullptr;
void* g_hookUser = nullptr;
void maybe_hook(unsigned step, FullVmContext& c) {
    if (g_hook) g_hook(step, c, g_hookUser);
}
enum class R : unsigned {
    EAX, ECX, EDX, EBX, ESP, EBP, ESI, EDI,
    AX, CX, DX, BX,
    AL, CL, DL, BL
};
u32 getr(const FullVmContext& c, R r) {
    switch (r) {
        case R::EAX: return c.eax;
        case R::ECX: return c.ecx;
        case R::EDX: return c.edx;
        case R::EBX: return c.ebx;
        case R::ESP: return c.esp;
        case R::EBP: return c.ebp;
        case R::ESI: return c.esi;
        case R::EDI: return c.edi;
        case R::AX:  return c.eax & 0xffffu;
        case R::CX:  return c.ecx & 0xffffu;
        case R::DX:  return c.edx & 0xffffu;
        case R::BX:  return c.ebx & 0xffffu;
        case R::AL:  return c.eax & 0xffu;
        case R::CL:  return c.ecx & 0xffu;
        case R::DL:  return c.edx & 0xffu;
        case R::BL:  return c.ebx & 0xffu;
    }
    return 0u;
}
void setr(FullVmContext& c, R r, u32 v) {
    switch (r) {
        case R::EAX: c.eax = v; break;
        case R::ECX: c.ecx = v; break;
        case R::EDX: c.edx = v; break;
        case R::EBX: c.ebx = v; break;
        case R::ESP: c.esp = v; break;
        case R::EBP: c.ebp = v; break;
        case R::ESI: c.esi = v; break;
        case R::EDI: c.edi = v; break;
        case R::AX:  c.eax = (c.eax & 0xffff0000u) | (v & 0xffffu); break;
        case R::CX:  c.ecx = (c.ecx & 0xffff0000u) | (v & 0xffffu); break;
        case R::DX:  c.edx = (c.edx & 0xffff0000u) | (v & 0xffffu); break;
        case R::BX:  c.ebx = (c.ebx & 0xffff0000u) | (v & 0xffffu); break;
        case R::AL:  c.eax = (c.eax & 0xffffff00u) | (v & 0xffu); break;
        case R::CL:  c.ecx = (c.ecx & 0xffffff00u) | (v & 0xffu); break;
        case R::DL:  c.edx = (c.edx & 0xffffff00u) | (v & 0xffu); break;
        case R::BL:  c.ebx = (c.ebx & 0xffffff00u) | (v & 0xffu); break;
    }
}
bool g_faulted = false;
u32 addr32(u32 a) noexcept { return a; }
u32 mask(u32 v, unsigned bw) noexcept {
    return bw == 1u ? (v & 0xffu) : (bw == 2u ? (v & 0xffffu) : v);
}
u32 sx1(u32 v) noexcept { return static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int8_t>(v))); }
u32 sx2(u32 v) noexcept { return static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int16_t>(v))); }
u32 bswap32(u32 v) noexcept {
    return ((v & 0xffu) << 24) | ((v & 0xff00u) << 8) |
           ((v >> 8) & 0xff00u) | ((v >> 24) & 0xffu);
}
u8 rd1(FullVmContext& c, u32 a) {
    u8 v = 0;
    if (!c.memory.read(a, &v, 1)) { c.last_error = VmStatus::UnmappedRead; g_faulted = true; }
    return v;
}
u16 rd2(FullVmContext& c, u32 a) {
    u16 v = 0;
    if (!c.memory.read(a, &v, 2)) { c.last_error = VmStatus::UnmappedRead; g_faulted = true; }
    return v;
}
u32 rd4(FullVmContext& c, u32 a) {
    u32 v = 0;
    if (!c.memory.read(a, &v, 4)) { c.last_error = VmStatus::UnmappedRead; g_faulted = true; }
    return v;
}
void wr1(FullVmContext& c, u32 a, u32 v) {
    u8 b = static_cast<u8>(v);
    if (!c.memory.write(a, &b, 1)) { c.last_error = VmStatus::InvalidWrite; g_faulted = true; }
}
void wr2(FullVmContext& c, u32 a, u32 v) {
    u16 w = static_cast<u16>(v);
    if (!c.memory.write(a, &w, 2)) { c.last_error = VmStatus::InvalidWrite; g_faulted = true; }
}
void wr4(FullVmContext& c, u32 a, u32 v) {
    if (!c.memory.write(a, &v, 4)) { c.last_error = VmStatus::InvalidWrite; g_faulted = true; }
}
constexpr u32 F_CF = 0x001u;
constexpr u32 F_PF = 0x004u;
constexpr u32 F_AF = 0x010u;
constexpr u32 F_ZF = 0x040u;
constexpr u32 F_SF = 0x080u;
constexpr u32 F_OF = 0x800u;
constexpr u32 F_ARITH = F_CF | F_PF | F_AF | F_ZF | F_SF | F_OF;
u32 bit_mask(unsigned bits) noexcept {
    return bits == 32u ? 0xffffffffu : ((1u << bits) - 1u);
}
u32 sign_bit(unsigned bits) noexcept { return 1u << (bits - 1u); }
u32 parity8(u8 v) noexcept {
    unsigned n = 0;
    for (unsigned i = 0; i < 8; ++i) n += (v >> i) & 1u;
    return (n & 1u) ? 0u : F_PF;
}
u32 pack_flags(u32 old, u32 r, unsigned bits, u32 cf, u32 af, u32 of) noexcept {
    const u32 m = bit_mask(bits);
    u32 f = 0u;
    if (cf) f |= F_CF;
    f |= parity8(static_cast<u8>(r));
    if (af) f |= F_AF;
    if ((r & m) == 0u) f |= F_ZF;
    if (r & sign_bit(bits)) f |= F_SF;
    if (of) f |= F_OF;
    return (old & ~F_ARITH) | f;
}
u32 add_op(FullVmContext& c, u32 a, u32 b, u32 cin, unsigned bits) noexcept {
    const u32 m = bit_mask(bits);
    const u64 full = static_cast<u64>(a) + static_cast<u64>(b) + static_cast<u64>(cin & 1u);
    const u32 r = static_cast<u32>(full) & m;
    const u32 cf = static_cast<u32>(full > m) ? F_CF : 0u;
    const u32 af = ((a ^ b ^ r) & 0x10u) ? F_AF : 0u;
    const u32 of = ((~(a ^ b) & (a ^ r) & sign_bit(bits)) != 0u) ? F_OF : 0u;
    c.eflags = pack_flags(c.eflags, r, bits, cf, af, of);
    return r;
}
u32 sub_op(FullVmContext& c, u32 a, u32 b, u32 cin, unsigned bits) noexcept {
    const u32 m = bit_mask(bits);
    const u64 borrow = static_cast<u64>(b) + static_cast<u64>(cin & 1u);
    const u32 r = static_cast<u32>(static_cast<u64>(a) - borrow) & m;
    const u32 cf = (static_cast<u64>(a) < borrow) ? F_CF : 0u;
    const u32 af = ((a ^ b ^ r) & 0x10u) ? F_AF : 0u;
    const u32 of = (((a ^ b) & (a ^ r) & sign_bit(bits)) != 0u) ? F_OF : 0u;
    c.eflags = pack_flags(c.eflags, r, bits, cf, af, of);
    return r;
}
u32 logic_op(FullVmContext& c, u32 a, u32 b, unsigned bits, unsigned kind) noexcept {
    const u32 r = (kind == 0u) ? (a ^ b) : (kind == 1u ? (a | b) : (a & b));
    c.eflags = pack_flags(c.eflags, r, bits, 0u, 0u, 0u);
    return r & bit_mask(bits);
}
u32 xor_op(FullVmContext& c, u32 a, u32 b, unsigned bits) noexcept { return logic_op(c, a, b, bits, 0u); }
u32 or_op(FullVmContext& c, u32 a, u32 b, unsigned bits) noexcept  { return logic_op(c, a, b, bits, 1u); }
u32 and_op(FullVmContext& c, u32 a, u32 b, unsigned bits) noexcept { return logic_op(c, a, b, bits, 2u); }
enum ShiftKind { SK_ROL, SK_ROR, SK_SHL, SK_SAL, SK_SHR };
u32 shift_op(FullVmContext& c, ShiftKind kind, u32 old, u32 n, unsigned bits) noexcept {
    const u32 m = bit_mask(bits);
    const u32 s = sign_bit(bits);
    old &= m;
    u32 cnt = n & 0x1fu;
    if (bits < 32u) cnt %= bits;
    if (cnt == 0u) return old;
    const u32 old_of = c.eflags & F_OF;
    u32 cfbit = 0u, ofbit = 0u;
    u32 r = old;
    switch (kind) {
        case SK_ROL:
            r = ((old << cnt) | (old >> (bits - cnt))) & m;
            cfbit = r & 1u;
            ofbit = ((r & s) != 0u) ? (cfbit ^ 1u) : cfbit;
            c.eflags = (c.eflags & ~(F_CF | F_OF)) |
                       (cfbit ? F_CF : 0u) |
                       (cnt == 1u ? (ofbit ? F_OF : 0u) : old_of);
            return r;
        case SK_ROR:
            r = ((old >> cnt) | (old << (bits - cnt))) & m;
            cfbit = (r & s) ? 1u : 0u;
            ofbit = cfbit ^ ((r >> (bits - 2u)) & 1u);
            c.eflags = (c.eflags & ~(F_CF | F_OF)) |
                       (cfbit ? F_CF : 0u) |
                       (cnt == 1u ? (ofbit ? F_OF : 0u) : old_of);
            return r;
        case SK_SHL:
        case SK_SAL:
            r = (old << cnt) & m;
            cfbit = (old >> (bits - cnt)) & 1u;
            ofbit = (((r & s) != 0u) ? 1u : 0u) ^ cfbit;
            {
                u32 of_new = (ofbit ? F_OF : 0u);
                if (cnt != 1u && (old & s) && cfbit == 0u) of_new = old_of ^ F_OF;
                else if (cnt != 1u) of_new = old_of;
                c.eflags = pack_flags(c.eflags, r, bits, cfbit, 0u, of_new);
            }
            return r;
        case SK_SHR:
            r = old >> cnt;
            cfbit = (old >> (cnt - 1u)) & 1u;
            ofbit = (old & s) ? 1u : 0u;
            c.eflags = pack_flags(c.eflags, r, bits, cfbit, 0u,
                                  cnt == 1u ? (ofbit ? F_OF : 0u)
                                            : ((old & s) ? F_OF : 0u));
            return r;
    }
    return old;
}
enum BitKind { BK_BT, BK_BTS, BK_BTR };
u32 bit_op(FullVmContext& c, u32 base, u32 idx, unsigned bits, BitKind kind) noexcept {
    const u32 b = idx & (bits - 1u);
    const u32 cfbit = (base >> b) & 1u;
    u32 r = base & bit_mask(bits);
    if (kind == BK_BTS) r |= 1u << b;
    else if (kind == BK_BTR) r &= ~(1u << b);
    c.eflags = (c.eflags & ~F_CF) | (cfbit ? F_CF : 0u);
    return r;
}
}
void set_step_hook(StepHook hook, void* user) noexcept {
    g_hook = hook;
    g_hookUser = user;
}
bool execute_tail_042928E2(FullVmContext& c) {
    g_faulted = false;
    c.last_error = VmStatus::Ok;
#include "tails/tail_042928e2_body.inc"
    if (g_faulted) {
        if (c.last_error == VmStatus::Ok) c.last_error = VmStatus::UnmappedRead;
        return false;
    }
    return true;
}
}
}
