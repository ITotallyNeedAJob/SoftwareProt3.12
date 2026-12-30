#include "helpers_all.hpp"
#define X86Context ::devirt::X86Context
#include "helpers/func_a.cpp"
#undef X86Context
#define X86Context devirt::vmctx::FullVmContext
#include "helpers/resolver_state.hpp"
#include <cstdint>
namespace devirt::native {
namespace r017_w219_resolver_anon {
using devirt::vmctx::VmStatus;
constexpr std::uint32_t kEcSeed = 0x92869AB5u;
constexpr std::uint32_t kXorFold = 0xD71F5E54u ^ (kEcSeed >> 17u);
constexpr std::uint32_t kEdFold = 0xFFFFFFFFu;
constexpr std::uint32_t kEcFinal = 0x610CC863u;
constexpr std::uint32_t kScratchFinal = 0xB0000000u;
constexpr std::uint32_t kStatusMask = 0x8D5u;
constexpr std::uint32_t kFinalStatus = 0x095u;
}
using namespace r017_w219_resolver_anon;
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
#undef X86Context
#define X86Context devirt::vmctx::FullVmContext
#include "helpers/f08_helper.hpp"
#include <cstddef>
#include <cstdint>
namespace devirt::native {
namespace r017_w220_f08_anon {
using devirt::vmctx::Flag;
using devirt::vmctx::VmStatus;
using std::uint32_t;
using std::uint8_t;
constexpr uint32_t kEntry            = 0x053B9B57u;
constexpr uint32_t kJmpTail          = 0x055BBA82u;
constexpr uint32_t kTailCallRet      = 0x055BBA87u;
constexpr uint32_t kTailSubEsi       = 0x05559244u;
constexpr uint32_t kJleSite          = 0x0555924Eu;
constexpr uint32_t kJleFallthrough   = 0x05559254u;
constexpr uint32_t kPushSite         = 0x0558215Bu;
constexpr uint32_t kJneSite          = 0x05582167u;
constexpr uint32_t kHandlerLoopback  = 0x044A05DAu;
constexpr uint32_t kHandlerCallRet   = 0x044A05F7u;
constexpr uint32_t kExitSite         = 0x0558216Du;
constexpr uint32_t kTerminal         = 0x0544958Au;
constexpr uint32_t kStackWriteImm    = 0xB9A521ACu;
constexpr uint32_t kHandlerEaxImm    = 0x138DC39Bu;
constexpr uint32_t kExitEdxImm       = 0x8E22F83Cu;
constexpr std::size_t kMaxCycles     = 65536u;
inline bool even_parity8(uint8_t v) noexcept {
    v ^= static_cast<uint8_t>(v >> 4u);
    v ^= static_cast<uint8_t>(v >> 2u);
    v ^= static_cast<uint8_t>(v >> 1u);
    return (v & 1u) == 0u;
}
inline void set_dec8_flags(X86Context& ctx, uint8_t before, uint8_t after) noexcept {
    ctx.set_flag(Flag::OF, before == 0x80u);
    ctx.set_flag(Flag::SF, (after & 0x80u) != 0u);
    ctx.set_flag(Flag::ZF, after == 0u);
    ctx.set_flag(Flag::AF, (before & 0x0Fu) == 0u);
    ctx.set_flag(Flag::PF, even_parity8(after));
}
inline void set_sub32_flags(X86Context& ctx, uint32_t old, uint32_t sub,
                            uint32_t result) noexcept {
    ctx.set_flag(Flag::CF, old < sub);
    ctx.set_flag(Flag::OF, ((old ^ sub) & (old ^ result) & 0x80000000u) != 0u);
    ctx.set_flag(Flag::SF, (result & 0x80000000u) != 0u);
    ctx.set_flag(Flag::ZF, result == 0u);
    ctx.set_flag(Flag::AF, ((old ^ sub ^ result) & 0x10u) != 0u);
    ctx.set_flag(Flag::PF, even_parity8(static_cast<uint8_t>(result)));
}
inline uint32_t bswap32(uint32_t v) noexcept {
    return ((v & 0x000000FFu) << 24u) | ((v & 0x0000FF00u) << 8u) |
           ((v & 0x00FF0000u) >> 8u)  | ((v & 0xFF000000u) >> 24u);
}
inline uint32_t cwde16(uint32_t v) noexcept {
    return static_cast<uint32_t>(
        static_cast<int32_t>(static_cast<int16_t>(v & 0xFFFFu)));
}
inline uint32_t rol1(uint32_t v) noexcept {
    return (v << 1u) | (v >> 31u);
}
inline bool native_call_push(X86Context& ctx, uint32_t ret) {
    const uint32_t sp = ctx.esp - 4u;
    if (!ctx.write_u32(sp, ret)) return false;
    ctx.esp = sp;
    return true;
}
inline bool entry_block(X86Context& ctx) {
    ctx.eip = kEntry;
    ctx.eax = 0u - ctx.eax;
    if (!ctx.write_u32(ctx.esp, kStackWriteImm)) return false;
    ctx.ebx ^= ctx.eax;
    ctx.eip = kJmpTail;
    return true;
}
}
using namespace r017_w220_f08_anon;
void vm_f08_helper(X86Context& ctx) {
    ctx.clear_error();
    if (!entry_block(ctx)) return;
    for (std::size_t cycle = 0u; cycle < kMaxCycles; ++cycle) {
        ctx.eip = kJmpTail;
        if (!native_call_push(ctx, kTailCallRet)) return;
        ctx.eip = kTailSubEsi;
        ctx.esi = ctx.esi - 4u;
        const uint32_t dec_addr = ctx.esp + 6u;
        const uint8_t before = ctx.read_u8(dec_addr);
        if (ctx.last_error != VmStatus::Ok) return;
        const uint8_t after = static_cast<uint8_t>(before - 1u);
        if (!ctx.write_u8(dec_addr, after)) return;
        set_dec8_flags(ctx, before, after);
        ctx.eip = kJleSite;
        const bool zf = ctx.flag(Flag::ZF);
        const bool sf = ctx.flag(Flag::SF);
        const bool of = ctx.flag(Flag::OF);
        if (!(zf || (sf != of))) {
            ctx.eip = kJleFallthrough;
            return;
        }
        ctx.eip = kPushSite;
        if (!ctx.write_u32(ctx.esi, ctx.eax)) return;
        const uint32_t old_ecx = ctx.ecx;
        ctx.ecx = old_ecx - 1u;
        set_sub32_flags(ctx, old_ecx, 1u, ctx.ecx);
        ctx.esp = ctx.esp + 8u;
        ctx.eip = kJneSite;
        if (ctx.ecx != 0u) {
            ctx.eip = kHandlerLoopback;
            ctx.eax = cwde16(kHandlerEaxImm);
            ctx.ebp = ctx.ebp - 4u;
            const uint32_t operand = ctx.read_u32(ctx.ebp);
            if (ctx.last_error != VmStatus::Ok) return;
            ctx.eax = bswap32(operand ^ ctx.ebx);
            ctx.eax = ~ctx.eax;
            ctx.eax = rol1(ctx.eax);
            if (!native_call_push(ctx, kHandlerCallRet)) return;
            if (!entry_block(ctx)) return;
            continue;
        }
        ctx.eip = kExitSite;
        ctx.edx = kExitEdxImm;
        ctx.eip = kTerminal;
        return;
    }
    ctx.last_error = VmStatus::StackOverflow;
    ctx.eip = kJleFallthrough;
}
}
#undef X86Context
#define X86Context devirt::vmctx::FullVmContext
#include "helpers/f10_addr_helper.hpp"
#include <cstddef>
#include <cstdint>
namespace w221 {
namespace f10 {
namespace r017_w221_f10_anon {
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
using namespace r017_w221_f10_anon;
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
#undef X86Context
#include "helpers/f11_helper.hpp"
#include <cstddef>
#include <cstdint>
namespace w222 {
namespace f11 {
namespace r017_w222_f11_anon {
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
using namespace r017_w222_f11_anon;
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
#include "helpers/f16_byte_helper.hpp"
#include <cstdint>
namespace devirt {
namespace native {
namespace r017_w223_f16byte_anon {
constexpr std::uint32_t kVFirstPass = 0x05850230u;
constexpr std::uint32_t kVLoopPass  = 0x0585020Cu;
constexpr std::uint32_t kVDisplacement = 0x16140832u;
constexpr std::uint32_t kScratchBias = 0x18u;
constexpr std::uint32_t kTerminalEax = 0xF88F0000u;
constexpr std::uint32_t kCF = 1u << 0u;
constexpr std::uint32_t kPF = 1u << 2u;
constexpr std::uint32_t kAF = 1u << 4u;
constexpr std::uint32_t kZF = 1u << 6u;
constexpr std::uint32_t kSF = 1u << 7u;
constexpr std::uint32_t kOF = 1u << 11u;
void set_znp8(std::uint32_t& ef, std::uint8_t r) noexcept {
    ef &= ~(kZF | kSF | kPF);
    if (r == 0u) ef |= kZF;
    if (r & 0x80u) ef |= kSF;
    std::uint8_t p = r;
    p ^= p >> 4u;
    if ((p & 1u) == 0u) ef |= kPF;
}
void set_sub32(std::uint32_t& ef, std::uint32_t a, std::uint32_t b,
               std::uint32_t borrow) noexcept {
    const std::uint64_t sub = static_cast<std::uint64_t>(b) + borrow;
    const std::uint32_t r = static_cast<std::uint32_t>(a - static_cast<std::uint32_t>(sub));
    ef &= ~(kCF | kPF | kAF | kZF | kSF | kOF);
    if (static_cast<std::uint64_t>(a) < sub) ef |= kCF;
    if (((a ^ b) & (a ^ r) & 0x80000000u) != 0u) ef |= kOF;
    if (((a ^ b ^ r) & 0x10u) != 0u) ef |= kAF;
    set_znp8(ef, static_cast<std::uint8_t>(r));
}
void set_xor8(std::uint32_t& ef, std::uint8_t r) noexcept {
    ef &= ~(kCF | kOF | kPF | kZF | kSF);
    set_znp8(ef, r);
}
void set_rol8_flags(std::uint32_t& ef, std::uint8_t r) noexcept {
    ef &= ~(kCF | kOF);
    if (r & 1u) { ef |= kCF; ef |= kOF; }
}
}
using namespace r017_w223_f16byte_anon;
std::uint8_t f16_rol8(std::uint8_t x, unsigned n) noexcept {
    n &= 7u;
    return n == 0u ? x
                   : static_cast<std::uint8_t>((x << n) | (x >> (8u - n)));
}
std::uint8_t f16_ror8(std::uint8_t x, unsigned n) noexcept {
    n &= 7u;
    return n == 0u ? x
                   : static_cast<std::uint8_t>((x >> n) | (x << (8u - n)));
}
F16StepOut f16_byte_step(const F16StepIn& in) noexcept {
    F16StepOut out{};
    std::uint32_t ef = in.eflags;
    const std::uint8_t a0 = static_cast<std::uint8_t>(in.eax);
    const std::uint8_t b0 = static_cast<std::uint8_t>(in.ebx);
    std::uint8_t t = f16_ror8(static_cast<std::uint8_t>(a0 ^ b0), 1u);
    t = static_cast<std::uint8_t>(t - 0x9Eu);
    t = f16_ror8(t, 1u);
    t = static_cast<std::uint8_t>(t - 1u);
    t = static_cast<std::uint8_t>(t ^ 0xADu);
    t = static_cast<std::uint8_t>(t - 1u);
    const std::uint8_t bl1 = static_cast<std::uint8_t>(b0 ^ t);
    set_xor8(ef, bl1);
    std::uint8_t a = static_cast<std::uint8_t>(
        static_cast<std::uint8_t>(in.m0 ^ bl1) - 1u);
    a = static_cast<std::uint8_t>(a ^ 0x84u);
    a = f16_rol8(static_cast<std::uint8_t>((a ^ 1u) + 1u), 1u);
    const std::uint8_t bl2 = static_cast<std::uint8_t>(bl1 ^ a);
    set_xor8(ef, bl2);
    set_rol8_flags(ef, a);
    std::uint8_t d = static_cast<std::uint8_t>(
        static_cast<std::uint8_t>(in.m1 ^ bl2) - 1u);
    d = static_cast<std::uint8_t>(d ^ 0x27u ^ 0xA2u);
    d = f16_rol8(static_cast<std::uint8_t>(d + 1u), 1u);
    const std::uint8_t bl3 = static_cast<std::uint8_t>(bl2 ^ d);
    set_xor8(ef, bl3);
    set_rol8_flags(ef, d);
    const std::uint32_t v = in.first_pass ? kVFirstPass : kVLoopPass;
    std::int64_t edi_delta = static_cast<std::int64_t>(
        v * 4u) - static_cast<std::int64_t>(kVDisplacement);
    set_sub32(ef, in.edi, 2u, 0u);
    edi_delta -= 2;
    if (!in.terminal_pass) {
        edi_delta += 2;
        out.eax = in.m2;
    } else {
        out.eax = kTerminalEax;
    }
    set_sub32(ef, in.ecx, 1u, 0u);
    out.ecx = in.ecx - 1u;
    out.ebp = in.ebp + (in.terminal_pass ? 2u : 3u);
    out.edx = in.esp + static_cast<std::uint32_t>(d) + kScratchBias;
    out.ebx = (in.ebx & 0xFFFFFF00u) | bl3;
    out.esi = in.esi;
    out.edi = static_cast<std::uint32_t>(
        static_cast<std::int64_t>(in.edi) + edi_delta);
    out.eflags = ef;
    out.bl = bl3;
    out.d = d;
    return out;
}
void vm_f16_byte_helper(devirt::vmctx::FullVmContext& ctx) {
    using devirt::vmctx::VmStatus;
    for (std::uint32_t pass = 0u; pass < kF16MaxPasses; ++pass) {
        const bool terminal = (ctx.ecx <= 1u);
        const bool first = (pass == 0u);
        ctx.clear_error();
        const std::uint8_t m0 = ctx.read_u8(ctx.ebp);
        const bool ok0 = (ctx.last_error == VmStatus::Ok);
        const std::uint8_t m1 = ctx.read_u8(ctx.ebp + 1u);
        const bool ok1 = (ctx.last_error == VmStatus::Ok);
        std::uint8_t m2 = 0u;
        bool ok2 = true;
        if (!terminal) {
            m2 = ctx.read_u8(ctx.ebp + 2u);
            ok2 = (ctx.last_error == VmStatus::Ok);
        }
        if (!ok0 || !ok1 || !ok2) {
            ctx.last_error = VmStatus::UnmappedRead;
        } else {
            ctx.clear_error();
        }
        const F16StepIn in{ctx.eax, ctx.ebx, ctx.ecx, ctx.edx, ctx.esi,
                           ctx.edi, ctx.ebp, ctx.esp, ctx.eflags,
                           m0, m1, m2, first, terminal};
        const F16StepOut out = f16_byte_step(in);
        const std::uint16_t scratch_word = ctx.read_u16(out.edx);
        ctx.write_u16(in.edi, scratch_word);
        ctx.eax = out.eax;
        ctx.ebx = out.ebx;
        ctx.ecx = out.ecx;
        ctx.edx = out.edx;
        ctx.esi = out.esi;
        ctx.edi = out.edi;
        ctx.ebp = out.ebp;
        ctx.eflags = out.eflags;
        ctx.vm_ebp = ctx.ebp;
        if (terminal) break;
    }
    ctx.esp = static_cast<std::uint32_t>(ctx.esp + 8u);
    ctx.vm_esp = ctx.esp;
    ctx.edx = static_cast<std::uint32_t>(ctx.edx - 0x10u);
}
}
}
#define X86Context devirt::vmctx::FullVmContext
#include "helpers/f16stream.hpp"
#include <cstddef>
#include <cstdint>
namespace devirt {
namespace native {
namespace r017_w224_f16stream_anon {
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
using namespace r017_w224_f16stream_anon;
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
#undef X86Context
