#pragma once
#include <cstdint>
#include "handlers/contexts/handler_04390720_context.hpp"
namespace devirt {
namespace w206 {
struct HandlerOutcome {
    std::uint32_t decoded_byte{0u};
    std::uint32_t loop_iterations{0u};
    std::uint32_t stack_pushes{0u};
    std::uint32_t last_pushed{0u};
    std::uint32_t decoded_dword{0u};
    std::uint32_t next_handler_va{0u};
};
void execute_handler_04390720(devirt::vmctx::FullVmContext& ctx,
                              HandlerOutcome* outcome = nullptr);
}
}
