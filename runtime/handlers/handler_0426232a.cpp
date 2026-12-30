#include "handlers/handler_0426232a.hpp"
#include <cstdint>
inline unsigned vmp_popcount(unsigned v) noexcept { unsigned c=0u; while (v) { c+=v&1u; v>>=1u; } return c; }
namespace w204 {
namespace {
struct Regs {
    uint32_t eax, ebx, ecx, edx, esi, edi, ebp, esp;
};
inline uint32_t rol32(uint32_t v, uint32_t n) {
    n &= 31u;
    return n ? ((v << n) | (v >> (32u - n))) : v;
}
inline uint32_t ror32(uint32_t v, uint32_t n) {
    n &= 31u;
    return n ? ((v >> n) | (v << (32u - n))) : v;
}
inline uint8_t rol8(uint8_t v, uint32_t n) {
    n &= 7u;
    return n ? (uint8_t)((v << n) | (v >> (8u - n))) : v;
}
inline uint8_t ror8(uint8_t v, uint32_t n) {
    n &= 7u;
    return n ? (uint8_t)((v >> n) | (v << (8u - n))) : v;
}
inline uint16_t rol16(uint16_t v, uint32_t n) {
    n &= 15u;
    return n ? (uint16_t)((v << n) | (v >> (16u - n))) : v;
}
inline uint16_t ror16(uint16_t v, uint32_t n) {
    n &= 15u;
    return n ? (uint16_t)((v >> n) | (v << (16u - n))) : v;
}
inline uint32_t bswap32(uint32_t v) {
    return ((v & 0x000000ffu) << 24u) | ((v & 0x0000ff00u) << 8u) |
           ((v & 0x00ff0000u) >> 8u) | ((v & 0xff000000u) >> 24u);
}
}
void handler_0426232a(FullVmContext& ctx) {
    Regs R{ctx.eax, ctx.ebx, ctx.ecx, ctx.edx,
           ctx.esi, ctx.edi, ctx.ebp, ctx.esp};
    const uint32_t entry_eax = R.eax;
    const uint32_t entry_ecx = R.ecx;
    const uint32_t entry_edx = R.edx;
    const uint32_t entry_esp = R.esp;
    const uint32_t entry_eflags = ctx.eflags;
    uint32_t g_cmp_a = 0u, g_cmp_b = 0u;
    R.edx = (uint32_t)(ctx.read_u32(((uint32_t)(R.edi - 0x4))));
    R.eax = (uint32_t)(0x118f58b2u);
    R.edx = (uint32_t)((R.edx ^ R.ebx));
    R.eax = (R.eax & 0xffff0000u) | ((uint16_t)(rol16((uint16_t)((uint16_t)R.eax), 4)));
    R.ecx = (uint32_t)((uint32_t)((uint16_t)R.eax));
    R.edx = (uint32_t)(bswap32((uint32_t)(R.edx)));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ecx & (uint8_t)R.eax)));
    R.edx = (uint32_t)(((uint32_t)(R.edx) - 1u));
    R.eax = (uint32_t)((uint32_t)(-(int32_t)(uint32_t)(R.eax)));
    R.esp -= 4u; ctx.write_u32(R.esp, 0x0508233eu);
    R.edx = (uint32_t)((uint32_t)(-(int32_t)(uint32_t)(R.edx)));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint32_t)((uint8_t)R.eax) + 1u)));
    R.eax = (uint32_t)((R.eax ^ (1u<<((R.ecx)&0x1f))));
    { uint32_t _t=(uint32_t)((uint8_t)R.ecx); R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)((uint8_t)R.eax)); R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(_t)); }
    R.edx = (uint32_t)((~(uint32_t)(R.edx)));
    R.edx = (uint32_t)(((uint32_t)(R.edx) - (uint32_t)(0xde846503u) - 0u));
    ctx.write_u32(((uint32_t)(R.esp + R.ecx*2 - 0x117f8)),(uint32_t)(0x9fa56d98u));
    R.edx = (uint32_t)(rol32((uint32_t)(R.edx), 3));
    R.ebx = (uint32_t)((R.ebx ^ R.edx));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)((uint8_t)((int8_t)((uint8_t)R.eax) >> (1))));
    R.ebp = (uint32_t)(((uint32_t)(R.ebp) + (uint32_t)(R.edx)));
    (void)0;
    R.ecx = (uint32_t)((uint32_t)(ctx.read_u8(((uint32_t)(R.edi + R.ecx - 0x8c01)))));
    R.edx = (uint32_t)(ctx.read_u32(R.esp));
    R.esp += 4u;
    R.esp -= 4u; ctx.write_u32(R.esp, 0x03e3bf6cu);
    R.edi = (uint32_t)(((uint32_t)(R.edi) + (uint32_t)(0xfffffffbu) + 0u));
    R.edx = (uint32_t)(ctx.read_u32(R.esp));
    R.esp += 4u;
    R.edx = (uint32_t)(((uint32_t)(R.edx) + (uint32_t)(0x01022140u)));
    R.edx = (uint32_t)((uint32_t)(((uint32_t)(R.eax + +0x3518da35))));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ecx ^ (uint8_t)R.ebx)));
    R.eax = (uint32_t)(int32_t)(int16_t)(uint16_t)R.eax;
    R.edx = (R.edx & 0xffff0000u) | ((uint16_t)(((uint16_t)R.edx | (uint16_t)R.edx)));
    R.eax = (uint32_t)((R.eax ^ R.edx));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(ror8((uint8_t)((uint8_t)R.ecx), 1)));
    R.edx = (uint32_t)(((uint32_t)(R.edx) - (uint32_t)(R.edx)));
    R.eax = (uint32_t)(int32_t)(int16_t)(uint16_t)R.eax;
    R.esp -= 4u; ctx.write_u32(R.esp,(uint32_t)(R.eax));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)((~(uint32_t)((uint8_t)R.ecx))));
    R.edx = (uint32_t)((uint32_t)(-(int32_t)(uint32_t)(R.edx)));
    R.eax = (uint32_t)(((uint32_t)(R.eax) + (uint32_t)(ctx.read_u32(((uint32_t)(R.esp + R.eax*2 - 0x74aa))))));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint32_t)((uint8_t)R.ecx) + (uint32_t)((uint8_t)0x97) + 0u)));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(rol8((uint8_t)((uint8_t)R.ecx), 1)));
    R.edx = (R.edx & 0xffff0000u) | ((uint16_t)(((uint32_t)((uint16_t)R.edx) + (uint32_t)(ctx.read_u16(((uint32_t)(R.esp + R.eax - 0x74aa)))))));
    R.ebx = (R.ebx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ebx ^ (uint8_t)R.ecx)));
    R.esp = (uint32_t)((uint32_t)(((uint32_t)(R.esp + +0x4))));
    R.edx = (uint32_t)(0x6e0c6a19u);
    R.esp -= 4u; ctx.write_u32(R.esp, 0x04f5b38fu);
    R.edx = (uint32_t)(ctx.read_u32(((uint32_t)(R.esi + R.edx - 0x6e0c6a19))));
    R.esp -= 4u; ctx.write_u32(R.esp,(uint32_t)(0xe909bd20u));
    R.eax = (uint32_t)(ctx.read_u32(((uint32_t)(R.esi + +0x4))));
    R.esp -= 4u; ctx.write_u32(R.esp,(uint32_t)(0x993712b4u));
    R.esi = (uint32_t)(((uint32_t)(R.esi) + (uint32_t)(0x00000004u)));
    R.edx = (uint32_t)(((uint32_t)(R.edx) + (uint32_t)(R.eax)));
    R.esp -= 4u; ctx.write_u32(R.esp, 0x04e4086cu);
    ctx.write_u32(((uint32_t)(R.esi)),(uint32_t)(R.edx));
    R.ecx = (uint32_t)(((uint32_t)(R.ecx) - (uint32_t)(0x00000001u)));
    R.esp -= 4u; ctx.write_u32(R.esp,(uint32_t)(0xb39ffa3du));
    R.esp -= 4u; ctx.write_u32(R.esp,(uint32_t)(0xf423ec21u));
    R.esp -= 4u; ctx.write_u32(R.esp, 0x04e8d97eu);
    R.esp = (uint32_t)((uint32_t)(((uint32_t)(R.esp + +0x1c))));
    R.ecx = (uint32_t)(0x16076a0eu);
    R.edx = (uint32_t)(ctx.read_u32(((uint32_t)(R.esi + R.ecx*4 - 0x581da838))));
    R.esi = (uint32_t)((uint32_t)(((uint32_t)(R.esi + R.ecx*4 - 0x581da834))));
    R.edi = (uint32_t)((uint32_t)(((uint32_t)(R.edi + R.ecx*2 - 0x2c0ed41d))));
    R.eax = (uint32_t)((uint32_t)(((uint32_t)(R.ecx*4 + +0x4c277193))));
    R.eax = (uint32_t)(((uint32_t)(R.eax) >> ((((uint8_t)R.ecx)&0x1f))));
    R.ecx = (uint32_t)((uint32_t)(ctx.read_u8(((uint32_t)(R.edi + R.ecx*2 - 0x2c0ed41c)))));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(rol8((uint8_t)((uint8_t)R.eax), 5)));
    R.eax = (R.eax & 0xffff0000u) | ((uint16_t)(((uint16_t)R.eax ^ (uint16_t)R.eax)));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ecx ^ (uint8_t)R.ebx)));
    R.eax = (uint32_t)(((uint32_t)(R.eax) << (23)));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint32_t)((uint8_t)R.ecx) + 1u)));
    R.eax = (uint32_t)((R.eax & ~(1u<<((0x00000006u)&0x1f))));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)((uint8_t)((int8_t)((uint8_t)R.eax) >> (7))));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(rol8((uint8_t)((uint8_t)R.ecx), 1)));
    R.eax = (uint32_t)(((uint32_t)((int32_t)(R.eax) >> (16))));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint8_t)R.eax & (uint8_t)0x3e)));
    R.eax = (R.eax & 0xffff0000u) | ((uint16_t)(((uint32_t)((uint16_t)R.eax) - 1u)));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint32_t)((uint8_t)R.ecx) + (uint32_t)((uint8_t)0x3d) + 0u)));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ecx ^ (uint8_t)0xdc)));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ecx ^ (uint8_t)R.eax)));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ecx ^ (uint8_t)R.eax)));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint32_t)((uint8_t)R.ecx) + (uint32_t)((uint8_t)0x3b))));
    R.esp -= 4u; ctx.write_u32(R.esp,(uint32_t)(R.eax));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ecx ^ (uint8_t)R.eax)));
    R.esp -= 4u; ctx.write_u32(R.esp, 0x04c5238du);
    R.eax = (R.eax & 0xffff0000u) | ((uint16_t)(((uint16_t)R.eax ^ (uint16_t)R.eax)));
    R.ebx = (R.ebx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ebx ^ (uint8_t)R.ecx)));
    R.eax = (R.eax & 0xffff0000u) | ((uint16_t)(((uint32_t)((uint16_t)R.eax) - 1u)));
    R.eax = (uint32_t)((~(uint32_t)(R.eax)));
    R.ecx = (uint32_t)((uint32_t)(((uint32_t)(R.esp + R.ecx + +0x8))));
    R.esp -= 4u; ctx.write_u32(R.esp,(uint32_t)(R.eax));
    R.eax = (R.eax & 0xffff0000u) | ((uint16_t)(((uint32_t)((uint16_t)R.eax) ^ ((1u<<((0x00000095u)&0x1f)) & 0xffff))));
    ctx.write_u32(((uint32_t)(R.ecx)),(uint32_t)(R.edx));
    R.edi = (uint32_t)(((uint32_t)(R.edi) - (uint32_t)(0x00000001u) - 0u));
    R.eax = (uint32_t)((uint32_t)(ctx.read_u8(((uint32_t)(R.edi)))));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint8_t)R.eax ^ (uint8_t)R.ebx)));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint32_t)((uint8_t)R.eax) + (uint32_t)((uint8_t)0xbd))));
    R.esp -= 4u; ctx.write_u32(R.esp,(uint32_t)(0x4b14a186u));
    R.ecx = (uint32_t)(ctx.read_u32(((uint32_t)(R.esp + +0x4))));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(rol8((uint8_t)((uint8_t)R.eax), 1)));
    R.edx = (uint32_t)((uint32_t)(((uint32_t)(R.ecx + R.ecx*8 - 0x7f95ec3))));
    R.ecx = (uint32_t)((uint32_t)(-(int32_t)(uint32_t)(R.ecx)));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)((uint32_t)(-(int32_t)(uint32_t)((uint8_t)R.eax))));
    { uint32_t _a=(uint32_t)(R.ecx), _b=(uint32_t)(R.edx); R.ecx = (uint32_t)(_a+_b); R.edx = (uint32_t)(_a); }
    R.ecx = (R.ecx & 0xffff0000u) | ((uint16_t)(rol16((uint16_t)((uint16_t)R.ecx), 3)));
    ctx.write_u32(((uint32_t)(R.esp + R.edx*2 - 0x1fffc)),(uint32_t)(rol32((uint32_t)(ctx.read_u32(((uint32_t)(R.esp + R.edx*2 - 0x1fffc)))), (((uint8_t)R.ecx)&0x1f))));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint8_t)R.eax ^ (uint8_t)0x74)));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint8_t)R.eax ^ (uint8_t)R.ecx)));
    R.ecx = (uint32_t)(ctx.read_u32(R.esp));
    R.esp += 4u;
    ctx.write_u32(((uint32_t)(R.esp + R.edx*4 - 0x3fffc)),(uint32_t)(0x889c0b85u));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(ror8((uint8_t)((uint8_t)R.eax), 1)));
    { uint32_t _t=(uint32_t)(ctx.read_u32(((uint32_t)(R.esp + R.ecx - 0x4b14a17e)))); ctx.write_u32(((uint32_t)(R.esp + R.ecx - 0x4b14a17e)),(uint32_t)(R.ecx)); R.ecx = (uint32_t)(_t); }
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint32_t)((uint8_t)R.eax) - (uint32_t)((uint8_t)0x99))));
    R.ecx = (R.ecx & 0xffff0000u) | ((uint16_t)(((uint16_t)R.ecx | (uint16_t)0xad15)));
    R.ecx = (uint32_t)(((uint32_t)(R.ecx) - (uint32_t)(R.edx) - 0u));
    R.edx = (R.edx & 0xffffff00u) | ((uint8_t)((0)?1u:0u));
    R.ebx = (R.ebx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ebx ^ (uint8_t)R.eax)));
    R.edx = (R.edx & 0xffffff00u) | ((uint8_t)(rol8((uint8_t)((uint8_t)R.edx), 1)));
    R.eax = (uint32_t)((uint32_t)(((uint32_t)(R.esp + R.eax + +0xc))));
    R.ecx = (R.ecx & 0xffff0000u) | ((uint16_t)(((uint32_t)((uint16_t)R.ecx) | ((1u<<(((uint16_t)R.edx)&0x1f)) & 0xffff))));
    R.edx = (uint32_t)(ctx.read_u32(((uint32_t)(R.edx + R.eax - 0x10000))));
    R.esi = (uint32_t)(((uint32_t)(R.esi) - (uint32_t)(0x00000003u) - 1u));
    ctx.write_u32(((uint32_t)(R.esi)),(uint32_t)(R.edx));
    R.eax = (uint32_t)((uint32_t)((uint8_t)R.ecx));
    R.edx = (uint32_t)((uint32_t)((uint16_t)R.eax));
    ctx.write_u32(((uint32_t)(R.esp + R.eax*2 - 0x1fe)),(uint32_t)(R.ebp));
    R.esp += 12u;
    R.edi = (uint32_t)(((uint32_t)(R.edi) - (uint32_t)(0x00000001u)));
    R.eax = (uint32_t)(0x748f8216u);
    R.eax = (R.eax & 0xffff0000u) | ((uint16_t)((uint16_t)((int16_t)((uint16_t)R.eax) >> (14))));
    R.edx = (uint32_t)((uint32_t)((uint16_t)R.eax));
    R.ecx = (uint32_t)((uint32_t)(ctx.read_u8(((uint32_t)(R.edi + R.eax - 0x748ffffe)))));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)((uint8_t)((uint8_t)((uint8_t)R.eax) << (2))));
    R.edx = (R.edx & 0xffffff00u) | ((uint8_t)(ror8((uint8_t)((uint8_t)R.edx), 6)));
    R.eax = (uint32_t)((R.eax & ~(1u<<((0x00000027u)&0x1f))));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ecx ^ (uint8_t)R.ebx)));
    R.eax = (R.eax & 0xffff0000u) | ((uint32_t)(int32_t)(int16_t)(uint16_t)R.eax);
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(ror8((uint8_t)((uint8_t)R.ecx), 1)));
    R.esp -= 4u; ctx.write_u32(R.esp,(uint32_t)(R.eax));
    R.edx = (R.eax & 0x80000000u)?0xffffffffu:0u;
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)((~(uint32_t)((uint8_t)R.ecx))));
    R.edx = (uint32_t)((R.edx | (1u<<((R.edx)&0x1f))));
    R.eax = (R.eax & 0xffff0000u) | ((uint32_t)(int32_t)(int16_t)(uint16_t)R.eax);
    ctx.write_u32(((uint32_t)(R.esp + R.eax - 0x748fff78)),(uint32_t)(((uint32_t)(ctx.read_u32(((uint32_t)(R.esp + R.eax - 0x748fff78)))) >> (19))));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(((uint32_t)((uint8_t)R.ecx) + (uint32_t)((uint8_t)0x96) + 1u)));
    R.eax = (uint32_t)(((uint32_t)(R.eax) - (uint32_t)(R.eax)));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)(rol8((uint8_t)((uint8_t)R.ecx), 1)));
    R.eax = (R.eax & 0xffff0000u) | ((uint16_t)(((uint32_t)((uint16_t)R.eax) - (uint32_t)((uint16_t)R.edx))));
    R.esp -= 4u; ctx.write_u32(R.esp, 0x04efefb5u);
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(rol8((uint8_t)((uint8_t)R.eax), 3)));
    R.ebx = (R.ebx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ebx ^ (uint8_t)R.ecx)));
    R.esp = (uint32_t)((uint32_t)(((uint32_t)(R.esp + +0x8))));
    const uint32_t _loop_N = R.ecx;
    for (uint32_t _loop_it = 0u; _loop_it < _loop_N; ++_loop_it) {
    R.edx = (uint32_t)(0x7d84c92bu);
    R.edx = (uint32_t)(bswap32((uint32_t)(R.edx)));
    R.edi = (uint32_t)((uint32_t)(((uint32_t)(R.edi + R.edx - 0x2bc9847e))));
    R.eax = (uint32_t)((uint32_t)(((uint32_t)(R.edx + R.edx*8 - 0x7977615c))));
    R.edx = (uint32_t)(ror32((uint32_t)(R.edx), 11));
    R.eax = (uint32_t)((uint32_t)(ctx.read_u8(((uint32_t)(R.edi + R.eax - 0x109e4709)))));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint8_t)R.eax ^ (uint8_t)R.ebx)));
    R.edx = (R.edx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.edx & (uint8_t)(R.edx>>8))));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint32_t)((uint8_t)R.eax) + (uint32_t)((uint8_t)0x9d) + 0u)));
    R.edx = (R.edx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.edx & (uint8_t)(R.edx>>8))));
    R.edx = (R.edx & 0xffff0000u) | ((uint16_t)(((uint32_t)((uint16_t)R.edx) + (uint32_t)((uint16_t)R.edx))));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint8_t)R.eax ^ (uint8_t)0xea)));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint8_t)R.eax ^ (uint8_t)R.edx)));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(ror8((uint8_t)((uint8_t)R.eax), 1)));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint32_t)((uint8_t)R.eax) - (uint32_t)((uint8_t)0xa7))));
    R.edx = (uint32_t)(ror32((uint32_t)(R.edx), 19));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(ror8((uint8_t)((uint8_t)R.eax), 1)));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint8_t)R.eax ^ (uint8_t)0xce)));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint8_t)R.eax ^ (uint8_t)R.edx)));
    R.edx = (uint32_t)((R.edx ^ R.edx));
    R.edx = (R.edx & 0xffffff00u) | ((uint8_t)((uint32_t)(-(int32_t)(uint32_t)((uint8_t)R.edx))));
    R.eax = (R.eax & 0xffffff00u) | ((uint8_t)(((uint32_t)((uint8_t)R.eax) - (uint32_t)((uint8_t)0x02) - 0u)));
    R.edx = (uint32_t)((R.edx ^ (1u<<((R.edx)&0x1f))));
    R.ebx = (R.ebx & 0xffffff00u) | ((uint8_t)(((uint8_t)R.ebx ^ (uint8_t)R.eax)));
    R.esp -= 4u; ctx.write_u32(R.esp,(uint32_t)(R.edx));
    R.edx = (uint32_t)(((uint32_t)(R.edx) >> (16)));
    R.eax = (uint32_t)((uint32_t)(((uint32_t)(R.esp + R.eax + +0x4))));
    R.edx = (R.edx & 0xffffff00u) | ((uint8_t)(((uint32_t)((uint8_t)R.edx) + (uint32_t)((uint8_t)(R.edx>>8)))));
    R.edx = (uint32_t)(((uint32_t)(R.edx) + (uint32_t)(ctx.read_u32(((uint32_t)(R.eax + R.edx*2))))));
    ctx.write_u32(((uint32_t)(R.esp)),(uint32_t)(((uint32_t)(ctx.read_u32(((uint32_t)(R.esp)))) - 1u)));
    R.esp -= 4u; ctx.write_u32(R.esp,(uint32_t)(0x6623902eu));
    R.esi = (uint32_t)(((uint32_t)(R.esi) - (uint32_t)(0x00000004u)));
    ctx.write_u32(((uint32_t)(R.esi)),(uint32_t)(R.edx));
    ctx.write_u32(((uint32_t)(R.esp + +0x2)),(uint32_t)((ctx.read_u32(((uint32_t)(R.esp + +0x2))) | 0x6da2069du)));
    ctx.write_u32(((uint32_t)(R.esp + +0x4)),(uint32_t)(0xf11f1905u));
    R.ecx = (uint32_t)(((uint32_t)(R.ecx) - (uint32_t)(0x00000001u) - 0u));
    R.esp = (uint32_t)((uint32_t)(((uint32_t)(R.esp + +0x8))));
    }
    R.eax = (uint32_t)(0x8a1c4c21u);
    R.ecx = (uint32_t)((uint32_t)(((uint32_t)(R.eax*2 - 0x65419642))));
    R.esp -= 4u; ctx.write_u32(R.esp, 0x050da553u);
    R.edi = (uint32_t)(((uint32_t)(R.edi) - (uint32_t)(0x00000004u)));
    R.edx = (uint32_t)(ctx.read_u32(((uint32_t)(R.edi))));
    R.edx = (uint32_t)((R.edx ^ R.ebx));
    R.edx = (uint32_t)(((uint32_t)(R.edx) - (uint32_t)(0x8590d037u)));
    R.edx = (uint32_t)((~(uint32_t)(R.edx)));
    R.ecx = (R.ecx & 0xffffff00u) | ((uint8_t)((uint32_t)(-(int32_t)(uint32_t)((uint8_t)R.ecx))));
    R.edx = (uint32_t)((R.edx ^ 0xd6aa8905u));
    R.edx = (uint32_t)((R.edx ^ R.eax));
    R.edx = (uint32_t)((uint32_t)(((uint32_t)(R.edx + R.eax - 0x667c1069))));
    R.eax = (uint32_t)(ctx.read_u32(R.esp));
    R.esp += 4u;
    R.ebx = (uint32_t)((R.ebx ^ R.edx));
    R.ebp = (uint32_t)(((uint32_t)(R.ebp) + (uint32_t)(R.edx)));
    R.ecx = (uint32_t)(0x91377694u);
    R.ecx = (uint32_t)(((uint32_t)(R.ecx) << (27)));
    R.ecx = (uint32_t)((~(uint32_t)(R.ecx)));
    R.ecx = (uint32_t)((uint32_t)(((uint32_t)(R.esp + R.ecx - 0x5fffff6b))));
    g_cmp_a = (uint32_t)(R.esi); g_cmp_b = (uint32_t)(R.ecx); (void)g_cmp_b;
    R.esp -= 4u; ctx.write_u32(R.esp, 0x04f0a153u);
    R.esp = (uint32_t)((uint32_t)(((uint32_t)(R.esp + +0x4))));
    R.edx = (uint32_t)(0x152c1b2du);
    R.ecx = (uint32_t)((uint32_t)((uint8_t)R.edx));
    const uint32_t cres = g_cmp_a - g_cmp_b;
    uint32_t fin = entry_eflags & 0x00000202u;
    if (g_cmp_a < g_cmp_b) fin |= 0x001u;
    const uint8_t plo = static_cast<uint8_t>(cres);
    if (((vmp_popcount(static_cast<unsigned>(plo)) & 1u) & 1u) == 0u) fin |= 0x004u;
    if (((g_cmp_a ^ g_cmp_b ^ cres) & 0x10u) != 0u) fin |= 0x010u;
    if (cres == 0u) fin |= 0x040u;
    if ((cres & 0x80000000u) != 0u) fin |= 0x080u;
    if ((((g_cmp_a ^ g_cmp_b) & (g_cmp_a ^ cres)) & 0x80000000u) != 0u)
        fin |= 0x800u;
    ctx.eax = entry_eax;
    ctx.ecx = entry_ecx;
    ctx.edx = entry_edx;
    ctx.esp = entry_esp;
    ctx.eflags = fin;
    ctx.vm_eflags = fin;
    ctx.ebx = R.ebx;
    ctx.edi = R.edi;
    ctx.esi = R.esi;
    ctx.ebp = R.ebp;
    ctx.vm_ebp = R.ebp;
    ctx.vm_esp = entry_esp;
}
}
