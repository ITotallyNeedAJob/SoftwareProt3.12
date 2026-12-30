#pragma once
#include "handlers/contexts/handler_0450fd74_context.hpp"
#include <cstdint>
namespace devirt {
namespace vmctx {
inline constexpr std::uint32_t kH450Fd74EaxConst = 0x2B99E784u;
inline constexpr std::uint32_t kH450Fd74TailRva  = 0x03344CA8u;
bool h450fd74(FullVmContext& ctx);
}
}
