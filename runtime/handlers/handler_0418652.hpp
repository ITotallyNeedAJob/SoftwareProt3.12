#pragma once
#include "handlers/contexts/devirt_context_forwarder.hpp"
#include <cstdint>
namespace devirt {
namespace w212 {
std::uint8_t decode8(std::uint8_t raw, std::uint8_t key) noexcept;
bool execute_fetch(vmctx::FullVmContext& ctx, std::uint8_t& opcode);
}
}
