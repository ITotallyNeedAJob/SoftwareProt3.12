#include "protected_pe.hpp"
#include <cstring>
namespace s19 {
namespace {
constexpr r008::u32 kTextRva = 0x1000u;
constexpr r008::u32 kVmp0Rva = 0x2000u;
constexpr r008::u32 kFileAlign = 0x200u;
constexpr r008::u32 kSectionAlign = 0x1000u;
constexpr r008::u32 kImageBase = 0x00400000u;
r008::u32 align(r008::u32 v, r008::u32 a) { return (v + a - 1u) & ~(a - 1u); }
void put16(r008::u8* p, r008::u16 v) { p[0] = static_cast<r008::u8>(v); p[1] = static_cast<r008::u8>(v >> 8u); }
void put32(r008::u8* p, r008::u32 v) { for (r008::u32 i = 0u; i < 4u; ++i) p[i] = static_cast<r008::u8>(v >> (8u * i)); }
void section(r008::u8* p, const char* name, r008::u32 vsize, r008::u32 va, r008::u32 rawsize, r008::u32 rawptr, r008::u32 flags) {
    for (r008::u32 i = 0u; i < 8u; ++i) p[i] = 0u;
    for (r008::u32 i = 0u; name[i] != '\0' && i < 7u; ++i) p[i] = static_cast<r008::u8>(name[i]);
    put32(p + 8u, vsize);
    put32(p + 12u, va);
    put32(p + 16u, rawsize);
    put32(p + 20u, rawptr);
    put32(p + 36u, flags);
}
}
bool build_protected_pe(const r008::CompileResult& result, std::vector<r008::u8>& out) {
    const r008::u32 stub_raw = align(static_cast<r008::u32>(result.stub_pool.size()), kFileAlign);
    const r008::u32 bc_raw = align(static_cast<r008::u32>(result.encrypted.size()), kFileAlign);
    const r008::u32 stub_va_size = align(static_cast<r008::u32>(result.stub_pool.size()), kSectionAlign);
    const r008::u32 bc_va_size = align(static_cast<r008::u32>(result.encrypted.size()), kSectionAlign);
    const r008::u32 vmp1_va = kVmp0Rva + (stub_va_size ? stub_va_size : kSectionAlign);
    const r008::u32 size_image = align(vmp1_va + (bc_va_size ? bc_va_size : kSectionAlign), kSectionAlign);
    const r008::u32 stub_ptr = 0x400u;
    const r008::u32 bc_ptr = stub_ptr + stub_raw;
    const r008::u32 total = bc_ptr + bc_raw;
    out.assign(total, 0u);
    r008::u8* p = out.data();
    p[0] = static_cast<r008::u8>('M');
    p[1] = static_cast<r008::u8>('Z');
    put32(p + 0x3Cu, 0x80u);
    r008::u8* pe = p + 0x80u;
    pe[0] = static_cast<r008::u8>('P');
    pe[1] = static_cast<r008::u8>('E');
    put16(pe + 4u, 0x014Cu);
    put16(pe + 6u, 3u);
    put16(pe + 20u, 0x00E0u);
    put16(pe + 22u, 0x0102u);
    r008::u8* opt = pe + 24u;
    put16(opt, 0x010Bu);
    put32(opt + 4u, stub_raw);
    put32(opt + 8u, bc_raw);
    put32(opt + 16u, kTextRva);
    put32(opt + 20u, kTextRva);
    put32(opt + 24u, kVmp0Rva);
    put32(opt + 28u, kImageBase);
    put32(opt + 32u, kSectionAlign);
    put32(opt + 36u, kFileAlign);
    put16(opt + 40u, 4u);
    put16(opt + 48u, 2u);
    put32(opt + 56u, size_image);
    put32(opt + 60u, 0x200u);
    put16(opt + 68u, 3u);
    put32(opt + 72u, 0x00100000u);
    put32(opt + 76u, 0x00001000u);
    put32(opt + 80u, 0x00100000u);
    put32(opt + 84u, 0x00001000u);
    put32(opt + 92u, 16u);
    r008::u8* sec = opt + 224u;
    section(sec, ".text", 5u, kTextRva, kFileAlign, kFileAlign, 0x60000020u);
    section(sec + 40u, ".vmp0", static_cast<r008::u32>(result.stub_pool.size()), kVmp0Rva, stub_raw, stub_ptr, 0x60000020u);
    section(sec + 80u, ".vmp1", static_cast<r008::u32>(result.encrypted.size()), vmp1_va, bc_raw, bc_ptr, 0x40000040u);
    p[kFileAlign] = 0xE9u;
    const r008::i64 rel = static_cast<r008::i64>(kVmp0Rva) - static_cast<r008::i64>(kTextRva + 5u);
    put32(p + kFileAlign + 1u, static_cast<r008::u32>(static_cast<r008::i32>(rel)));
    if (!result.stub_pool.empty()) std::memcpy(p + stub_ptr, result.stub_pool.data(), result.stub_pool.size());
    if (!result.encrypted.empty()) std::memcpy(p + bc_ptr, result.encrypted.data(), result.encrypted.size());
    return true;
}
bool validate_protected_pe(const std::vector<r008::u8>& pe, r008::u32& vmp0_size, r008::u32& vmp1_size, r008::u32& entry_rva) {
    vmp0_size = 0u;
    vmp1_size = 0u;
    entry_rva = 0u;
    if (pe.size() < 0x400u) return false;
    if (pe[0] != static_cast<r008::u8>('M') || pe[1] != static_cast<r008::u8>('Z')) return false;
    const r008::u32 e = static_cast<r008::u32>(pe[0x3Cu]) | (static_cast<r008::u32>(pe[0x3Du]) << 8u);
    if (e + 248u > pe.size()) return false;
    const r008::u8* base = pe.data() + e;
    if (base[0] != static_cast<r008::u8>('P') || base[1] != static_cast<r008::u8>('E')) return false;
    const r008::u16 nsec = static_cast<r008::u16>(base[6u] | (static_cast<r008::u16>(base[7u]) << 8u));
    const r008::u16 opts = static_cast<r008::u16>(base[20u] | (static_cast<r008::u16>(base[21u]) << 8u));
    if (nsec != 3u || opts < 224u) return false;
    const r008::u8* opt = base + 24u;
    for (r008::u32 i = 0u; i < 4u; ++i) entry_rva |= static_cast<r008::u32>(opt[16u + i]) << (8u * i);
    const r008::u8* sec = opt + opts;
    bool have0 = false;
    bool have1 = false;
    for (r008::u32 i = 0u; i < nsec; ++i) {
        const r008::u8* s = sec + 40u * i;
        if (s + 40u > pe.data() + pe.size()) return false;
        if (std::memcmp(s, ".vmp0", 5u) == 0) {
            for (r008::u32 k = 0u; k < 4u; ++k) vmp0_size |= static_cast<r008::u32>(s[8u + k]) << (8u * k);
            have0 = true;
        }
        if (std::memcmp(s, ".vmp1", 5u) == 0) {
            for (r008::u32 k = 0u; k < 4u; ++k) vmp1_size |= static_cast<r008::u32>(s[8u + k]) << (8u * k);
            have1 = true;
        }
    }
    return have0 && have1 && entry_rva != 0u;
}
}
