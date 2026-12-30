#pragma once
#include <cstdint>
#include "handlers/contexts/devirt_context_forwarder.hpp"
namespace devirt {
namespace h34a9cf {
constexpr std::uint32_t kDecodeConstant = 0xB209F612u;
constexpr std::uint32_t kTailAddend = 0xF5245730u;
constexpr std::uint32_t kTailXor    = 0x6936B785u;
constexpr std::uint32_t kByteAdd    = 0x96u;
constexpr std::uint32_t kEaxTerminal= 0x00000023u;
constexpr std::uint32_t kEcxTerminal= 0x0000002Du;
constexpr std::uint32_t kEdxTerminal= 0x152C1B2Du;
constexpr std::uint32_t kEntryEax = 0x09879266u;
std::uint32_t decode(std::uint32_t operand, std::uint32_t key) noexcept;
void run(devirt::vmctx::FullVmContext& ctx) noexcept;
}
}
