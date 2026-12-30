#include "handlers/handler_04390720.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
namespace devirt {
namespace w206 {
namespace {
using devirt::vmctx::FullVmContext;
using devirt::vmctx::VmStatus;
constexpr std::uint32_t kHandlerRva   = 0x04390720u;
constexpr std::uint32_t kReturnRva    = 0x0452A553u;
constexpr std::uint32_t kPushedEax    = 0x748FFF78u;
constexpr std::uint32_t kEdxSeed      = 0x7D84C92Bu;
constexpr std::uint32_t kSlotAddend   = 0x6DA2069Du;
constexpr std::uint32_t kSlotStore    = 0xF11F1905u;
constexpr std::size_t   kMaxIterations = 256u;
constexpr std::uint32_t mask32(std::uint32_t v) noexcept { return v; }
std::uint32_t ror8(std::uint32_t v, std::uint32_t n) noexcept {
    n &= 7u;
    const std::uint32_t x = v & 0xFFu;
    return n == 0u ? x : ((x >> n) | (x << (8u - n))) & 0xFFu;
}
std::uint32_t rol8(std::uint32_t v, std::uint32_t n) noexcept {
    n &= 7u;
    const std::uint32_t x = v & 0xFFu;
    return n == 0u ? x : ((x << n) | (x >> (8u - n))) & 0xFFu;
}
std::uint32_t bswap32(std::uint32_t v) noexcept {
    return ((v & 0xFFu) << 24u) | ((v >> 8u) & 0xFFu) << 16u |
           ((v >> 16u) & 0xFFu) << 8u | (v >> 24u);
}
std::uint32_t ror32(std::uint32_t v, std::uint32_t n) noexcept {
    n &= 31u;
    return n == 0u ? v : ((v >> n) | (v << (32u - n))) & 0xFFFFFFFFu;
}
constexpr std::uint32_t kShrCount = 0x33u & 0x1Fu;
constexpr std::uint32_t kDecodeCf = (kPushedEax >> (kShrCount - 1u)) & 1u;
std::uint32_t decode_first_byte(std::uint32_t d8) noexcept {
    std::uint32_t x = ror8(d8, 1u);
    x = (~x) & 0xFFu;
    x = (x + 0x96u + kDecodeCf) & 0xFFu;
    return rol8(x, 1u);
}
std::uint32_t decode_second_byte(std::uint32_t al) noexcept {
    std::uint32_t edx = ror32(bswap32(kEdxSeed), 0xEBu);
    al = (al + 0x9Du) & 0xFFu;
    edx = (edx & 0xFFFFFF00u) | ((edx & 0xFFu) & ((edx >> 8u) & 0xFFu));
    edx = (edx & 0xFFFF0000u) | (((edx & 0xFFFFu) << 1u) & 0xFFFFu);
    al ^= 0xEAu;
    al ^= edx & 0xFFu;
    al = ror8(al, 1u);
    al = (al - 0xA7u) & 0xFFu;
    edx = ror32(edx, 0x13u);
    al = ror8(al, 1u);
    al ^= 0xCEu;
    al ^= edx & 0xFFu;
    al = (al - 2u) & 0xFFu;
    return al;
}
std::uint32_t parity_even(std::uint32_t v) noexcept {
    std::uint32_t p = 0u;
    for (unsigned i = 0u; i < 8u; ++i) p ^= (v >> i) & 1u;
    return p == 0u ? 1u : 0u;
}
void apply_cmp_flags(FullVmContext& c, std::uint32_t a, std::uint32_t b) noexcept {
    const std::uint32_t r  = (a - b) & 0xFFFFFFFFu;
    const std::uint32_t cf = (a < b) ? 1u : 0u;
    const std::uint32_t zf = (r == 0u) ? 1u : 0u;
    const std::uint32_t sf = (r >> 31u) & 1u;
    const std::uint32_t of = (((a ^ b) & (a ^ r)) & 0x80000000u) ? 1u : 0u;
    const std::uint32_t af = ((a ^ b ^ r) & 0x10u) ? 1u : 0u;
    const std::uint32_t pf = parity_even(r & 0xFFu);
    using devirt::vmctx::Flag;
    c.set_flag(Flag::CF, cf != 0u);
    c.set_flag(Flag::PF, pf != 0u);
    c.set_flag(Flag::AF, af != 0u);
    c.set_flag(Flag::ZF, zf != 0u);
    c.set_flag(Flag::SF, sf != 0u);
    c.set_flag(Flag::OF, of != 0u);
}
bool checked_u8(FullVmContext& c, std::uint32_t addr, std::uint32_t& out) {
    c.clear_error();
    out = c.read_u8(addr);
    return c.last_error == VmStatus::Ok;
}
bool checked_u32(FullVmContext& c, std::uint32_t addr, std::uint32_t& out) {
    c.clear_error();
    out = c.read_u32(addr);
    return c.last_error == VmStatus::Ok;
}
}
void execute_handler_04390720(FullVmContext& ctx, HandlerOutcome* outcome) {
    if (outcome != nullptr) *outcome = HandlerOutcome{};
    const std::uint32_t edi0 = ctx.edi;
    const std::uint32_t esi0 = ctx.esi;
    const std::uint32_t esp0 = ctx.esp;
    const std::uint32_t ebp0 = ctx.ebp;
    const std::uint32_t key0 = ctx.ebx;
    const std::uint32_t base = ebp0 - kHandlerRva;
    std::uint32_t raw1 = 0u;
    if (!checked_u8(ctx, edi0 - 1u, raw1)) return;
    const std::uint32_t d8 = raw1 ^ (key0 & 0xFFu);
    const std::uint32_t cl = decode_first_byte(d8);
    const std::uint32_t loops = (cl == 0u) ? kMaxIterations : (cl - 1u);
    if (loops >= kMaxIterations) {
        ctx.last_error = VmStatus::StackOverflow;
        return;
    }
    const std::uint32_t pass_count = loops + 1u;
    std::array<std::uint32_t, kMaxIterations> raw2{};
    for (std::size_t i = 0u; i < pass_count; ++i) {
        if (!checked_u8(ctx, edi0 - 2u - static_cast<std::uint32_t>(i), raw2[i])) return;
    }
    std::array<std::uint32_t, kMaxIterations> d2s{};
    std::array<std::uint32_t, kMaxIterations> pushed_words{};
    std::uint32_t planned_key = (key0 & 0xFFFFFF00u) | ((key0 ^ cl) & 0xFFu);
    for (std::size_t i = 0u; i < pass_count; ++i) {
        const std::uint32_t al = raw2[i] ^ (planned_key & 0xFFu);
        d2s[i] = decode_second_byte(al);
        planned_key = (planned_key & 0xFFFFFF00u) | ((planned_key ^ d2s[i]) & 0xFFu);
        if (!checked_u32(ctx, esp0 + d2s[i], pushed_words[i])) return;
    }
    const std::uint32_t dword_addr = edi0 - 2u - loops - 4u;
    std::uint32_t rawd = 0u;
    if (!checked_u32(ctx, dword_addr, rawd)) return;
    std::uint32_t key = (key0 & 0xFFFFFF00u) | ((key0 ^ cl) & 0xFFu);
    ctx.stack.set_base(esi0);
    std::uint32_t pushed = 0u;
    for (std::size_t i = 0u; i < pass_count; ++i) {
        const std::uint32_t d2 = d2s[i];
        key = (key & 0xFFFFFF00u) | ((key ^ d2) & 0xFFu);
        const std::uint32_t new_esi = esi0 - 4u * static_cast<std::uint32_t>(i + 1u);
        ctx.write_u32(new_esi, pushed_words[i]);
        ctx.stack.push(pushed_words[i]);
        pushed = pushed_words[i];
    }
    std::uint32_t edx = rawd ^ key;
    edx = mask32(edx - 0x8590D037u);
    edx = mask32(~edx);
    edx ^= 0xD6AA8905u;
    edx ^= 0x8A1C4C21u;
    edx = mask32(edx + 0x8A1C4C21u - 0x667C1069u);
    key ^= edx;
    const std::uint32_t ebp_next = mask32(ebp0 + edx);
    ctx.eax = mask32(base + kReturnRva);
    ctx.ecx = 0x0000002Du;
    ctx.edx = 0x152C1B2Du;
    ctx.ebx = key;
    ctx.edi = mask32(edi0 - 2u - loops - 4u);
    ctx.esi = esi0 - 4u * pass_count;
    ctx.ebp = ebp_next;
    ctx.esp = esp0;
    ctx.write_u32(esp0 - 4u, kPushedEax >> kShrCount);
    ctx.write_u32(esp0 - 4u, 0u);
    std::uint32_t scratch = 0u;
    (void)checked_u32(ctx, esp0 - 6u, scratch);
    ctx.write_u32(esp0 - 6u, scratch | kSlotAddend);
    ctx.write_u32(esp0 - 4u, kSlotStore);
    ctx.write_u32(esp0 - 4u, mask32(base + kReturnRva));
    apply_cmp_flags(ctx, ctx.esi, mask32(esp0 + 0x94u));
    ctx.clear_error();
    if (outcome != nullptr) {
        outcome->decoded_byte    = d8;
        outcome->loop_iterations = loops;
        outcome->stack_pushes    = pass_count;
        outcome->last_pushed     = pushed;
        outcome->decoded_dword   = edx;
        outcome->next_handler_va = ebp_next;
    }
}
}
}
