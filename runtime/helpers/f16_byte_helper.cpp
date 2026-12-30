#include "helpers/vm_runtime/f16_byte_helper.hpp"
#include <cstdint>
namespace devirt {
namespace native {
namespace {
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
