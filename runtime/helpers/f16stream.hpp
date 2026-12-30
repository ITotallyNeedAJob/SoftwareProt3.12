#pragma once
#if defined(__has_include) && __has_include("devirt/vm_context_full.hpp")
#include "devirt/vm_context_full.hpp"
#else
#include "devirt/vm_context_full.hpp"
#endif
#include <cstdint>
namespace devirt {
namespace native {
using X86Context = devirt::vmctx::FullVmContext;
inline constexpr std::uint32_t kF16StreamTerminalRva = 0x055FB655u;
inline constexpr std::uint32_t kF16StreamCallerEcx = 0xE67723B6u;
inline constexpr std::uint32_t kF16StreamCallerEdx = 0x00022AE9u;
std::uint32_t f16_stream_mutate(std::uint32_t eax_in, std::uint32_t ebx_in) noexcept;
void vm_f16_stream_helper(X86Context& ctx) noexcept;
}
}
