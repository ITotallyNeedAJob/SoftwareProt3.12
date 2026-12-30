#pragma once
#include "handlers/contexts/devirt_context_forwarder.hpp"
#include <cstdint>
namespace devirt {
namespace w207 {
std::uint32_t decode_d(std::uint32_t operand, std::uint32_t key) noexcept;
std::uint32_t h2f1ab0_branch(devirt::vmctx::FullVmContext& ctx);
}
}
