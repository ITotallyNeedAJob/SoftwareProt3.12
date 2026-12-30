#include "helpers/vm_runtime/f11_helper.hpp"
#include <cstddef>
#include <cstdint>
namespace w222 {
namespace f11 {
namespace {
struct Flags {
    bool cf{false}, pf{false}, af{false}, zf{false}, sf{false}, of{false};
};
bool parity8(std::uint32_t v) noexcept {
    std::uint32_t x = v & 0xFFu, n = 0u;
    while (x) { n ^= 1u; x &= x - 1u; }
    return n == 0u;
}
std::uint32_t add32(std::uint32_t a, std::uint32_t b, bool cin, Flags& f) noexcept {
    const std::uint64_t wide = static_cast<std::uint64_t>(a) + b + (cin ? 1u : 0u);
    const std::uint32_t r = static_cast<std::uint32_t>(wide);
    f.cf = (wide >> 32) != 0u;
    f.pf = parity8(r);
    f.af = ((a ^ b ^ r) & 0x10u) != 0u;
    f.zf = (r == 0u);
    f.sf = ((r >> 31) & 1u) != 0u;
    f.of = ((~(a ^ b) & (a ^ r) & 0x80000000u) != 0u);
    return r;
}
std::uint32_t sub32(std::uint32_t a, std::uint32_t b, bool cin, Flags& f) noexcept {
    const std::uint64_t wide = static_cast<std::uint64_t>(a) +
                               static_cast<std::uint32_t>(~b) + (cin ? 0u : 1u);
    const std::uint32_t r = static_cast<std::uint32_t>(wide);
    f.cf = (wide >> 32) == 0u;
    f.pf = parity8(r);
    f.af = ((a ^ b ^ r) & 0x10u) != 0u;
    f.zf = (r == 0u);
    f.sf = ((r >> 31) & 1u) != 0u;
    f.of = (((a ^ b) & (a ^ r) & 0x80000000u) != 0u);
    return r;
}
std::uint16_t add16(std::uint16_t a, std::uint16_t b, bool cin, Flags& f) noexcept {
    const std::uint32_t wide = static_cast<std::uint32_t>(a) + b + (cin ? 1u : 0u);
    const std::uint16_t r = static_cast<std::uint16_t>(wide);
    f.cf = (wide >> 16) != 0u;
    f.pf = parity8(r);
    f.af = (((static_cast<std::uint32_t>(a) ^ b ^ r) & 0x10u) != 0u);
    f.zf = (r == 0u);
    f.sf = ((r >> 15) & 1u) != 0u;
    f.of = ((~(static_cast<std::uint32_t>(a) ^ b) &
              (static_cast<std::uint32_t>(a) ^ r) & 0x8000u) != 0u);
    return r;
}
std::uint8_t add8(std::uint8_t a, std::uint8_t b, bool cin, Flags& f) noexcept {
    const std::uint32_t wide = static_cast<std::uint32_t>(a) + b + (cin ? 1u : 0u);
    const std::uint8_t r = static_cast<std::uint8_t>(wide);
    f.cf = (wide >> 8) != 0u;
    f.pf = parity8(r);
    f.af = (((static_cast<std::uint32_t>(a) ^ b ^ r) & 0x10u) != 0u);
    f.zf = (r == 0u);
    f.sf = ((r >> 7) & 1u) != 0u;
    f.of = ((~(static_cast<std::uint32_t>(a) ^ b) &
              (static_cast<std::uint32_t>(a) ^ r) & 0x80u) != 0u);
    return r;
}
std::uint8_t sub8(std::uint8_t a, std::uint8_t b, bool cin, Flags& f) noexcept {
    const std::uint32_t wide = static_cast<std::uint32_t>(a) +
                               static_cast<std::uint8_t>(~b) + (cin ? 0u : 1u);
    const std::uint8_t r = static_cast<std::uint8_t>(wide);
    f.cf = (wide >> 8) == 0u;
    f.pf = parity8(r);
    f.af = (((static_cast<std::uint32_t>(a) ^ b ^ r) & 0x10u) != 0u);
    f.zf = (r == 0u);
    f.sf = ((r >> 7) & 1u) != 0u;
    f.of = (((static_cast<std::uint32_t>(a) ^ b) &
              (static_cast<std::uint32_t>(a) ^ r) & 0x80u) != 0u);
    return r;
}
Flags logic_flags(std::uint32_t r) noexcept {
    Flags f;
    f.zf = (r == 0u);
    f.sf = ((r >> 31) & 1u) != 0u;
    f.pf = parity8(r);
    return f;
}
std::uint32_t rol32(std::uint32_t v, unsigned n, Flags& f) noexcept {
    n &= 31u;
    if (n == 0u) return v;
    const std::uint32_t r = (v << n) | (v >> (32u - n));
    f.cf = ((v >> (32u - n)) & 1u) != 0u;
    f.of = (((r >> 31) ^ static_cast<std::uint32_t>(f.cf)) & 1u) != 0u;
    return r;
}
std::uint16_t rol16(std::uint16_t v, unsigned n, Flags& f) noexcept {
    n &= 15u;
    if (n == 0u) return v;
    const std::uint16_t r = static_cast<std::uint16_t>((v << n) | (v >> (16u - n)));
    f.cf = ((v >> (16u - n)) & 1u) != 0u;
    f.of = ((((r >> 15) & 1u) ^ static_cast<std::uint32_t>(f.cf)) != 0u);
    return r;
}
std::uint32_t ror32(std::uint32_t v, unsigned n, Flags& f) noexcept {
    n &= 31u;
    if (n == 0u) return v;
    const std::uint32_t r = (v >> n) | (v << (32u - n));
    f.cf = ((v >> (n - 1u)) & 1u) != 0u;
    f.of = ((((r >> 31) ^ ((r >> 30) & 1u)) & 1u) != 0u);
    return r;
}
constexpr std::uint32_t kArithMask = 0x000008D5u;
void commit_flags(devirt::vmctx::FullVmContext& ctx, std::uint32_t preserved,
                  const Flags& f) noexcept {
    std::uint32_t bits = 0u;
    if (f.cf) bits |= 0x001u;
    if (f.pf) bits |= 0x004u;
    if (f.af) bits |= 0x010u;
    if (f.zf) bits |= 0x040u;
    if (f.sf) bits |= 0x080u;
    if (f.of) bits |= 0x800u;
    ctx.eflags = (preserved & ~kArithMask) | 0x002u | bits;
    ctx.vm_eflags = ctx.eflags;
}
}
bool jl_taken_from_entry_cl(std::uint8_t entry_cl) noexcept {
    Flags f;
    (void)sub8(entry_cl, 1u, false, f);
    return f.sf != f.of;
}
Outcome run(devirt::vmctx::FullVmContext& ctx) {
    using devirt::vmctx::FullVmContext;
    Outcome out;
    const std::uint32_t esp_entry = ctx.esp;
    ctx.clear_error();
    const std::uint32_t popped = ctx.read_u32(esp_entry);
    out.stack_read_ok = (ctx.last_error == devirt::vmctx::VmStatus::Ok);
    const std::uint32_t eax_entry = ctx.eax;
    const std::uint32_t ecx_entry = ctx.ecx;
    ctx.eax = eax_entry + ecx_entry - kLeaBias;
    Flags dec;
    const std::uint8_t cl_after = sub8(static_cast<std::uint8_t>(ecx_entry),
                                       1u, false, dec);
    ctx.ecx = (ecx_entry & 0xFFFFFF00u) | cl_after;
    const std::uint32_t preserved = ctx.eflags;
    if (dec.sf != dec.of) {
        out.taken = true;
        std::uint32_t eax = ctx.eax, ebx = ctx.ebx, ecx = ctx.ecx;
        std::uint32_t edx = ctx.edx, esi = ctx.esi, edi = ctx.edi;
        std::uint32_t esp = ctx.esp;
        Flags f;
        eax = ~eax;
        (void)ctx.write_u32(esp + edx * 2u, edx);
        {
            const std::uint32_t a = esp + edx * 8u + 2u;
            const std::uint16_t old = ctx.read_u16(a);
            const std::uint16_t old_cx = static_cast<std::uint16_t>(ecx);
            (void)ctx.write_u16(a, old_cx);
            ecx = (ecx & 0xFFFF0000u) | old;
            (void)add16(old, old_cx, false, f);
        }
        {
            const std::uint32_t a = esp + ecx - kAndDisp;
            const std::uint32_t old = ctx.read_u32(a);
            const std::uint32_t r = old & edx;
            (void)ctx.write_u32(a, r);
            f = logic_flags(r);
        }
        ebx ^= eax;
        f = logic_flags(ebx);
        edx = rol32(edx, 0xF5u, f);
        {
            const std::uint16_t dx = rol16(static_cast<std::uint16_t>(edx), 0x6Eu, f);
            edx = (edx & 0xFFFF0000u) | dx;
        }
        ecx = rol32(ecx, 0x11u, f);
        esi = add32(esi, eax, f.cf, f);
        ecx = sub32(0u, ecx, false, f);
        ecx = ctx.read_u32(edi + edx * 4u);
        eax = ctx.read_u32(edx + edi + 4u);
        {
            const std::uint32_t a = esp + edx * 2u + 2u;
            const std::uint8_t old = ctx.read_u8(a);
            const std::uint8_t r = add8(old, 7u, false, f);
            (void)ctx.write_u8(a, r);
        }
        {
            const std::uint32_t a = esp + edx;
            const std::uint32_t r = ctx.read_u32(a) ^ kXorImm;
            (void)ctx.write_u32(a, r);
            f = logic_flags(r);
        }
        {
            const std::uint32_t a = edx + ecx;
            const std::uint32_t old = ctx.read_u32(a);
            const std::uint32_t old_eax = eax;
            (void)ctx.write_u32(a, old_eax);
            eax = old;
            (void)add32(old, old_eax, false, f);
        }
        ecx = edx * 9u + kLea2Disp;
        esp -= 4u;
        (void)ctx.write_u32(esp, ctx.eflags);
        edx = ctx.read_u32(esp);
        esp += 4u;
        (void)ctx.write_u32(esp + ecx - kLea2Disp, edx);
        ecx = rol32(ecx, static_cast<unsigned>(ecx & 0xFFu), f);
        ecx = sub32(ecx, ecx, false, f);
        ecx = ctx.read_u32(esp);
        esp += 4u;
        edx = ror32(kEdxImm, 0x5Cu, f);
        edx = sub32(edx, edx, f.cf, f);
        (void)ctx.write_u32(edi + edx + 4u, eax);
        {
            const std::uint32_t bit = 0x92u & 31u;
            f.cf = ((edx >> bit) & 1u) != 0u;
            edx &= ~(1u << bit);
        }
        (void)ctx.write_u32(edi + edx * 8u, ecx);
        edx = (edx & 0xFFFFFF00u) | (f.cf ? 1u : 0u);
        edx = add32(edx, edx, false, f);
        edx ^= esi;
        f = logic_flags(edx);
        ctx.eax = eax; ctx.ebx = ebx; ctx.ecx = ecx; ctx.edx = edx;
        ctx.esi = esi; ctx.edi = edi; ctx.esp = esp;
        commit_flags(ctx, preserved, f);
        out.tail_target = edx;
        ctx.eip = edx;
        return out;
    }
    out.taken = false;
    ctx.edi = ctx.edi + ctx.ecx * 2u - kEdiBias;
    ctx.edx = popped;
    ctx.esp = esp_entry + 4u;
    Flags f;
    ctx.edx = add32(ctx.edx, kJmpBias, false, f);
    commit_flags(ctx, preserved, f);
    out.tail_target = ctx.edx;
    ctx.eip = ctx.edx;
    return out;
}
}
}
namespace devirt {
namespace native {
void vm_f11_helper(devirt::vmctx::FullVmContext& ctx) {
    (void)w222::f11::run(ctx);
}
std::uint32_t vm_f11_helper(devirt::X86Context& ctx,
                            std::uint32_t popped_dword,
                            std::uint32_t entry_eflags) {
    devirt::vmctx::FullVmContext full = devirt::vmctx::to_full(ctx);
    full.eflags = entry_eflags | 0x2u;
    full.vm_eflags = full.eflags;
    (void)full.write_u32(full.esp, popped_dword);
    const w222::f11::Outcome r = w222::f11::run(full);
    ctx = devirt::vmctx::from_full<devirt::X86Context>(full);
    return r.tail_target;
}
}
}
