#include "helpers/vm_runtime/f16stream.hpp"
#include <cstddef>
#include <cstdint>
namespace devirt {
namespace native {
namespace {
using devirt::vmctx::Flag;
using devirt::vmctx::VmStatus;
using std::uint32_t;
using std::uint8_t;
constexpr uint32_t kMask = 0xFFFFFFFFu;
constexpr uint32_t kStatusMask = 0x000008D5u;
constexpr uint32_t kEcxAfterSal = 0xEB48C000u;
constexpr uint32_t kPushedFinal = 0x0848C000u;
constexpr uint32_t kCallReturn  = 0x056BDDEBu;
constexpr uint32_t kShortSlotFinal = 0x05455351u;
constexpr uint32_t kLongSlotFinal  = 0xFFFFFFFFu;
constexpr uint32_t kLongFrameFinal = 0x01A2E039u;
constexpr uint32_t kLongEcFinal    = 0xAA1CF7B5u;
constexpr uint32_t kLongCopyPasses = 29u;
constexpr uint32_t kLongEaxDelta   = 0x78u;
uint32_t rol32(uint32_t v, unsigned n) noexcept {
    n &= 31u;
    return n == 0u ? v : ((v << n) | (v >> (32u - n))) & kMask;
}
bool even_parity8(uint8_t v) noexcept {
    v ^= static_cast<uint8_t>(v >> 4u);
    v ^= static_cast<uint8_t>(v >> 2u);
    v ^= static_cast<uint8_t>(v >> 1u);
    return (v & 1u) == 0u;
}
uint32_t sub_status(uint32_t a, uint32_t b) noexcept {
    const uint32_t r = (a - b) & kMask;
    uint32_t bits = 0u;
    if (a < b) bits |= 0x001u;
    if (even_parity8(static_cast<uint8_t>(r))) bits |= 0x004u;
    if (((a & 0x0Fu) < (b & 0x0Fu))) bits |= 0x010u;
    if (r == 0u) bits |= 0x040u;
    if ((r & 0x80000000u) != 0u) bits |= 0x080u;
    if (((a ^ b) & (a ^ r) & 0x80000000u) != 0u) bits |= 0x800u;
    return bits;
}
void commit_flags(X86Context& ctx, uint32_t preserved, uint32_t status) noexcept {
    ctx.eflags = (preserved & ~kStatusMask) | 0x00000002u | (status & kStatusMask);
    ctx.vm_eflags = ctx.eflags;
}
bool write_slot0(X86Context& ctx, uint32_t esp_in, uint32_t value) noexcept {
    if (!ctx.write_u32(esp_in, value)) return false;
    if (ctx.vreg_base == esp_in && ctx.valid_vreg(0u)) {
        return ctx.write_vreg(0u, value);
    }
    return true;
}
}
uint32_t f16_stream_mutate(uint32_t eax_in, uint32_t ebx_in) noexcept {
    uint32_t t = (eax_in ^ ebx_in) & kMask;
    t = (t + 1u) & kMask;
    t = rol32(t, 3u);
    t = (t - 1u) & kMask;
    t = (0u - t) & kMask;
    t = (t + 1u) & kMask;
    t ^= 0x9885A0AAu;
    t ^= 0x14B74000u;
    t = (t - 0xD89996B7u) & kMask;
    return t;
}
void vm_f16_stream_helper(X86Context& ctx) noexcept {
    ctx.clear_error();
    const uint32_t esp_in = ctx.esp;
    const uint32_t edi_in = ctx.edi;
    const uint32_t esi_in = ctx.esi;
    const uint32_t eflags_in = ctx.eflags;
    const uint32_t k = f16_stream_mutate(ctx.eax, ctx.ebx);
    const bool short_path = edi_in > ((esp_in + 0xB8u) & kMask);
    if (!ctx.vm_push(kEcxAfterSal)) return;
    if (!ctx.write_u32(ctx.esp, kPushedFinal)) return;
    if (!ctx.vm_push(kCallReturn)) return;
    uint32_t popped = 0u;
    if (!ctx.vm_pop(popped)) return;
    if (!ctx.vm_pop(popped)) return;
    ctx.edx = kPushedFinal;
    if (!ctx.vm_pop(popped)) return;
    ctx.eax = 0u;
    ctx.ebx = ctx.ebx ^ k;
    ctx.esi = (esi_in + k) & kMask;
    ctx.edi = edi_in;
    ctx.ebp = ctx.ebp;
    if (!ctx.vm_push(kShortSlotFinal)) return;
    if (!ctx.vm_pop(popped)) return;
    if (short_path) {
        ctx.ecx = (esp_in + 0xB8u) & kMask;
        ctx.edx = kPushedFinal;
        ctx.esp = (esp_in + 4u) & kMask;
        if (!write_slot0(ctx, esp_in, kShortSlotFinal)) return;
        commit_flags(ctx, eflags_in, sub_status(edi_in, ctx.ecx));
    } else {
        if (!ctx.vm_push(0x565C622u)) return;
        if (!ctx.vm_pop(popped)) return;
        if (!ctx.write_u32(esp_in - 8u, 0x9026FE36u)) return;
        if (!ctx.write_u32(esp_in - 4u, 0x05664F18u)) return;
        if (!write_slot0(ctx, esp_in, kLongSlotFinal)) return;
        const uint32_t base = ((edi_in - 0xF4u) & ~uint32_t{3u}) & kMask;
        ctx.esp = base;
        ctx.stack.set_base((base + 4u) & kMask);
        for (uint32_t i = 0u; i < kLongCopyPasses; ++i) {
            const uint32_t src = (esp_in + 4u + 4u * i) & kMask;
            const uint32_t value = ctx.read_u32(src);
            if (ctx.last_error != VmStatus::Ok) return;
            if (!ctx.write_u32((base + 4u * i) & kMask, value)) return;
        }
        if (!ctx.write_u32((base - 8u) & kMask, kLongFrameFinal)) return;
        if (!ctx.write_u32((base - 4u) & kMask, 0u)) return;
        ctx.ecx = kLongEcFinal;
        ctx.edx = 0u;
        ctx.eax = (esp_in + kLongEaxDelta) & kMask;
        ctx.esp = base;
        commit_flags(ctx, eflags_in, sub_status(4u, 4u));
    }
    ctx.eip = ctx.esi;
}
}
}
