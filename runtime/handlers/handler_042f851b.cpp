#include "handlers/handler_042f851b.hpp"
#include "handlers/contexts/devirt_context_forwarder.hpp"
#include <cstdint>
namespace devirt {
namespace handlers {
namespace {
constexpr std::uint32_t kMovImmediate = 0xA8AF9C24u;
constexpr unsigned      kSalCount      = 0x21u;
constexpr std::uint32_t kSalMask       = 31u;
bool even_parity(std::uint32_t value) noexcept {
    std::uint32_t byte = value & 0xFFu;
    unsigned ones = 0u;
    while (byte != 0u) {
        ones += byte & 1u;
        byte >>= 1u;
    }
    return (ones & 1u) == 0u;
}
}
H2F851BResult handle_0x042F851B(vmctx::FullVmContext& ctx) {
    H2F851BResult out{};
    ctx.clear_error();
    const unsigned count = kSalCount & kSalMask;
    const std::uint16_t high = static_cast<std::uint16_t>(kMovImmediate >> 16u);
    const std::uint16_t shifted = static_cast<std::uint16_t>(high << count);
    const std::uint32_t hijack =
        (kMovImmediate & 0xFFFFu) | (static_cast<std::uint32_t>(shifted) << 16u);
    const std::uint32_t new_edi = ctx.edi - 4u;
    const std::uint32_t operand = ctx.read_u32(new_edi);
    if (ctx.last_error != vmctx::VmStatus::Ok) {
        return out;
    }
    const std::uint32_t decoded = operand ^ ctx.ebx;
    const std::uint32_t ret_slot = ctx.esp - 4u;
    if (!ctx.write_u32(ret_slot, hijack)) {
        return out;
    }
    ctx.edi = new_edi;
    ctx.edx = decoded;
    ctx.ecx = hijack;
    ctx.eax = hijack;
    ctx.set_flag(vmctx::Flag::CF, false);
    ctx.set_flag(vmctx::Flag::OF, false);
    ctx.set_flag(vmctx::Flag::AF, false);
    ctx.set_flag(vmctx::Flag::ZF, decoded == 0u);
    ctx.set_flag(vmctx::Flag::SF, (decoded & 0x80000000u) != 0u);
    ctx.set_flag(vmctx::Flag::PF, even_parity(decoded));
    out.ok = true;
    out.operand = operand;
    out.decoded = decoded;
    out.key = ctx.ebx;
    out.stack_write = hijack;
    out.flags = ctx.eflags;
    out.hijacked_eax = ctx.eax;
    out.hijacked_ecx = ctx.ecx;
    out.esp_after = ctx.esp;
    return out;
}
}
}
