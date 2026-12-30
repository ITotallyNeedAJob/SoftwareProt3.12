#pragma once
#include "handlers/contexts/devirt_context_forwarder.hpp"
#include <cstdint>
namespace devirt {
namespace g212 {
using u8  = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
inline constexpr u32 kTailRva      = 0x042928E2u;
inline constexpr u32 kDispatchRva  = 0x0435FEEDu;
inline constexpr u32 kObservedSteps = 159u;
bool execute_tail_042928E2(vmctx::FullVmContext& ctx);
using StepHook = void (*)(unsigned step, const vmctx::FullVmContext& ctx, void* user);
void set_step_hook(StepHook hook, void* user) noexcept;
}
}
