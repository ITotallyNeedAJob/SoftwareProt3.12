#pragma once
#include "devirt/types.hpp"
#include <optional>
#include "devirt/vm_context_full.hpp"
namespace devirt::native {
void func_a(vmctx::FullVmContext& ctx);
void func_a(X86Context& ctx);
namespace detail {
std::uint8_t ror8(std::uint8_t v, unsigned n) noexcept;
std::uint32_t rol32(std::uint32_t v, unsigned n) noexcept;
std::optional<std::uint8_t> image_byte_at(std::uint32_t addr);
}
}
