#include "tails/tail_03344ca8.hpp"
#include <cstdint>
namespace devirt {
namespace vmctx {
namespace {
constexpr std::uint32_t kCF = 0x00000001u;
constexpr std::uint32_t kPF = 0x00000004u;
constexpr std::uint32_t kAF = 0x00000010u;
constexpr std::uint32_t kZF = 0x00000040u;
constexpr std::uint32_t kSF = 0x00000080u;
constexpr std::uint32_t kOF = 0x00000800u;
constexpr std::uint32_t kArithMask = kCF | kPF | kAF | kZF | kSF | kOF;
constexpr bool even_parity(std::uint8_t v) noexcept {
    v = static_cast<std::uint8_t>(v ^ (v >> 4u));
    return (v & 0x0Fu) == 0u ||
           (v & 0x0Fu) == 0x0Fu ||
           ((v & 0x0Fu) == 0x03u) || ((v & 0x0Fu) == 0x05u) ||
           ((v & 0x0Fu) == 0x06u) || ((v & 0x0Fu) == 0x09u) ||
           ((v & 0x0Fu) == 0x0Au) || ((v & 0x0Fu) == 0x0Cu);
}
std::uint32_t flags_from(std::uint32_t eflags, std::uint64_t result,
                         bool is8, bool cf, bool af, bool of) noexcept {
    std::uint32_t f = eflags & ~kArithMask;
    const std::uint8_t low = static_cast<std::uint8_t>(result);
    if (cf) f |= kCF;
    if (even_parity(low)) f |= kPF;
    if (af) f |= kAF;
    if (is8 ? (result & 0xFFu) == 0u : (result & 0xFFFFFFFFu) == 0u) f |= kZF;
    if (is8 ? (result & 0x80u) != 0u : (result & 0x80000000u) != 0u) f |= kSF;
    if (of) f |= kOF;
    return f;
}
bool add_overflow(std::uint64_t a, std::uint64_t b, std::uint64_t carry,
                  bool is8, std::uint64_t result) noexcept {
    const std::uint64_t sign = is8 ? 0x80u : 0x80000000u;
    const std::uint64_t mask = is8 ? 0xFFu : 0xFFFFFFFFu;
    const std::uint64_t b2 = (b + carry) & mask;
    const bool sa = (a & sign) != 0u;
    const bool sb = (b2 & sign) != 0u;
    const bool sr = (result & sign) != 0u;
    return (sa == sb) && (sr != sa);
}
}
bool h3344ca8(FullVmContext& ctx) {
    FullVmContext t = ctx;
    t.clear_error();
    const std::uint32_t esp0 = t.esp;
    const std::uint32_t esi0 = t.esi;
    auto fail = [&]() -> bool {
        ctx.clear_error();
        ctx.last_error = t.last_error;
        return false;
    };
    const std::uint32_t stack_in = t.read_u32(esp0);
    if (t.last_error != VmStatus::Ok) return fail();
    const std::uint32_t v_esi = t.read_u32(esi0);
    if (t.last_error != VmStatus::Ok) return fail();
    const std::uint32_t v_esi4 = t.read_u32(esi0 + 4u);
    if (t.last_error != VmStatus::Ok) return fail();
    std::uint32_t eax = t.eax, ebx = t.ebx, ecx = t.ecx, edx = t.edx;
    std::uint32_t esi = t.esi, esp = t.esp, ebp = t.ebp;
    std::uint32_t f = t.eflags;
    std::uint32_t stack_word = stack_in;
    stack_word ^= 0xD58C3593u;
    f = flags_from(f, stack_word, false, false, false, false);
    {
        const std::uint8_t old = static_cast<std::uint8_t>(eax);
        const std::uint32_t res = static_cast<std::uint8_t>(old - 1u);
        f = flags_from(f, res, true, (f & kCF) != 0u,
                       (old & 0x0Fu) == 0u,
                       old == 0x80u);
        eax = (eax & 0xFFFFFF00u) | res;
    }
    {
        const std::uint8_t old = static_cast<std::uint8_t>(edx);
        const std::uint8_t res = static_cast<std::uint8_t>((old >> 1u) | (old << 7u));
        const bool of = ((res >> 7u) & 1u) != ((res >> 6u) & 1u);
        f = flags_from(f, res, true, (old & 1u) != 0u, false, of);
        edx = (edx & 0xFFFFFF00u) | res;
    }
    {
        const std::uint8_t old = static_cast<std::uint8_t>(ecx);
        const std::uint8_t res = static_cast<std::uint8_t>(old << 5u);
        f = flags_from(f, res, true, ((old >> 3u) & 1u) != 0u, false, false);
        ecx = (ecx & 0xFFFFFF00u) | res;
    }
    edx = (edx & 0xFFFFFF00u) | static_cast<std::uint8_t>(~static_cast<std::uint8_t>(edx));
    {
        const std::uint32_t old = eax;
        const std::uint32_t res = old + 1u;
        f = flags_from(f, res, false, (f & kCF) != 0u,
                       (old & 0x0Fu) == 0x0Fu,
                       old == 0x7FFFFFFFu);
        eax = res;
    }
    {
        const std::uint8_t old = static_cast<std::uint8_t>(edx);
        const std::uint32_t carry = (f & kCF) != 0u ? 1u : 0u;
        const std::uint32_t sum = static_cast<std::uint32_t>(old) + 0x97u + carry;
        const std::uint8_t res = static_cast<std::uint8_t>(sum);
        f = flags_from(f, res, true, sum > 0xFFu,
                       ((old & 0x0Fu) + 0x07u + carry) > 0x0Fu,
                       add_overflow(old, 0x97u, carry, true, sum));
        edx = (edx & 0xFFFFFF00u) | res;
    }
    eax = stack_word;
    esp += 4u;
    {
        const std::uint8_t old = static_cast<std::uint8_t>(ecx);
        const std::uint8_t res = static_cast<std::uint8_t>(old - 0x1Eu);
        f = flags_from(f, res, true, old < 0x1Eu,
                       (old & 0x0Fu) < 0x0Eu,
                       ((old ^ 0x1Eu) & (old ^ res) & 0x80u) != 0u);
        ecx = (ecx & 0xFFFFFF00u) | res;
    }
    {
        const std::uint8_t old = static_cast<std::uint8_t>(edx);
        const std::uint8_t res = static_cast<std::uint8_t>((old << 1u) | (old >> 7u));
        const bool carry = (old & 0x80u) != 0u;
        f = flags_from(f, res, true, carry, false,
                       (((res >> 7u) & 1u) != 0u) != carry);
        edx = (edx & 0xFFFFFF00u) | res;
    }
    {
        const std::uint8_t res = static_cast<std::uint8_t>(
            static_cast<std::uint8_t>(ebx) ^ static_cast<std::uint8_t>(edx));
        f = flags_from(f, res, true, false, false, false);
        ebx = (ebx & 0xFFFFFF00u) | res;
    }
    eax = v_esi;
    ecx = 0xFE9F3F6Au;
    ecx = v_esi4;
    esp -= 4u;
    stack_word = 0x4402B714u;
    esi += 4u;
    {
        const std::uint8_t old = static_cast<std::uint8_t>(stack_word >> 24u);
        const std::uint8_t res = static_cast<std::uint8_t>(old >> 5u);
        stack_word = (stack_word & 0x00FFFFFFu) |
                     (static_cast<std::uint32_t>(res) << 24u);
        f = flags_from(f, res, true, ((old >> 4u) & 1u) != 0u,
                       false, (old & 0x80u) != 0u);
    }
    {
        const std::uint32_t carry = (f & kCF) != 0u ? 1u : 0u;
        const std::uint64_t sum = static_cast<std::uint64_t>(eax) + ecx + carry;
        const std::uint32_t res = static_cast<std::uint32_t>(sum);
        f = flags_from(f, res, false, (sum >> 32u) != 0u,
                       ((eax & 0x0Fu) + (ecx & 0x0Fu) + carry) > 0x0Fu,
                       add_overflow(eax, ecx, carry, false, res));
        eax = res;
    }
    stack_word = ~stack_word;
    const std::uint32_t ret_addr = kTailReturnRva;
    const std::uint32_t call_esp = esp - 4u;
    if (!t.write_u32(esp0, stack_word)) return fail();
    if (!t.write_u32(esi0 + 4u, eax)) return fail();
    if (!t.write_u32(call_esp, ret_addr)) return fail();
    t.eax = eax;
    t.ebx = ebx;
    t.ecx = ecx;
    t.edx = edx;
    t.esi = esi;
    t.esp = call_esp;
    t.ebp = ebp;
    t.eflags = f;
    t.eip = kTailCalleeRva;
    t.vm_eflags = f;
    ctx = t;
    return true;
}
}
}
