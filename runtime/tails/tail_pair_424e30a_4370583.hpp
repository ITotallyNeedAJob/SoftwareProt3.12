#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>
namespace g213 {
struct Regs {
    uint32_t eax, ebx, ecx, edx, esi, edi, ebp, esp, eflags;
};
class Mem32 {
public:
    bool add_window(uint32_t base, const uint8_t* data, std::size_t len);
    bool read8(uint32_t addr, uint8_t& out) const;
    bool read16(uint32_t addr, uint16_t& out) const;
    bool read32(uint32_t addr, uint32_t& out) const;
    bool write8(uint32_t addr, uint8_t val);
    bool write16(uint32_t addr, uint16_t val);
    bool write32(uint32_t addr, uint32_t val);
    std::size_t window_count() const { return wins_.size(); }
private:
    struct Win { uint32_t base; std::vector<uint8_t> bytes; };
    std::vector<Win> wins_;
    uint8_t* find(uint32_t addr, std::size_t need);
    const uint8_t* find(uint32_t addr, std::size_t need) const;
};
struct TailCheckpoints {
    uint32_t eax_at_325, ecx_at_325, edx_at_325, ebp_at_325, esp_at_325;
    uint32_t ecx_at_331, edx_at_331, esp_at_331;
    uint16_t word_at_331;
    uint32_t word_store_addr;
    uint16_t word_store_value;
    uint32_t ret_target;
};
bool helper_tail_424e30a(Regs regs, Mem32& mem,
                         Regs& out_regs, TailCheckpoints& out_cp);
struct SiblingEffects {
    uint32_t loaded_value;
    uint8_t  shift_count;
    uint32_t shift_result;
    uint32_t store_addr;
    uint32_t store_value;
    uint32_t eax_after;
};
bool sibling_core_4370583(Regs regs, Mem32& mem,
                          Regs& out_regs, SiblingEffects& out_eff);
}
