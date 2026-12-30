#include "handlers/handler_0428043d.hpp"
#include <cstdint>
namespace devirt::vm {
namespace {
using devirt::vmctx::FullVmContext;
using devirt::vmctx::VmStatus;
std::uint8_t ror8(std::uint8_t v, unsigned n) noexcept {
    n &= 7u;
    return static_cast<std::uint8_t>((v >> n) | (v << ((8u - n) & 7u)));
}
std::uint8_t rol8(std::uint8_t v, unsigned n) noexcept {
    n &= 7u;
    return static_cast<std::uint8_t>((v << n) | (v >> ((8u - n) & 7u)));
}
}
std::uint32_t operand_fetch_0428043d(FullVmContext& ctx) {
    const std::uint32_t operand_addr = ctx.edi - 1u;
    const std::uint8_t raw = ctx.read_u8(operand_addr);
    if (ctx.last_error != VmStatus::Ok) {
        return 0u;
    }
    ctx.edi = operand_addr;
    std::uint8_t d = static_cast<std::uint8_t>(
        raw ^ static_cast<std::uint8_t>(ctx.ebx));
    d = ror8(d, 1u);
    d = static_cast<std::uint8_t>(~d);
    d = static_cast<std::uint8_t>(d + 0x97u);
    d = rol8(d, 1u);
    ctx.ebx ^= static_cast<std::uint32_t>(d);
    return static_cast<std::uint32_t>(d);
}
}
