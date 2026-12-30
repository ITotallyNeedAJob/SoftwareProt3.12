#include "handlers/handler_0418652.hpp"
#include <cstdint>
namespace devirt {
namespace w212 {
namespace {
constexpr std::uint8_t ror8(std::uint8_t v) noexcept {
    return static_cast<std::uint8_t>((v >> 1u) | (v << 7u));
}
constexpr std::uint8_t rol8(std::uint8_t v) noexcept {
    return static_cast<std::uint8_t>((v << 1u) | (v >> 7u));
}
constexpr bool even_parity(std::uint8_t v) noexcept {
    v = static_cast<std::uint8_t>(v ^ (v >> 4u));
    v = static_cast<std::uint8_t>(v ^ (v >> 2u));
    v = static_cast<std::uint8_t>(v ^ (v >> 1u));
    return (v & 1u) == 0u;
}
constexpr std::uint32_t kStatusMask =
    static_cast<std::uint32_t>(vmctx::Flag::CF) |
    static_cast<std::uint32_t>(vmctx::Flag::PF) |
    static_cast<std::uint32_t>(vmctx::Flag::AF) |
    static_cast<std::uint32_t>(vmctx::Flag::ZF) |
    static_cast<std::uint32_t>(vmctx::Flag::SF) |
    static_cast<std::uint32_t>(vmctx::Flag::OF);
}
std::uint8_t decode8(std::uint8_t raw, std::uint8_t key) noexcept {
    std::uint8_t d = static_cast<std::uint8_t>(raw ^ key);
    d = ror8(d);
    d = static_cast<std::uint8_t>(~d);
    d = static_cast<std::uint8_t>(d + 0x97u);
    d = rol8(d);
    return d;
}
bool execute_fetch(vmctx::FullVmContext& ctx, std::uint8_t& opcode) {
    if (ctx.edi == 0u) {
        ctx.last_error = vmctx::VmStatus::InvalidRead;
        return false;
    }
    const std::uint32_t fetch_addr = ctx.edi - 1u;
    ctx.clear_error();
    if (!ctx.memory.is_mapped(fetch_addr)) {
        ctx.last_error = vmctx::VmStatus::UnmappedRead;
        return false;
    }
    const std::uint8_t raw = ctx.read_u8(fetch_addr);
    if (ctx.last_error != vmctx::VmStatus::Ok) return false;
    const std::uint8_t key = static_cast<std::uint8_t>(ctx.ebx);
    const std::uint8_t d = decode8(raw, key);
    const std::uint8_t new_bl = static_cast<std::uint8_t>(key ^ d);
    ctx.edi = fetch_addr;
    ctx.ecx = static_cast<std::uint32_t>(d);
    ctx.ebx = (ctx.ebx & 0xffffff00u) | static_cast<std::uint32_t>(new_bl);
    std::uint32_t flags = ctx.eflags & ~kStatusMask;
    if (even_parity(new_bl)) flags |= static_cast<std::uint32_t>(vmctx::Flag::PF);
    if (new_bl == 0u)        flags |= static_cast<std::uint32_t>(vmctx::Flag::ZF);
    if ((new_bl & 0x80u) != 0u) flags |= static_cast<std::uint32_t>(vmctx::Flag::SF);
    ctx.eflags = flags;
    ctx.vm_eflags = flags;
    ctx.vm_eip = ctx.edi;
    opcode = d;
    return true;
}
}
}
