#pragma once
#include "handlers/contexts/handler_04284b13_context.hpp"
#include <cstdint>
namespace devirt {
namespace vmctx {
std::uint32_t ebp_pop_bswap(FullVmContext& ctx) noexcept;
inline std::uint32_t h284b13(FullVmContext& ctx) noexcept {
    return ebp_pop_bswap(ctx);
}
inline constexpr std::uint32_t kH01Rva          = 0x04284B13u;
inline constexpr std::uint32_t kH01DispatchRva  = 0x0435FEEDu;
inline constexpr std::uint32_t kH01DecodedD     = 0x0010BC0Du;
inline constexpr std::uint32_t kH01XorConst     = 0x3FA25D8Bu;
inline constexpr std::uint32_t kH01HelperSub    = 0x29BD5611u;
}
}
