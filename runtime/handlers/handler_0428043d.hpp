#pragma once
#include <cstdint>
#include "handlers/contexts/devirt_context_forwarder.hpp"
namespace devirt::vm {
std::uint32_t operand_fetch_0428043d(
    devirt::vmctx::FullVmContext& ctx);
}
