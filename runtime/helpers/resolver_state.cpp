#include "helpers/vm_runtime/resolver_state.hpp"
#include <cstdint>
namespace devirt::native {
namespace {
using devirt::vmctx::VmStatus;
constexpr std::uint32_t kEcSeed = 0x92869AB5u;
constexpr std::uint32_t kXorFold = 0xD71F5E54u ^ (kEcSeed >> 17u);
constexpr std::uint32_t kEdFold = 0xFFFFFFFFu;
constexpr std::uint32_t kEcFinal = 0x610CC863u;
constexpr std::uint32_t kScratchFinal = 0xB0000000u;
constexpr std::uint32_t kStatusMask = 0x8D5u;
constexpr std::uint32_t kFinalStatus = 0x095u;
}
void vm_native_call_resolver(X86Context& ctx) {
    const std::uint32_t eax_in = ctx.eax;
    const std::uint32_t ebx_in = ctx.ebx;
    const std::uint32_t ebp_in = ctx.ebp;
    const std::uint32_t esi_in = ctx.esi;
    const std::uint32_t esp_in = ctx.esp;
    ctx.write_u32(esp_in, kEdFold - 0x4Au);
    const std::uint32_t t = (eax_in ^ ebx_in) + 1u;
    const std::uint32_t delta = 0u - (t ^ kXorFold);
    const std::uint32_t eax_new = ctx.read_u32(esi_in);
    if (ctx.last_error != VmStatus::Ok) return;
    ctx.ebx = ebx_in ^ delta;
    ctx.ebp = ebp_in + delta;
    ctx.esi = esi_in + 4u;
    ctx.ecx = kEcFinal;
    ctx.edx = kEdFold;
    ctx.write_u32(esp_in, kScratchFinal);
    if (ctx.vreg_base == esp_in && ctx.valid_vreg(0u)) {
        ctx.write_vreg(0u, kScratchFinal);
    }
    ctx.vm_push(0u);
    const std::uint32_t pushed_addr = ctx.esp;
    ctx.write_u32(pushed_addr, kEdFold);
    std::uint32_t popped = 0u;
    ctx.vm_pop(popped);
    ctx.edx = ctx.read_u32(pushed_addr);
    if (ctx.last_error != VmStatus::Ok) return;
    ctx.eax = eax_new;
    const std::uint32_t xmm_lo = ctx.read_xmm32(0u, 0u);
    const std::uint32_t xmm_hi = ctx.read_xmm32(0u, 1u);
    if (ctx.last_error != VmStatus::Ok) return;
    ctx.write_u32(eax_new, xmm_lo);
    ctx.write_u32(eax_new + 4u, xmm_hi);
    ctx.vm_push(ctx.edx);
    const std::uint32_t ret_slot = ctx.esp;
    ctx.write_u32(ret_slot, ctx.ebp);
    const std::uint32_t target = ctx.read_u32(ret_slot);
    if (ctx.last_error != VmStatus::Ok) return;
    std::uint32_t discarded = 0u;
    ctx.vm_pop(discarded);
    ctx.esp += 4u;
    ctx.vm_esp = ctx.esp;
    ctx.eip = target;
    ctx.eflags = (ctx.eflags & ~kStatusMask) | kFinalStatus;
    ctx.vm_eflags = ctx.eflags;
}
}
