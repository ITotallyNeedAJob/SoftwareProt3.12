#include "tails/tail_pair_424e30a_4370583.hpp"
namespace g213 {
namespace {
uint32_t sar32(uint32_t v, unsigned n) {
    n &= 31u;
    return static_cast<uint32_t>(static_cast<int32_t>(v) >> n);
}
uint32_t add32(uint32_t a, uint32_t b) { return a + b; }
uint32_t mul_add32(uint32_t a, uint32_t b, uint32_t c) { return a * b + c; }
}
bool Mem32::add_window(uint32_t base, const uint8_t* data, std::size_t len) {
    if (!data || !len) return false;
    Win w;
    w.base = base;
    w.bytes.assign(data, data + len);
    wins_.push_back(w);
    return true;
}
uint8_t* Mem32::find(uint32_t addr, std::size_t need) {
    for (auto& w : wins_) {
        if (addr < w.base) continue;
        std::size_t off = static_cast<std::size_t>(addr - w.base);
        if (off <= w.bytes.size() && need <= w.bytes.size() - off)
            return w.bytes.data() + off;
    }
    return nullptr;
}
const uint8_t* Mem32::find(uint32_t addr, std::size_t need) const {
    for (const auto& w : wins_) {
        if (addr < w.base) continue;
        std::size_t off = static_cast<std::size_t>(addr - w.base);
        if (off <= w.bytes.size() && need <= w.bytes.size() - off)
            return w.bytes.data() + off;
    }
    return nullptr;
}
bool Mem32::read8(uint32_t a, uint8_t& o) const  { const uint8_t* p = find(a,1); if (!p) return false; o = p[0]; return true; }
bool Mem32::read16(uint32_t a, uint16_t& o) const { const uint8_t* p = find(a,2); if (!p) return false; o = static_cast<uint16_t>(p[0] | (p[1]<<8)); return true; }
bool Mem32::read32(uint32_t a, uint32_t& o) const { const uint8_t* p = find(a,4); if (!p) return false; o = static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1])<<8) | (static_cast<uint32_t>(p[2])<<16) | (static_cast<uint32_t>(p[3])<<24); return true; }
bool Mem32::write8(uint32_t a, uint8_t v)  { uint8_t* p = find(a,1); if (!p) return false; p[0] = v; return true; }
bool Mem32::write16(uint32_t a, uint16_t v){ uint8_t* p = find(a,2); if (!p) return false; p[0] = static_cast<uint8_t>(v); p[1] = static_cast<uint8_t>(v>>8); return true; }
bool Mem32::write32(uint32_t a, uint32_t v){ uint8_t* p = find(a,4); if (!p) return false; for (int i=0;i<4;++i) p[i] = static_cast<uint8_t>(v>>(8*i)); return true; }
bool helper_tail_424e30a(Regs r, Mem32& mem, Regs& out, TailCheckpoints& cp) {
    TailCheckpoints c{};
    r.ebx ^= r.edx;
    r.esp = add32(r.esp, 0xfffffffcu);
    if (!mem.write32(r.esp, r.ecx)) return false;
    if (!mem.write32(add32(add32(r.esp, r.eax), 0x839ab4b5u), 0x4027be09u)) return false;
    r.ecx = sar32(r.ecx, 0x37u);
    r.ebp = add32(r.ebp, r.edx);
    r.eax = static_cast<uint32_t>(static_cast<int16_t>(static_cast<uint16_t>(r.eax)));
    r.edx = mul_add32(r.ecx, 2u, 0x1698c4b9u);
    c.ebp_at_325 = r.ebp;
    c.eax_at_325 = r.eax;
    c.ecx_at_325 = r.ecx;
    c.edx_at_325 = r.edx;
    c.esp_at_325 = r.esp;
    if (!mem.read32(add32(add32(r.esi, r.eax), 0xffffb4b5u), r.edx)) return false;
    r.ecx = (r.ecx & 0xffff0000u) | ((r.ecx - 1u) & 0xffffu);
    r.esp = add32(r.esp, 0xfffffffcu);
    if (!mem.write32(r.esp, r.eax)) return false;
    r.eax = static_cast<uint32_t>(static_cast<int16_t>(static_cast<uint16_t>(r.eax)));
    uint16_t word{};
    if (!mem.read16(add32(add32(r.edx, r.eax), 0xffffb4b1u), word)) return false;
    c.word_at_331 = word;
    c.ecx_at_331 = r.ecx;
    c.edx_at_331 = r.edx;
    c.esp_at_331 = r.esp;
    c.word_store_addr = add32(add32(r.esi, r.eax * 8u), 0xfffda58eu);
    if (!mem.write16(c.word_store_addr, word)) return false;
    c.word_store_value = word;
    r.ecx = r.eax & 0xffu;
    uint32_t sar_addr = add32(add32(r.esp, r.eax * 2u), 0xffff6970u);
    uint8_t b{};
    if (!mem.read8(sar_addr, b)) return false;
    uint8_t sb = static_cast<uint8_t>(static_cast<int8_t>(b) >> 1);
    if (!mem.write8(sar_addr, sb)) return false;
    r.esi = add32(add32(r.eax, r.esi), 0xffffb4b7u);
    r.edx = add32(r.eax, 0xa4b2088au);
    if (!mem.write32(add32(add32(r.esp, r.eax * 4u), 0xfffed2c4u), r.ebp)) return false;
    c.ret_target = r.ebp;
    r.esp = add32(r.esp, 0x10u);
    out = r;
    cp = c;
    return true;
}
bool sibling_core_4370583(Regs r, Mem32& mem, Regs& out, SiblingEffects& e) {
    SiblingEffects x{};
    r.eax = 0x89bbe03bu;
    r.ecx = mul_add32(r.eax, 2u, 0x658c4a0fu);
    if (!mem.read32(add32(r.esi, add32(r.ecx, 0x86fbf57bu)), r.edx)) return false;
    x.loaded_value = r.edx;
    if (!mem.read8(add32(r.esi, 4u), x.shift_count)) return false;
    r.ecx = (r.ecx & 0xffffff00u) | x.shift_count;
    x.shift_result = r.edx >> (x.shift_count & 31u);
    r.edx = x.shift_result;
    x.store_addr = add32(r.esi, 2u);
    if (!mem.write32(x.store_addr, r.edx)) return false;
    x.store_value = r.edx;
    x.eax_after = r.eax;
    out = r;
    e = x;
    return true;
}
}
