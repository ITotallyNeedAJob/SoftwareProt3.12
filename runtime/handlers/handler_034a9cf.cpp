#include "handlers/handler_034a9cf.hpp"
namespace devirt {
namespace h34a9cf {
using devirt::vmctx::FullVmContext;
using devirt::vmctx::VmStatus;
namespace {
inline std::uint32_t rol32(std::uint32_t v) noexcept {
    return static_cast<std::uint32_t>((v << 1u) | (v >> 31u));
}
inline std::uint32_t bswap32(std::uint32_t v) noexcept {
    return ((v & 0x000000FFu) << 24u) | ((v & 0x0000FF00u) << 8u) |
           ((v >> 8u) & 0x0000FF00u) | ((v >> 24u) & 0x000000FFu);
}
inline std::uint8_t ror8(std::uint8_t v) noexcept {
    return static_cast<std::uint8_t>((v >> 1u) | (v << 7u));
}
inline std::uint8_t rol8(std::uint8_t v) noexcept {
    return static_cast<std::uint8_t>((v << 1u) | (v >> 7u));
}
std::uint32_t tail_stage(std::uint32_t operand, std::uint32_t key) noexcept {
    std::uint32_t x = (operand ^ key) + kTailAddend;
    x = rol32(x);
    x = bswap32(x);
    x = (x - 1u) ^ kTailXor;
    return static_cast<std::uint32_t>(0u - x);
}
}
std::uint32_t decode(std::uint32_t operand, std::uint32_t key) noexcept {
    return kDecodeConstant - (operand ^ key);
}
void run(FullVmContext& ctx) noexcept {
    const std::uint32_t edi0 = ctx.edi;
    const std::uint32_t o1_addr = edi0 - 4u;
    const std::uint32_t b_addr  = edi0 - 6u;
    const std::uint32_t o2_addr = edi0 - 10u;
    const std::uint32_t o3_addr = edi0 - 14u;
    const std::uint32_t o1 = ctx.read_u32(o1_addr);
    const std::uint8_t  b  = ctx.read_u8(b_addr);
    const std::uint32_t o2 = ctx.read_u32(o2_addr);
    const std::uint32_t o3 = ctx.read_u32(o3_addr);
    if (ctx.last_error != VmStatus::Ok) {
        return;
    }
    const std::uint32_t d1 = decode(o1, ctx.ebx);
    ctx.ebx ^= d1;
    ctx.ebp = static_cast<std::uint32_t>(ctx.ebp + d1);
    ctx.vm_ebp = ctx.ebp;
    const std::uint8_t bl = static_cast<std::uint8_t>(ctx.ebx);
    std::uint8_t t = ror8(static_cast<std::uint8_t>(b ^ bl));
    t = static_cast<std::uint8_t>(~t);
    t = static_cast<std::uint8_t>(t + kByteAdd + 1u);
    t = rol8(t);
    ctx.ebx = (ctx.ebx & 0xFFFFFF00u) | static_cast<std::uint32_t>(bl ^ t);
    ctx.edi = static_cast<std::uint32_t>(edi0 - 14u);
    const std::uint32_t x1 = tail_stage(o2, ctx.ebx);
    ctx.ebx ^= x1;
    ctx.esi = static_cast<std::uint32_t>(ctx.esi - 4u);
    ctx.write_u32(ctx.esi, x1);
    const std::uint32_t x2 = tail_stage(o3, ctx.ebx);
    ctx.ebx ^= x2;
    ctx.esi = static_cast<std::uint32_t>(ctx.esi - 4u);
    ctx.write_u32(ctx.esi, x2);
    ctx.eax = kEaxTerminal;
    ctx.ecx = kEcxTerminal;
    ctx.edx = kEdxTerminal;
}
}
}
