#include "handlers/handler_0450fd74.hpp"
namespace devirt {
namespace vmctx {
namespace {
constexpr std::uint32_t kXor8FlagMask = 0x000008D5u;
constexpr std::uint32_t kFlagPF = 0x00000004u;
constexpr std::uint32_t kFlagZF = 0x00000040u;
constexpr std::uint32_t kFlagSF = 0x00000080u;
constexpr std::uint32_t kH450Fd74EcxConst = 0x2B997840u;
std::uint32_t xor8_flags(std::uint32_t eflags, std::uint8_t result) noexcept {
    std::uint32_t f = eflags & ~kXor8FlagMask;
    std::uint8_t p = static_cast<std::uint8_t>(result ^ (result >> 4u));
    p = static_cast<std::uint8_t>(p & 0x0Fu);
    constexpr bool kEvenParity[16] = {
        true,  false, false, true,  false, true,  true,  false,
        false, true,  true,  false, true,  false, false, true};
    if (kEvenParity[p]) f |= kFlagPF;
    if (result == 0u)   f |= kFlagZF;
    if ((result & 0x80u) != 0u) f |= kFlagSF;
    return f;
}
}
bool h450fd74(FullVmContext& ctx) {
    const std::uint32_t old_edi = ctx.edi;
    const std::uint32_t fetch_addr = old_edi - 1u;
    ctx.clear_error();
    const std::uint8_t raw = ctx.read_u8(fetch_addr);
    if (ctx.last_error != VmStatus::Ok) return false;
    const std::uint8_t key = static_cast<std::uint8_t>(ctx.ebx);
    const std::uint8_t decoded = static_cast<std::uint8_t>(raw ^ key);
    const std::uint32_t new_esp = ctx.esp - 4u;
    if (!ctx.write_u32(new_esp, kH450Fd74EaxConst)) return false;
    ctx.eax = kH450Fd74EaxConst;
    ctx.ecx = kH450Fd74EcxConst;
    ctx.edx = static_cast<std::uint32_t>(decoded);
    ctx.edi = fetch_addr;
    ctx.esp = new_esp;
    ctx.eflags = xor8_flags(ctx.eflags, decoded);
    ctx.eip = kH450Fd74TailRva;
    ctx.vm_eflags = ctx.eflags;
    return true;
}
}
}
