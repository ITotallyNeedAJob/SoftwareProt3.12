#pragma once
#include "handlers/contexts/devirt_context_forwarder.hpp"
#include <cstdint>
namespace w205_h2299a3 {
using Context = devirt::vmctx::FullVmContext;
inline constexpr std::uint32_t kSbbImmediate = 0xA19C2B9Au;
inline constexpr unsigned kRotate = 3u;
inline constexpr std::uint16_t kStackWord = 0x4697u;
inline constexpr std::uint32_t kStagedDword = 0x00469701u;
inline constexpr std::uint32_t kPairDisp = 0x008D2E02u;
inline constexpr std::uint32_t kQuadDisp = 0x011A5C00u;
std::uint32_t rol32(std::uint32_t v, unsigned n) noexcept;
std::uint32_t ror32(std::uint32_t v, unsigned n) noexcept;
std::uint32_t bswap32(std::uint32_t v) noexcept;
std::uint32_t decode_operand(std::uint32_t raw, std::uint32_t key) noexcept;
std::uint32_t tail_delta(std::uint32_t d) noexcept;
inline constexpr std::uint32_t kInvariantOperandXorKey = 0x9BF2A074u;
inline constexpr std::uint32_t kInvariantDecodedOperand = 0xDF9503A4u;
inline constexpr std::uint32_t kKeyDelta = 0xFFE440B8u;
void handler_h2299a3(Context& ctx);
}
