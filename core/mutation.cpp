#include "mutation.hpp"
#include <cstddef>
#include <cstdint>
#include <vector>
namespace vmp {
namespace mutation {
const Evidence kEvidence[] = {
    {"E01", 0x044B7A77u,
     "0fb64425fa83d5faf75c240c874c240481c17e4a0100ffe1",
     "dispatch: movzx eax,[ebp-6]; adc ebp,-6; neg [esp+c]; xchg [esp+4],ecx; "
     "add ecx,0x14a7e; jmp ecx",
     "SHIPPED EVIDENCE E01"},
    {"E02", 0x044B7A87u, "81c17e4a0100ffe1",
     "add ecx,0x14a7e; jmp ecx -- 100 stubs of form 874c2404 81c1<imm32> ffe1,"
     "all addends unique (build-time PRNG)",
     "SHIPPED EVIDENCE E02"},
    {"E03", 0x04284B13u, "b9227eaf318dbc39da8150ce",
     "mov ecx,0x31af7e22; lea edi,[ecx+edi-0x31af7e26] => edi-=4 "
     "(0x31af7e26-0x31af7e22=4): constant unfold",
     "SHIPPED EVIDENCE E03"},
    {"E04", 0x0450FD74u, "b884e7992b8dbc387b1866d4",
     "mov eax,0x2b99e784; lea edi,[eax+edi-0x2b99e785] => edi-=1: constant unfold",
     "SHIPPED EVIDENCE E04"},
    {"E05", 0x04284B24u, "d3f9d3ea",
     "sar ecx,cl; shr edx,cl -- variable-count shifts on a constant register (junk)",
     "SHIPPED EVIDENCE CHAINS"},
    {"E06", 0x04284B2Fu, "c1f1bcc1c943",
     "sal ecx,0xbc; ror ecx,0x43 -- dead immediate shifts on a constant register",
     "SHIPPED EVIDENCE CHAINS"},
    {"E07", 0x04284B44u, "33d1",
     "xor edx,ecx with ECX reduced to 0 by sar/sal/ror/sal -> identity (junk)",
     "SHIPPED EVIDENCE H01"},
    {"E08", 0x04284B49u, "f7d2",
     "not edx -- doubled neg/not pairs cancel in junk fragments",
     "SHIPPED EVIDENCE CHAINS"},
    {"E09", 0x04284B53u, "0fca4142",
     "bswap edx; inc ecx; inc edx -- live transform prefix (kept, not junk)",
     "SHIPPED EVIDENCE H01"},
    {"E10", 0x04284BAAu, "c0840cefd5fd8aa1",
     "rol byte ptr [esp+ecx-0x75022a11],0xa1 -- memory junk on native stack",
     "SHIPPED EVIDENCE CHAINS"},
    {"E11", 0x04284C8Au, "f69c940152faff",
     "neg dword ptr [esp+edx*4-0x5adff] -- memory junk",
     "SHIPPED EVIDENCE CHAINS"},
    {"E12", 0x04284C9Eu, "8794540029fdff",
     "xchg dword ptr [esp+edx*2-0x2d700],edx -- memory junk",
     "SHIPPED EVIDENCE CHAINS"},
    {"E13", 0x0434AA3Bu, "66c1b40c348640a68e",
     "sal word ptr [esp+ecx-0x59bf79cc],0x8e -- memory junk",
     "SHIPPED EVIDENCE CHAINS"},
    {"E14", 0x04284BE7u, "662b840402ffafab",
     "sub ax,word ptr [esp+eax-0x545000fe] -- memory junk",
     "SHIPPED EVIDENCE CHAINS"},
    {"E15", 0x04284B60u, "0f8190930200",
     "jno 0x042aDEF6 -- fixed-flag opaque predicate selecting a decoy chain",
     "SHIPPED EVIDENCE E15"},
    {"E16", 0x002CBACAFu, "0f85935733ff",
     "jne -- opaque predicate used as a concrete blocker in the startup chain",
     "SHIPPED EVIDENCE E16"},
    {"E17", 0x044EF04Bu, "366644",
     "inc sp (0x36 segment prefix) -- ESP drift junk (+2 across the drift run)",
     "SHIPPED EVIDENCE E17"},
    {"E18", 0x044EF064u, "44",
     "inc esp -- ESP drift junk (+1)",
     "SHIPPED EVIDENCE E18"},
    {"E19", 0x044EF080u, "4c",
     "dec esp -- ESP drift junk (-1)",
     "SHIPPED EVIDENCE E18"},
    {"E20", 0x044EF03Eu, "c7843480b8e1a53e4fb1bdff",
     "mov dword [esp+esi-0x5a1e4780],0xbdb14f3e -- context magic / key-adjacent seed",
     "SHIPPED EVIDENCE E20"},
    {"E21", 0x044EF065u, "0fb6843489b8e1a5",
     "movzx eax,byte [esp+esi-0x5a1e4777] -- selector byte O[S]",
     "SHIPPED EVIDENCE E21"},
    {"E22", 0x044EF09Au, "f79c3488b8e1a5",
     "neg dword [esp+esi-0x5a1e4778] -- selector stream advance S_next=(-dword)&0xff",
     "SHIPPED EVIDENCE E22"},
    {"E23", 0x044CCED5u, "bbbf503b9c",
     "mov ebx,0x9c3b50bf -- key reset immediate (F11)",
     "SHIPPED EVIDENCE E23"},
    {"E24", 0x044B7A12u, "e8958e85fe",
     "opaque call to 0x02d108ac, whose body is entropy-6.428 junk ending jmp edi",
     "SHIPPED EVIDENCE E24"},
    {"E25", 0x0431312Cu, "8b16b91c23bee5b83cc714f2c0e9e3",
     "handler entry: mov edx,[esi]; junk mov ecx,0xe5be231c; shr cl,3 (dead, "
     "CL overwritten) then byte decode chain",
     "SHIPPED EVIDENCE E25"},
    {"E26", 0x0408D303u, "e9b5c4ffff",
     "jmp 0x040897BD -- trampoline; in-window ALU is opaque-jump decoy",
     "SHIPPED EVIDENCE E26"},
    {"E27", 0x002FEA333u,
     "b9b59a869233c30fbed18954240066c1faed2bc2e9e5f04702",
     "resolver helper: mov ecx,0x92869ab5; xor eax,ebx; movsx edx,cl; ...; "
     "plaintext mutation-obfuscated x86",
     "SHIPPED EVIDENCE E27"},
    {"E28", 0x044EF089u, "8d9c5125430f98",
     "lea ebx,[ecx+edx*2-0x67f0bcdb] -- rolling-key arithmetic (CF/OF dependent)",
     "SHIPPED EVIDENCE E28"},
    {"E29", 0x044EF091u, "33c3",
     "xor eax,ebx -- rolling key propagation; paired with 33d8/33da/32d9 (K^=D)",
     "SHIPPED EVIDENCE E29"},
    {"E30", 0x002CBACBBu, "be80471e5a",
     "mov esi,0x5a1e4780 -- fold constant cancelled by lea displacement",
     "SHIPPED EVIDENCE E30"},
    {"E31", 0x044B7A8Fu, "c17c24086268124f268c81d900000000",
     "mutation junk / overlapping basic block immediately after the dispatcher",
     "SHIPPED EVIDENCE E31"},
    {"E32", 0x00000000u, "",
     "self-modifying bands: PAGE_EXECUTE_READWRITE at 0x7c1000-0x11f7000 and"
     "0x2600000-0x34c9000, PAGE_WRITECOPY bands, INT3 Debug Mode",
     "SHIPPED EVIDENCE E32"},
    {"E33", 0x04418652u, "0fb64fff83c7ff32cbd0c9b8b2258bea0fbed0f6d180c197d0c1",
     "fully recovered 8-bit family: d = rol1((~ror1(raw^K8))+0x97), K8^=d",
     "SHIPPED EVIDENCE E33"},
    {"E34", 0x044EF0B1u, "8da4478d5f2651",
     "lea esp,[edi+eax*2+0x51265f8d] -- stack-pointer mutation junk",
     "SHIPPED EVIDENCE E34"},
    {"E35", 0x044B7A7Cu, "83d5fa",
     "adc ebp,-6 -- flag-dependent EIP advance folded into the dispatcher",
     "SHIPPED EVIDENCE E35"},
    {"E36", 0x0577903Cu, "81db28d1183d",
     "sbb ebx,0x3d18d128 -- flag-dependent rolling-key arithmetic",
     "SHIPPED EVIDENCE E36"},
    {"E37", 0x044CAF5Bu, "0fb3d0",
     "btr eax,edx -- bit-test/reset mutation marker",
     "SHIPPED EVIDENCE MARKER"},
    {"E38", 0x044A0043u, "660fb3d5",
     "btr bp,dx -- word-form bit-test/reset mutation marker",
     "SHIPPED EVIDENCE MARKER"},
    {"E39", 0x044BDFC3u, "cd5a",
     "int 0x5a -- mutation marker instruction (2,984 markers censused)",
     "SHIPPED EVIDENCE MARKER"},
    {"E40", 0x044A7AADu, "cd33",
     "int 0x33 -- mutation marker instruction",
     "SHIPPED EVIDENCE MARKER"},
};
const std::size_t kEvidenceCount = sizeof(kEvidence) / sizeof(kEvidence[0]);
void ByteBuffer::u8(std::uint8_t b) { buf_.push_back(b); }
void ByteBuffer::raw(std::initializer_list<std::uint8_t> bs) {
    for (std::uint8_t b : bs) buf_.push_back(b);
}
void ByteBuffer::u32le(std::uint32_t v) {
    buf_.push_back(static_cast<std::uint8_t>(v));
    buf_.push_back(static_cast<std::uint8_t>(v >> 8));
    buf_.push_back(static_cast<std::uint8_t>(v >> 16));
    buf_.push_back(static_cast<std::uint8_t>(v >> 24));
}
void ByteBuffer::i32le(std::int32_t v) {
    u32le(static_cast<std::uint32_t>(v));
}
void ByteBuffer::append(const std::vector<std::uint8_t>& v) {
    buf_.insert(buf_.end(), v.begin(), v.end());
}
BuildRng::BuildRng(std::uint32_t seed) noexcept : s_(seed ? seed : 0x9E3779B9u) {}
void BuildRng::reseed(std::uint32_t seed) noexcept {
    s_ = seed ? seed : 0x9E3779B9u;
}
std::uint32_t BuildRng::next() noexcept {
    std::uint32_t x = s_;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    s_ = x;
    return x;
}
std::uint32_t BuildRng::range(std::uint32_t n) noexcept {
    if (n == 0u) return 0u;
    return next() % n;
}
std::uint8_t BuildRng::byte() noexcept {
    return static_cast<std::uint8_t>(next() & 0xFFu);
}
std::uint32_t BuildRng::imm32() noexcept { return next(); }
KeyStream::KeyStream(std::uint32_t seed) noexcept : k_(seed) {}
void KeyStream::reset(std::uint32_t seed) noexcept { k_ = seed; }
std::uint32_t KeyStream::mix(std::uint32_t d) noexcept {
    k_ ^= d;
    return d;
}
std::uint8_t KeyStream::mix8(std::uint8_t d8) noexcept {
    k_ ^= static_cast<std::uint32_t>(d8);
    return d8;
}
std::uint32_t rotl32(std::uint32_t x, unsigned n) noexcept {
    n &= 31u;
    return n == 0u ? x : ((x << n) | (x >> (32u - n)));
}
std::uint32_t rotr32(std::uint32_t x, unsigned n) noexcept {
    n &= 31u;
    return n == 0u ? x : ((x >> n) | (x << (32u - n)));
}
std::uint32_t bswap32(std::uint32_t x) noexcept {
    return ((x & 0x000000FFu) << 24) | ((x & 0x0000FF00u) << 8) |
           ((x & 0x00FF0000u) >> 8) | ((x & 0xFF000000u) >> 24);
}
std::uint8_t rotl8(std::uint8_t x, unsigned n) noexcept {
    n &= 7u;
    if (n == 0u) return x;
    return static_cast<std::uint8_t>((x << n) | (x >> (8u - n)));
}
std::uint8_t rotr8(std::uint8_t x, unsigned n) noexcept {
    n &= 7u;
    if (n == 0u) return x;
    return static_cast<std::uint8_t>((x >> n) | (x << (8u - n)));
}
std::uint32_t load32le(const std::uint8_t* p) noexcept {
    return static_cast<std::uint32_t>(p[0]) |
           (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16) |
           (static_cast<std::uint32_t>(p[3]) << 24);
}
std::uint8_t reg_code(Reg32 r) noexcept { return static_cast<std::uint8_t>(r); }
void emit_inc(ByteBuffer& out, Reg32 r) {
    out.u8(static_cast<std::uint8_t>(0x40u + reg_code(r)));
}
void emit_dec(ByteBuffer& out, Reg32 r) {
    out.u8(static_cast<std::uint8_t>(0x48u + reg_code(r)));
}
void emit_shift_imm(ByteBuffer& out, Reg32 r, Shift s, std::uint8_t count) {
    const std::uint8_t ext = static_cast<std::uint8_t>(s);
    out.raw({0xC1u,
             static_cast<std::uint8_t>(0xC0u | (ext << 3) | reg_code(r)),
             count});
}
void emit_shift_cl(ByteBuffer& out, Reg32 r, Shift s) {
    const std::uint8_t ext = static_cast<std::uint8_t>(s);
    out.raw({0xD3u, static_cast<std::uint8_t>(0xC0u | (ext << 3) | reg_code(r))});
}
void emit_neg(ByteBuffer& out, Reg32 r) {
    out.raw({0xF7u, static_cast<std::uint8_t>(0xD8u + reg_code(r))});
}
void emit_not(ByteBuffer& out, Reg32 r) {
    out.raw({0xF7u, static_cast<std::uint8_t>(0xD0u + reg_code(r))});
}
void emit_xor_imm(ByteBuffer& out, Reg32 r, std::uint32_t imm) {
    out.u8(0x81u);
    out.u8(static_cast<std::uint8_t>(0xF0u + reg_code(r)));
    out.u32le(imm);
}
void emit_xor_reg(ByteBuffer& out, Reg32 dst, Reg32 src) {
    out.raw({0x33u,
             static_cast<std::uint8_t>(0xC0u | (reg_code(dst) << 3) |
                                       reg_code(src))});
}
void emit_add_imm(ByteBuffer& out, Reg32 r, std::uint32_t imm) {
    out.u8(0x81u);
    out.u8(static_cast<std::uint8_t>(0xC0u + reg_code(r)));
    out.u32le(imm);
}
void emit_sub_imm(ByteBuffer& out, Reg32 r, std::uint32_t imm) {
    out.u8(0x81u);
    out.u8(static_cast<std::uint8_t>(0xE8u + reg_code(r)));
    out.u32le(imm);
}
void emit_and_imm(ByteBuffer& out, Reg32 r, std::uint32_t imm) {
    if (r == Reg32::Eax) {
        out.u8(0x25u);
    } else {
        out.u8(0x81u);
        out.u8(static_cast<std::uint8_t>(0xE0u + reg_code(r)));
    }
    out.u32le(imm);
}
void emit_or_reg(ByteBuffer& out, Reg32 dst, Reg32 src) {
    out.raw({0x0Bu,
             static_cast<std::uint8_t>(0xC0u | (reg_code(dst) << 3) |
                                       reg_code(src))});
}
void emit_bswap(ByteBuffer& out, Reg32 r) {
    out.raw({0x0Fu, static_cast<std::uint8_t>(0xC8u + reg_code(r))});
}
void emit_xchg(ByteBuffer& out, Reg32 a, Reg32 b) {
    if (a == Reg32::Eax || b == Reg32::Eax) {
        const Reg32 other = (a == Reg32::Eax) ? b : a;
        out.u8(static_cast<std::uint8_t>(0x90u + reg_code(other)));
    } else {
        out.raw({0x87u,
                 static_cast<std::uint8_t>(0xC0u | (reg_code(b) << 3) |
                                           reg_code(a))});
    }
}
void emit_mov_imm(ByteBuffer& out, Reg32 r, std::uint32_t imm) {
    out.u8(static_cast<std::uint8_t>(0xB8u + reg_code(r)));
    out.u32le(imm);
}
void emit_ret(ByteBuffer& out) { out.u8(0xC3u); }
void emit_adc_imm8(ByteBuffer& out, Reg32 r, std::uint8_t imm8) {
    out.raw({0x83u, static_cast<std::uint8_t>(0xD0u + reg_code(r)), imm8});
}
void emit_sbb_imm(ByteBuffer& out, Reg32 r, std::uint32_t imm) {
    out.u8(0x81u);
    out.u8(static_cast<std::uint8_t>(0xD8u + reg_code(r)));
    out.u32le(imm);
}
void emit_setcc(ByteBuffer& out, std::uint8_t cc, Reg32 r) {
    out.raw({0x0Fu, static_cast<std::uint8_t>(0x90u + (cc & 0x0Fu)),
             static_cast<std::uint8_t>(0xC0u + reg_code(r))});
}
void emit_btr(ByteBuffer& out, Reg32 dst, Reg32 src) {
    out.raw({0x0Fu, 0xB3u,
             static_cast<std::uint8_t>(0xC0u | (reg_code(src) << 3) |
                                       reg_code(dst))});
}
void emit_int_imm8(ByteBuffer& out, std::uint8_t vector) {
    out.raw({0xCDu, vector});
}
void emit_push(ByteBuffer& out, Reg32 r) {
    out.u8(static_cast<std::uint8_t>(0x50u + reg_code(r)));
}
void emit_pop(ByteBuffer& out, Reg32 r) {
    out.u8(static_cast<std::uint8_t>(0x58u + reg_code(r)));
}
void emit_cwde(ByteBuffer& out) { out.u8(0x98u); }
void emit_cdq(ByteBuffer& out) { out.u8(0x99u); }
void emit_lea(ByteBuffer& out, Reg32 dst, Reg32 base, Reg32 index,
              std::uint8_t scale, std::int32_t disp) {
    std::uint8_t sb = 0u;
    switch (scale) {
        case 1u: sb = 0u; break;
        case 2u: sb = 1u; break;
        case 4u: sb = 2u; break;
        case 8u: sb = 3u; break;
        default: sb = 0u; break;
    }
    const std::uint8_t idx = (index == Reg32::Esp) ? 4u : reg_code(index);
    const std::uint8_t sib = static_cast<std::uint8_t>(
        (sb << 6) | (idx << 3) | reg_code(base));
    out.u8(0x8Du);
    out.u8(static_cast<std::uint8_t>(0x80u | (reg_code(dst) << 3) | 0x04u));
    out.u8(sib);
    out.i32le(disp);
}
static std::uint8_t sib_for(Reg32 idx, std::uint8_t scale_bits) {
    return static_cast<std::uint8_t>((scale_bits << 6) |
                                     (reg_code(idx) << 3) | 0x04u);
}
void emit_mem_rol_byte(ByteBuffer& out, Reg32 idx, std::uint32_t neg_disp,
                       std::uint8_t count) {
    out.raw({0xC0u, 0x84u, sib_for(idx, 0u)});
    out.u32le(0u - neg_disp);
    out.u8(count);
}
void emit_mem_neg_dword(ByteBuffer& out, Reg32 idx, std::uint32_t neg_disp) {
    out.raw({0xF6u, 0x9Cu, sib_for(idx, 2u)});
    out.u32le(0u - neg_disp);
}
void emit_mem_neg_word(ByteBuffer& out, Reg32 idx, std::uint32_t neg_disp) {
    out.raw({0x66u, 0xF7u, 0x9Cu, sib_for(idx, 0u)});
    out.u32le(0u - neg_disp);
}
void emit_mem_xchg_dword(ByteBuffer& out, Reg32 idx, std::uint32_t neg_disp,
                         Reg32 src) {
    out.raw({0x87u,
             static_cast<std::uint8_t>(0x80u | (reg_code(src) << 3) | 0x04u),
             sib_for(idx, 1u)});
    out.u32le(0u - neg_disp);
}
void emit_mem_sal_word(ByteBuffer& out, Reg32 idx, std::uint32_t neg_disp,
                       std::uint8_t count) {
    out.raw({0x66u, 0xC1u, 0xB4u, sib_for(idx, 0u)});
    out.u32le(0u - neg_disp);
    out.u8(count);
}
void emit_mem_sub_ax_word(ByteBuffer& out, Reg32 idx, std::uint32_t neg_disp) {
    out.raw({0x66u, 0x2Bu, 0x84u, sib_for(idx, 0u)});
    out.u32le(0u - neg_disp);
}
void emit_junk_burst(ByteBuffer& out, BuildRng& rng, unsigned count) {
    static const Reg32 kRegs[6] = {Reg32::Eax, Reg32::Ecx, Reg32::Edx,
                                   Reg32::Ebx, Reg32::Esi, Reg32::Edi};
    static const Shift kShifts[6] = {Shift::Rol, Shift::Ror, Shift::Shl,
                                     Shift::Shr, Shift::Sal, Shift::Sar};
    for (unsigned i = 0u; i < count; ++i) {
        const std::uint32_t pick = rng.range(11u);
        const Reg32 r = kRegs[rng.range(6u)];
        switch (pick) {
            case 0u: emit_inc(out, r); break;
            case 1u: emit_dec(out, r); break;
            case 2u: emit_shift_imm(out, r, kShifts[rng.range(6u)],
                                    static_cast<std::uint8_t>(rng.byte() & 31u));
                     break;
            case 3u: emit_shift_cl(out, r, kShifts[rng.range(6u)]); break;
            case 4u: emit_xor_imm(out, r, rng.imm32()); break;
            case 5u: emit_xor_reg(out, r, kRegs[rng.range(6u)]); break;
            case 6u: emit_not(out, r); break;
            case 7u: emit_neg(out, r); break;
            case 8u: emit_bswap(out, r); break;
            case 9u: emit_mem_rol_byte(out, Reg32::Ecx, rng.imm32(), rng.byte());
                     break;
            default:
                     emit_mem_neg_dword(out, Reg32::Edx, rng.imm32());
                     break;
        }
    }
}
LeaExpr decode_lea(const std::uint8_t* code, std::size_t n) noexcept {
    LeaExpr r{false, Reg32::Eax, Reg32::Eax, Reg32::Eax, 1u, 0};
    if (n < 7u || code == nullptr || code[0] != 0x8Du) return r;
    const std::uint8_t modrm = code[1];
    if ((modrm & 0xC7u) != 0x84u) return r;
    const std::uint8_t sib = code[2];
    const std::uint8_t ss = static_cast<std::uint8_t>(sib >> 6);
    std::uint8_t scale = 1u;
    switch (ss) {
        case 0u: scale = 1u; break;
        case 1u: scale = 2u; break;
        case 2u: scale = 4u; break;
        case 3u: scale = 8u; break;
        default: break;
    }
    r.dst = static_cast<Reg32>((modrm >> 3) & 7u);
    r.index = static_cast<Reg32>((sib >> 3) & 7u);
    r.base = static_cast<Reg32>(sib & 7u);
    r.scale = scale;
    r.disp = static_cast<std::int32_t>(load32le(code + 3));
    r.ok = true;
    return r;
}
UnfoldResult unfold_mov_lea(const std::uint8_t* code, std::size_t n) noexcept {
    UnfoldResult r{false, Reg32::Eax, 0, 0u};
    if (n < 12u || code == nullptr) return r;
    if ((code[0] & 0xF8u) != 0xB8u) return r;
    const Reg32 mreg = static_cast<Reg32>(code[0] & 7u);
    const std::uint32_t imm = load32le(code + 1);
    const LeaExpr e = decode_lea(code + 5, n - 5u);
    if (!e.ok) return r;
    if (e.scale != 1u) return r;
    const bool form_a = (e.base == mreg && e.index == e.dst);
    const bool form_b = (e.base == e.dst && e.index == mreg);
    if (!form_a && !form_b) return r;
    const std::int64_t net = static_cast<std::int64_t>(imm) +
                             static_cast<std::int64_t>(e.disp);
    if (net < -2147483647LL || net > 2147483647LL) return r;
    r.ok = true;
    r.reg = e.dst;
    r.delta = static_cast<std::int32_t>(net);
    r.imm = imm;
    return r;
}
void emit_opaque_jcc(ByteBuffer& out, Reg32 r, Predicate p, std::int32_t rel32) {
    const std::uint8_t rc = reg_code(r);
    switch (p) {
        case Predicate::Zero:         out.raw({0x33u,
                                              static_cast<std::uint8_t>(0xC0u | rc)});
                                      out.raw({0x0Fu, 0x84u}); break;
        case Predicate::NonZero:      out.raw({0x09u,
                                              static_cast<std::uint8_t>(0xC0u | rc)});
                                      out.raw({0x0Fu, 0x85u}); break;
        case Predicate::CarryClear:   out.raw({0x21u,
                                              static_cast<std::uint8_t>(0xC0u | rc)});
                                      out.raw({0x0Fu, 0x83u}); break;
        case Predicate::OverflowClear:out.raw({0x85u,
                                              static_cast<std::uint8_t>(0xC0u | rc)});
                                      out.raw({0x0Fu, 0x81u}); break;
        default: break;
    }
    out.i32le(rel32);
}
OpaqueInfo is_opaque_jcc(const std::uint8_t* code, std::size_t n) noexcept {
    OpaqueInfo r{false, Predicate::Zero, 0u};
    if (n < 8u || code == nullptr) return r;
    if ((code[1] & 0xC0u) != 0xC0u) return r;
    const std::uint8_t reg_field = static_cast<std::uint8_t>((code[1] >> 3) & 7u);
    const std::uint8_t rm = static_cast<std::uint8_t>(code[1] & 7u);
    if (reg_field != rm) return r;
    if (code[2] != 0x0Fu) return r;
    Predicate p = Predicate::Zero;
    switch (code[0]) {
        case 0x33u: p = Predicate::Zero; break;
        case 0x09u: p = Predicate::NonZero; break;
        case 0x21u: p = Predicate::CarryClear; break;
        case 0x85u: p = Predicate::OverflowClear; break;
        default: return r;
    }
    r.ok = true;
    r.pred = p;
    r.cc = code[3];
    return r;
}
void emit_dispatch_stub(ByteBuffer& out, std::uint32_t addend) {
    out.raw({0x87u, 0x4Cu, 0x24u, 0x04u});
    out.u8(0x81u);
    out.u8(0xC1u);
    out.u32le(addend);
    out.raw({0xFFu, 0xE1u});
}
void emit_trampoline(ByteBuffer& out, std::int32_t rel32) {
    out.u8(0xE9u);
    out.i32le(rel32);
}
void emit_indirect_jmp(ByteBuffer& out, Reg32 r) {
    out.raw({0xFFu, static_cast<std::uint8_t>(0xE0u + reg_code(r))});
}
std::vector<std::uint8_t> flatten_cfg(const std::vector<FlatBlock>& blocks) {
    ByteBuffer out;
    constexpr std::uint32_t kBase = seed::kDispatchAddend;
    constexpr std::uint32_t kStride = 0x20u;
    constexpr std::uint32_t kExit = 0xFFFFFFFFu;
    for (const FlatBlock& b : blocks) {
        out.append(b.code);
        if (b.next == kExit) {
            emit_indirect_jmp(out, Reg32::Ecx);
        } else {
            emit_dispatch_stub(out, kBase + b.next * kStride);
        }
    }
    return out.data();
}
void self_mod_xor_decode(std::uint8_t* data, std::size_t n,
                         std::uint8_t key) noexcept {
    if (data == nullptr) return;
    for (std::size_t i = 0u; i < n; ++i) {
        data[i] = static_cast<std::uint8_t>(data[i] ^ key);
    }
}
bool is_self_mod_write(const std::uint8_t* code, std::size_t n) noexcept {
    if (code == nullptr || n < 2u) return false;
    std::size_t i = 0u;
    while (i < n && (code[i] == 0x66u || code[i] == 0x67u ||
                     code[i] == 0xF2u || code[i] == 0xF3u)) ++i;
    if (i + 1u >= n) return false;
    const std::uint8_t op = code[i];
    const std::uint8_t modrm = code[i + 1u];
    const bool rmw_reg = (op == 0x00u || op == 0x01u || op == 0x08u ||
                          op == 0x09u || op == 0x18u || op == 0x19u ||
                          op == 0x20u || op == 0x21u || op == 0x28u ||
                          op == 0x29u || op == 0x30u || op == 0x31u ||
                          op == 0x86u || op == 0x87u);
    const bool rmw_group = (op == 0x80u || op == 0x81u || op == 0x82u ||
                            op == 0x83u || op == 0xC0u || op == 0xC1u ||
                            op == 0xD0u || op == 0xD1u || op == 0xD2u ||
                            op == 0xD3u || op == 0xF6u || op == 0xF7u ||
                            op == 0xFEu || op == 0xFFu);
    if (!rmw_reg && !rmw_group) return false;
    return (modrm & 0xC0u) != 0xC0u;
}
void emit_self_mod_decoder(ByteBuffer& out, std::uint8_t key,
                           std::uint32_t length, std::uint32_t body_offset) {
    out.raw({0xE8u, 0x00u, 0x00u, 0x00u, 0x00u});
    out.u8(0x5Eu);
    out.raw({0x81u, 0xC6u});
    out.u32le(body_offset);
    out.u8(0xB9u);
    out.u32le(length);
    out.raw({0x80u, 0x36u, key});
    out.u8(0x46u);
    out.u8(0x49u);
    out.raw({0x75u, 0xF9u});
}
std::vector<std::uint8_t> mutate_function(const std::vector<std::uint8_t>& body,
                                          std::uint32_t seed) {
    BuildRng rng(seed);
    KeyStream key(seed ^ 0xA5A5A5A5u);
    const std::uint8_t modkey = static_cast<std::uint8_t>(key.key() & 0xFFu);
    std::vector<std::uint8_t> encoded(body.size());
    for (std::size_t i = 0u; i < body.size(); ++i) {
        encoded[i] = static_cast<std::uint8_t>(body[i] ^ modkey);
    }
    ByteBuffer out;
    emit_self_mod_decoder(out, modkey, static_cast<std::uint32_t>(encoded.size()), 0u);
    emit_junk_burst(out, rng, 6u);
    emit_opaque_jcc(out, Reg32::Eax, Predicate::OverflowClear, 2);
    emit_junk_burst(out, rng, 3u);
    emit_dispatch_stub(out, seed::kDispatchAddend + (seed & 0xFFu));
    out.append(encoded);
    return out.data();
}
}
}
