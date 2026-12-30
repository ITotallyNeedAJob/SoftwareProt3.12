#pragma once
#include <cstdint>
#include "handlers/contexts/devirt_context_forwarder.hpp"
namespace devirt {
namespace handlers {
struct H2F851BResult {
    bool         ok{false};
    std::uint32_t operand{0u};
    std::uint32_t decoded{0u};
    std::uint32_t key{0u};
    std::uint32_t stack_write{0u};
    std::uint32_t flags{0u};
    std::uint32_t hijacked_eax{0u};
    std::uint32_t hijacked_ecx{0u};
    std::uint32_t esp_after{0u};
};
H2F851BResult handle_0x042F851B(vmctx::FullVmContext& ctx);
}
}
