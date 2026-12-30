#include "handlers/handler_042d46e6.hpp"
#include <cstddef>
namespace devirt {
namespace h2d46e6 {
namespace {
constexpr std::uint32_t kEaxHighMask = 0xFFFF0000u;
constexpr std::uint16_t kAxWidthMask = 0x000Fu;
constexpr std::uint32_t kFlagMaskAll = 0x000008D5u;
constexpr std::uint32_t kFlagPreserveMask = 0x00000700u;
constexpr std::uint32_t kFlagBit1 = 0x00000002u;
constexpr std::uint32_t kFlagPF = 0x00000004u;
constexpr std::uint32_t kFlagZF = 0x00000040u;
constexpr std::uint32_t kFlagSF = 0x00000080u;
std::uint32_t rotr32(std::uint32_t v, unsigned n) noexcept {
    const unsigned s = n & 31u;
    return s == 0u ? v : ((v >> s) | (v << (32u - s)));
}
std::uint32_t bswap32(std::uint32_t v) noexcept {
    return ((v & 0x000000FFu) << 24u) | ((v & 0x0000FF00u) << 8u) |
           ((v & 0x00FF0000u) >> 8u) | ((v & 0xFF000000u) >> 24u);
}
bool even_parity8(std::uint32_t v) noexcept {
    std::uint32_t x = v & 0xFFu;
    x ^= x >> 4u;
    x ^= x >> 2u;
    x ^= x >> 1u;
    return (x & 1u) == 0u;
}
}
HandlerResult handler_042d46e6(vmctx::FullVmContext& ctx) {
    HandlerResult out;
    ctx.clear_error();
    const std::uint32_t edx_in = ctx.edx;
    const std::uint32_t esi_in = ctx.esi;
    const std::uint32_t eflags_in = ctx.eflags;
    const std::uint32_t esp_in = ctx.esp;
    const std::uint32_t ebp_new = ctx.ebp + edx_in;
    const std::uint32_t edi_pop = ctx.read_u32(esp_in);
    if (ctx.last_error != vmctx::VmStatus::Ok) {
        out.ok = false;
        out.error = "unmapped-read:[esp]";
    }
    const std::uint32_t esp_after_pop1 = esp_in + 4u;
    const std::uint32_t di_pop = edi_pop & 0xFFFFu;
    const std::uint16_t bit_index = static_cast<std::uint16_t>(di_pop & 0xFu);
    const std::uint16_t ax_in = static_cast<std::uint16_t>(ctx.eax & 0xFFFFu);
    const std::uint16_t ax_bts = static_cast<std::uint16_t>(
        ax_in | static_cast<std::uint16_t>(1u << bit_index));
    const std::uint32_t ecx_di = di_pop;
    const std::uint32_t add_addr = esi_in + edi_pop;
    const std::uint32_t fetched = ctx.read_u32(add_addr);
    if (ctx.last_error != vmctx::VmStatus::Ok) {
        out.ok = false;
        out.error = "unmapped-read:[esi+edi]";
    }
    const std::uint32_t edi_final = edi_pop + fetched;
    const std::uint32_t edx_pop = ctx.read_u32(esp_after_pop1);
    if (ctx.last_error != vmctx::VmStatus::Ok) {
        out.ok = false;
        out.error = "unmapped-read:[esp+4]";
    }
    const std::uint32_t esp_final = esp_after_pop1 + 4u;
    const std::uint16_t ax_final = static_cast<std::uint16_t>(ax_bts + ax_bts);
    const std::uint32_t esi_final = esi_in + ecx_di + 4u;
    const std::uint32_t ecx_final = ecx_di ^ ebp_new;
    std::uint32_t eflags_final = (eflags_in & ~kFlagMaskAll) |
                                 kFlagBit1 |
                                 (eflags_in & kFlagPreserveMask);
    if (even_parity8(ecx_final)) eflags_final |= kFlagPF;
    if (ecx_final == 0u) eflags_final |= kFlagZF;
    if ((ecx_final & 0x80000000u) != 0u) eflags_final |= kFlagSF;
    ctx.ebp = ebp_new;
    ctx.edi = edi_final;
    ctx.edx = edx_pop;
    ctx.eax = (ctx.eax & kEaxHighMask) | static_cast<std::uint32_t>(ax_final);
    ctx.esi = esi_final;
    ctx.ecx = ecx_final;
    ctx.esp = esp_final;
    ctx.eflags = eflags_final;
    ctx.vm_esp = esp_final;
    ctx.vm_eflags = eflags_final;
    ctx.vm_eip = ecx_final;
    ctx.eip = ecx_final;
    out.next_handler_va = ecx_final;
    if (!out.ok) ctx.last_error = vmctx::VmStatus::UnmappedRead;
    return out;
}
std::uint32_t decode_ror2_fragment(std::uint32_t operand, std::uint32_t& key) {
    const std::uint32_t d0 = operand ^ key;
    const std::uint32_t d1 = bswap32(d0);
    const std::uint32_t d2 = d1 - 1u;
    const std::uint32_t d3 = rotr32(d2, 2u);
    key ^= d3;
    return d3;
}
}
}
