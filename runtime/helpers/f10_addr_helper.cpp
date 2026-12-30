#include "helpers/vm_runtime/f10_addr_helper.hpp"
#include <cstddef>
#include <cstdint>
namespace w221 {
namespace f10 {
namespace {
using devirt::vmctx::Flag;
using devirt::vmctx::FullVmContext;
using devirt::vmctx::VmStatus;
using std::uint16_t;
using std::uint32_t;
using std::uint8_t;
constexpr uint32_t kMask = 0xFFFFFFFFu;
uint32_t rol32(uint32_t v, unsigned n) noexcept {
    n &= 31u;
    return n == 0u ? v : ((v << n) | (v >> (32u - n)));
}
uint32_t ror32(uint32_t v, unsigned n) noexcept {
    n &= 31u;
    return n == 0u ? v : ((v >> n) | (v << (32u - n)));
}
uint32_t bswap32(uint32_t v) noexcept {
    return ((v & 0x000000FFu) << 24u) | ((v & 0x0000FF00u) << 8u) |
           ((v & 0x00FF0000u) >> 8u)  | ((v & 0xFF000000u) >> 24u);
}
bool even_parity8(uint8_t v) noexcept {
    v ^= static_cast<uint8_t>(v >> 4u);
    v ^= static_cast<uint8_t>(v >> 2u);
    v ^= static_cast<uint8_t>(v >> 1u);
    return (v & 1u) == 0u;
}
struct Flags {
    bool cf{false}, pf{false}, af{false}, zf{false}, sf{false}, of{false};
};
uint8_t neg8(uint8_t v, Flags& f) noexcept {
    const uint8_t r = static_cast<uint8_t>(0u - v);
    f.cf = (v != 0u);
    f.pf = even_parity8(r);
    f.af = ((v & 0x0Fu) != 0u);
    f.zf = (r == 0u);
    f.sf = ((r & 0x80u) != 0u);
    f.of = (v == 0x80u);
    return r;
}
constexpr uint32_t kArithMask = 0x000008D5u;
void commit_flags(FullVmContext& ctx, uint32_t preserved, const Flags& f) noexcept {
    uint32_t bits = 0x00000002u;
    if (f.cf) bits |= 0x001u;
    if (f.pf) bits |= 0x004u;
    if (f.af) bits |= 0x010u;
    if (f.zf) bits |= 0x040u;
    if (f.sf) bits |= 0x080u;
    if (f.of) bits |= 0x800u;
    ctx.eflags = (preserved & ~kArithMask) | bits;
    ctx.vm_eflags = ctx.eflags;
}
}
uint32_t mutate_c7(uint32_t ecx_in) noexcept {
    uint32_t c = ror32(rol32(ecx_in, 1u) + 1u, 1u);
    c = ~bswap32(c);
    c ^= kXorImm;
    c ^= kEaxRolFold;
    return c;
}
Outcome run(FullVmContext& ctx) {
    using devirt::vmctx::VmStatus;
    Outcome out;
    ctx.clear_error();
    const uint32_t ecx_in = ctx.ecx;
    const uint32_t esi_in = ctx.esi;
    const uint32_t edi_in = ctx.edi;
    const uint32_t esp_in = ctx.esp;
    const uint32_t preserved_flags = ctx.eflags;
    ctx.eax = kSeedEax;
    out.stack_write_ok = ctx.write_u32(esp_in, kSeedEax);
    if (!out.stack_write_ok) return out;
    const uint32_t c7 = mutate_c7(ecx_in);
    ctx.ebx ^= c7;
    ctx.eax  = 0xFFFFFBB9u;
    ctx.esi  = (esi_in + c7) & kMask;
    out.tail_target = ctx.esi;
    const uint32_t load_addr = (edi_in + 0xB9u * 2u - 0x172u) & kMask;
    const uint32_t edi_word  = ctx.read_u32(load_addr);
    out.edi_read_ok = (ctx.last_error == VmStatus::Ok);
    if (!out.edi_read_ok) return out;
    ctx.eax = kEaxAtTail;
    ctx.ecx = kEcxAtTail;
    const bool bt_cf = ((kEaxAtTail >> (kEaxAtTail & 31u)) & 1u) != 0u;
    ctx.edi = (edi_in + 3u + (bt_cf ? 1u : 0u)) & kMask;
    uint8_t xmm1[8]{};
    out.xmm_read_ok = ctx.read_bytes(edi_word, xmm1, sizeof(xmm1));
    for (std::size_t i = 0u; i < sizeof(xmm1); ++i) {
        ctx.write_xmm8(1u, i, xmm1[i]);
    }
    {
        const uint32_t a = (esp_in + 3u) & kMask;
        Flags junk_flags;
        const uint8_t old = ctx.read_u8(a);
        const uint8_t mutated = neg8(old, junk_flags);
        ctx.write_u8(a, mutated);
    }
    ctx.edx  = ctx.read_u32(esp_in);
    ctx.esp  = (esp_in + 4u) & kMask;
    out.ctx32_value = ctx.edx;
    ctx.eip = kReturnSite;
    Flags final_flags;
    ctx.eax = (ctx.eax & 0xFFFFFF00u) | neg8(static_cast<uint8_t>(ctx.eax), final_flags);
    commit_flags(ctx, preserved_flags, final_flags);
    out.ctx16_addr = (ctx.eax + ctx.edi - 0x7B00F047u) & kMask;
    out.ctx32_addr = (ctx.edi + ctx.eax - 0x7B00F04Bu) & kMask;
    const uint16_t cx_at_store = static_cast<uint16_t>(ctx.ecx);
    out.ctx16_value = cx_at_store;
    out.store16_ok = ctx.write_u16(out.ctx16_addr, cx_at_store);
    out.store32_ok = ctx.write_u32(out.ctx32_addr, ctx.edx);
    if (!out.store16_ok || !out.store32_ok) return out;
    out.final_eip = kAfterStores;
    ctx.eip = kAfterStores;
    return out;
}
}
}
namespace devirt {
namespace native {
void vm_f10_addr_helper(X86Context& ctx) {
    (void)w221::f10::run(ctx);
}
}
}
