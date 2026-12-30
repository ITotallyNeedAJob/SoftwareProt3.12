#include "handlers/handler_04284b13.hpp"
#include <cstddef>
#include <cstdint>
namespace devirt {
namespace vmctx {
namespace {
inline std::uint32_t bswap32(std::uint32_t x) noexcept {
    return ((x & 0x000000FFu) << 24) | ((x & 0x0000FF00u) << 8) |
           ((x & 0x00FF0000u) >> 8) | ((x & 0xFF000000u) >> 24);
}
inline std::uint32_t rol32(std::uint32_t x, unsigned n) noexcept {
    n &= 31u;
    return n == 0u ? x : ((x << n) | (x >> (32u - n)));
}
inline std::uint32_t ror32(std::uint32_t x, unsigned n) noexcept {
    n &= 31u;
    return n == 0u ? x : ((x >> n) | (x << (32u - n)));
}
inline std::uint8_t rol8(std::uint8_t x, unsigned n) noexcept {
    n &= 7u;
    return n == 0u ? x : static_cast<std::uint8_t>((x << n) | (x >> (8u - n)));
}
inline std::uint8_t ror8(std::uint8_t x, unsigned n) noexcept {
    n &= 7u;
    return n == 0u ? x : static_cast<std::uint8_t>((x >> n) | (x << (8u - n)));
}
inline std::uint32_t cmp_flags(std::uint32_t a, std::uint32_t b) noexcept {
    const std::uint32_t r = a - b;
    std::uint32_t f = 0x202u;
    if (a < b)                        f |= 0x001u;
    std::uint32_t lo = r & 0xFFu;
    unsigned ones = 0u;
    for (unsigned i = 0u; i < 8u; ++i) { ones += (lo >> i) & 1u; }
    if ((ones & 1u) == 0u)            f |= 0x004u;
    if ((a & 0x0Fu) < (b & 0x0Fu))    f |= 0x010u;
    if (r == 0u)                      f |= 0x040u;
    if ((r >> 31u) != 0u)             f |= 0x080u;
    if (((a ^ b) & (a ^ r) & 0x80000000u) != 0u) f |= 0x800u;
    return f;
}
}
std::uint32_t ebp_pop_bswap(FullVmContext& ctx) noexcept {
    const std::uint32_t image_base = ctx.ebp - kH01Rva;
    const std::uint32_t esp0 = ctx.esp;
    const std::uint32_t edi0 = ctx.edi;
    const std::uint32_t esi0 = ctx.esi;
    const std::uint32_t ebp0 = ctx.ebp;
    const std::uint32_t key0 = ctx.ebx;
    std::uint32_t edi = edi0 - 4u;
    const std::uint32_t o = ctx.read_u32(edi);
    const std::uint32_t d = (bswap32(~(o ^ key0 ^ kH01XorConst)) + 1u);
    const std::uint32_t key1 = key0 ^ d;
    ctx.write_u32(esp0 - 4u, 0xCE291E92u);
    ctx.write_u32(esp0 - 4u, 0x31D6E16Eu);
    const std::uint32_t ebp1 = ebp0 + d;
    edi -= 1u;
    const std::uint8_t b = ctx.read_u8(edi);
    const std::uint8_t c0 = ror8(static_cast<std::uint8_t>(b ^ (key1 & 0xFFu)), 1u);
    const std::uint8_t count = rol8(static_cast<std::uint8_t>(
        static_cast<std::uint8_t>(~c0) + 0x97u), 1u);
    std::uint32_t key = key1 ^ static_cast<std::uint32_t>(count);
    std::uint32_t esi = esi0;
    const std::uint32_t iterations = (count == 0u) ? 1u : (count & 0x0Fu);
    for (std::uint32_t i = 0u; i < iterations; ++i) {
        ctx.write_u32(esp0 - 4u,  image_base + 0x042D7C18u);
        ctx.write_u32(esp0 - 8u,  0x0D95D40Bu);
        ctx.write_u32(esp0 - 4u,  0x55A7F31Du);
        ctx.write_u32(esp0 - 0xCu, image_base + 0x044A5377u);
        ctx.write_u32(esp0 - 0x10u, 0xE7B17D03u);
        ctx.write_u16(esp0 - 3u,  0x53F9u);
        ctx.write_u32(esp0 - 4u,  0x5553F91Eu);
        ctx.write_u8 (esp0 - 8u,  0x2Cu);
        ctx.write_u8 (esp0 - 8u,  0x80u);
        ctx.write_u32(esp0 - 0x14u, image_base + 0x04353FEEu);
        ctx.write_u32(esp0 - 0x18u, 0x4734D625u);
        ctx.write_u32(esp0 - 0x14u, 0x14AC5E1Bu);
        ctx.write_u32(esp0 - 0x1Cu, image_base + 0x0448C151u);
        ctx.write_u32(esp0 - 6u,  0xFD1F3FBFu);
        ctx.write_u32(esp0 - 0x20u, 0x4D1BA23Cu);
        ctx.write_u32(esp0 - 0x20u, 0x4D1BA23Du);
        edi -= 4u;
        const std::uint32_t o2 = ctx.read_u32(edi);
        std::uint32_t edx = ((o2 ^ key) + 1u);
        edx = ror32(edx, 1u);
        edx = 0u - edx;
        edx = ~edx;
        edx = bswap32(edx);
        edx = rol32(edx, 2u);
        edx -= kH01HelperSub;
        key ^= edx;
        ctx.write_u32(esi - 4u, edx);
        esi -= 4u;
        ctx.write_u32(esp0 - 0x1Cu, 0x6035E4A6u);
    }
    ctx.write_u32(esp0 - 4u, image_base + 0x0435A153u);
    ctx.eax = 0xFFFFFFACu;
    ctx.ebx = key;
    ctx.ecx = 0x0000002Du;
    ctx.edx = 0x152C1B2Du;
    ctx.esi = esi;
    ctx.edi = edi;
    ctx.ebp = ebp1;
    ctx.esp = esp0;
    ctx.eflags = cmp_flags(esi, esp0 + 0x94u);
    ctx.vm_eflags = ctx.eflags;
    ctx.eip = image_base + kH01DispatchRva;
    ctx.vm_eip = ctx.eip;
    return d;
}
}
}
