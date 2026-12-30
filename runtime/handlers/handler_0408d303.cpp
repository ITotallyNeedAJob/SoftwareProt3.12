#include "handlers/handler_0408d303.hpp"
#include <cstdint>
inline unsigned vmp_popcount(unsigned v) noexcept { unsigned c=0u; while (v) { c+=v&1u; v>>=1u; } return c; }
namespace w203 {
namespace {
using devirt::vmctx::FullVmContext;
using u32 = std::uint32_t;
using u16 = std::uint16_t;
using u8  = std::uint8_t;
using u64 = std::uint64_t;
constexpr u32 kEntryKey   = 0xEEBFF10Du;
constexpr u32 kXorConst   = 0x3FA25D8Bu;
constexpr u32 kLeaConst   = 0x06648622u;
constexpr u32 kXorEdx     = 0x6936B78Bu;
constexpr u32 kStackConst = 0x1E97851Eu;
u32 rotl32(u32 x, u32 n) {
    n &= 31u;
    return n == 0u ? x : static_cast<u32>((x << n) | (x >> (32u - n)));
}
u16 rotl16(u16 x, u32 n) {
    n &= 15u;
    return n == 0u ? x : static_cast<u16>((x << n) | (x >> (16u - n)));
}
u32 bswap32(u32 x) {
    return ((x & 0x000000FFu) << 24u) | ((x & 0x0000FF00u) << 8u) |
           ((x & 0x00FF0000u) >> 8u)  | ((x & 0xFF000000u) >> 24u);
}
u32 add_flags(u32 a, u32 b, u32 entry_eflags) {
    const u64 wide = static_cast<u64>(a) + static_cast<u64>(b);
    const u32 r = static_cast<u32>(wide);
    const u32 cf = (wide >> 32u) != 0u ? 1u : 0u;
    const u32 pf = (vmp_popcount(static_cast<unsigned>(r & 0xFFu)) & 1u) == 0u ? 1u : 0u;
    const u32 af = ((a ^ b ^ r) & 0x10u) != 0u ? 1u : 0u;
    const u32 zf = r == 0u ? 1u : 0u;
    const u32 sf = (r >> 31u) & 1u;
    const u32 of = ((~(a ^ b) & (a ^ r) & 0x80000000u) != 0u) ? 1u : 0u;
    constexpr u32 kArithMask = 0x8D5u;
    return (entry_eflags & ~kArithMask) |
           (cf | (pf << 2u) | (af << 4u) | (zf << 6u) | (sf << 7u) | (of << 11u));
}
bool read32(const FullVmContext& ctx, u32 addr, u32& out) {
    out = ctx.read_u32(addr);
    return ctx.last_error == devirt::vmctx::VmStatus::Ok;
}
}
void handler_0408d303(FullVmContext& ctx) {
    const u32 ebx0 = ctx.ebx;
    const u32 esp0 = ctx.esp;
    const u32 ebp0 = ctx.ebp;
    const u32 esi0 = ctx.esi;
    const u32 edi0 = ctx.edi;
    const u32 eflags0 = ctx.eflags;
    u32 A, B, X14, V34;
    if (!read32(ctx, esi0,      A) ||
        !read32(ctx, esi0 + 4u, B) ||
        !read32(ctx, edi0 - 4u, X14) ||
        !read32(ctx, edi0 - 8u, V34)) {
        return;
    }
    const u32 k0_ax   = static_cast<u16>(kEntryKey);
    const u32 k0_bit  = k0_ax & 0xFu;
    const u32 k0_axb  = k0_ax ^ (1u << k0_bit);
    const u32 eax_inc = (kEntryKey & 0xFFFF0000u) | k0_axb;
    const u32 eax2    = eax_inc + 1u;
    const u8  al_after_inc = static_cast<u8>(eax2);
    const u16 ax_cbw = (al_after_inc & 0x80u) != 0u
                           ? static_cast<u16>(al_after_inc | 0xFF00u)
                           : static_cast<u16>(al_after_inc);
    const u32 eax_short = ax_cbw;
    const u32 eax_disp = static_cast<u32>(rotl16(ax_cbw, 0xCFu));
    const u32 sum = A + B;
    (void)ctx.write_u32(esi0 + 4u, sum);
    const u32 d1 = X14 ^ ebx0;
    const u32 d2 = d1 + eax2 + kLeaConst;
    const u32 d3 = rotl32(d2, 1u);
    const u32 d4 = bswap32(d3);
    const u32 d5 = d4 - 1u;
    const u32 d6 = d5 ^ kXorEdx ^ eax_short;
    const u32 decoded = 0u - d6;
    const u32 ecx_shl = eax_short << (eax_short & 0x1Fu);
    const u32 ecx_neg = 0u - ecx_shl;
    const u32 cx_final = static_cast<u16>(~static_cast<u16>(ecx_neg));
    const u32 ecx_final = (ecx_neg & 0xFFFF0000u) | cx_final;
    u32 ebx1 = ebx0 ^ decoded;
    (void)ctx.write_u32(esi0 + eax_disp - 7u, decoded);
    const u32 edx_second = ecx_neg & 0xFFu;
    const u32 edi_final = edi0 + edx_second - 8u;
    u32 eax_decode = V34 ^ ebx1 ^ kXorConst ^ edx_second;
    eax_decode = ~eax_decode;
    const u32 edx_final = static_cast<u32>(rotl16(
        static_cast<u16>(edx_second + 1u), 0xCDu));
    eax_decode = bswap32(eax_decode);
    const u32 eax_key2 = eax_decode + 1u;
    ebx1 ^= eax_key2;
    const u32 ebp_final = ebp0 + eax_key2;
    const u16 cx_signed = static_cast<u16>(cx_final);
    const u32 eax_final = (cx_signed & 0x8000u) != 0u
                              ? (0xFFFF0000u | cx_signed)
                              : static_cast<u32>(cx_signed);
    (void)ctx.write_u32(esp0 - 8u + edx_final - 0x1FFCu,
                        kStackConst);
    (void)ctx.write_u32(esp0 - 8u + (edx_final << 1u) - 0x4000u,
                        ebp_final);
    ctx.eax = eax_final;
    ctx.ebx = ebx1;
    ctx.ecx = ecx_final;
    ctx.edx = edx_final;
    ctx.edi = edi_final;
    ctx.ebp = ebp_final;
    ctx.eip = ebp_final;
    ctx.eflags = add_flags(ebp0, eax_key2, eflags0);
    ctx.vm_eflags = ctx.eflags;
}
}
