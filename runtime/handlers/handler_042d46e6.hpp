#pragma once
#include "handlers/contexts/devirt_context_forwarder.hpp"
#include <cstdint>
namespace devirt {
namespace h2d46e6 {
struct HandlerResult {
    std::uint32_t next_handler_va{0u};
    bool ok{true};
    const char* error{"ok"};
};
HandlerResult handler_042d46e6(vmctx::FullVmContext& ctx);
std::uint32_t decode_ror2_fragment(std::uint32_t operand, std::uint32_t& key);
}
}
