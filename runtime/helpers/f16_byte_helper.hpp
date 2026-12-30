#pragma once
#include "devirt/vm_context_full.hpp"
#include <cstdint>
namespace devirt {
namespace native {
struct F16StepIn {
    std::uint32_t eax, ebx, ecx, edx, esi, edi, ebp, esp, eflags;
    std::uint8_t  m0, m1, m2;
    bool          first_pass;
    bool          terminal_pass;
};
struct F16StepOut {
    std::uint32_t eax, ebx, ecx, edx, esi, edi, ebp, eflags;
    std::uint8_t  bl;
    std::uint8_t  d;
};
std::uint8_t f16_rol8(std::uint8_t x, unsigned n) noexcept;
std::uint8_t f16_ror8(std::uint8_t x, unsigned n) noexcept;
F16StepOut f16_byte_step(const F16StepIn& in) noexcept;
void vm_f16_byte_helper(devirt::vmctx::FullVmContext& ctx);
inline constexpr std::uint32_t kF16MaxPasses = 4096u;
}
}
