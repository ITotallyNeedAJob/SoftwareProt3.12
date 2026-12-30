#include "handlers/handler_02f1ab0.hpp"
#include <cstdint>
namespace devirt {
namespace w207 {
namespace {
constexpr std::uint32_t kMask32 = 0xFFFFFFFFu;
constexpr std::uint32_t rol32(std::uint32_t x, unsigned n) noexcept {
    n &= 31u;
    return n == 0u ? x : ((x << n) | (x >> (32u - n))) & kMask32;
}
constexpr std::uint32_t ror32(std::uint32_t x, unsigned n) noexcept {
    n &= 31u;
    return n == 0u ? x : ((x >> n) | (x << (32u - n))) & kMask32;
}
constexpr std::uint32_t bswap32(std::uint32_t x) noexcept {
    return ((x & 0x000000FFu) << 24u) | ((x & 0x0000FF00u) << 8u) |
           ((x & 0x00FF0000u) >> 8u) | ((x & 0xFF000000u) >> 24u);
}
constexpr std::uint32_t kUnfoldSeed = 0x8EB025B6u;
constexpr unsigned       kUnfoldShift = 25u;
constexpr std::uint32_t kEdxUnfolded = 0x6C000000u;
constexpr std::uint32_t kEdxAfterBts = 0x6C000001u;
constexpr std::uint32_t kOperandDisp = 0x6C000004u;
constexpr std::uint32_t kJunkEdx     = 0xD431CB2Du;
constexpr std::uint32_t kOrEaxImm    = 0x583DEC3Cu;
constexpr std::uint32_t kEaxAfterCbw = 0x583D003Cu;
constexpr std::uint32_t kEaxFinal    = 0x3C003D58u;
constexpr std::uint32_t kSubImm      = 0xC7BF783Du;
constexpr std::uint32_t kOrWordImm   = 0xCB2Du;
constexpr std::uint32_t kPushImm     = 0xDD3032BBu;
constexpr bool parity_even(std::uint8_t b) noexcept {
    unsigned p = 0u;
    for (unsigned i = 0u; i < 8u; ++i) p ^= (b >> i) & 1u;
    return p == 0u;
}
}
std::uint32_t decode_d(std::uint32_t operand, std::uint32_t key) noexcept {
    const std::uint32_t x = operand ^ key;
    const std::uint32_t inv = ~x;
    const std::uint32_t a = ror32(inv, 2u);
    const std::uint32_t b = (a - kSubImm) & kMask32;
    const std::uint32_t c = rol32(b, 3u);
    return bswap32(c);
}
std::uint32_t h2f1ab0_branch(devirt::vmctx::FullVmContext& ctx) {
    using devirt::vmctx::Flag;
    using devirt::vmctx::VmStatus;
    const std::uint32_t esi_in = ctx.esi;
    const std::uint32_t edi_in = ctx.edi;
    const std::uint32_t ebp_in = ctx.ebp;
    const std::uint32_t esp_in = ctx.esp;
    const std::uint32_t key_in = ctx.ebx;
    const std::uint32_t o1 = ctx.read_u32(esi_in);
    const std::uint32_t o2 = ctx.read_u32(esi_in + 4u);
    ctx.clear_error();
    const std::uint32_t operand_addr = (edi_in + kEdxUnfolded - kOperandDisp) & kMask32;
    const std::uint32_t operand = ctx.read_u32(operand_addr);
    if (ctx.last_error != VmStatus::Ok) {
        ctx.clear_error();
        return 0u;
    }
    const std::uint32_t push_imm_addr = (esp_in - 4u) & kMask32;
    ctx.write_u32(push_imm_addr, kPushImm);
    const std::uint32_t shl_byte_addr = (push_imm_addr + 3u) & kMask32;
    const std::uint8_t shl_src = ctx.read_u8(shl_byte_addr);
    ctx.clear_error();
    ctx.write_u8(shl_byte_addr, static_cast<std::uint8_t>(shl_src << 1u));
    const std::uint32_t junk_word = ~(o1 & o2) & kMask32;
    ctx.write_u32((esi_in + kEdxUnfolded - 0x6BFFFFFCu) & kMask32, junk_word);
    ctx.write_u32((esi_in + kEdxUnfolded - kEdxUnfolded) & kMask32, junk_word);
    const std::uint32_t push_zero_addr = (esp_in - 8u) & kMask32;
    const std::uint32_t push_edx_addr = (esp_in - 12u) & kMask32;
    ctx.write_u32(push_zero_addr, 0u);
    ctx.write_u32(push_edx_addr, kEdxUnfolded);
    const std::uint32_t neg_word_addr = push_zero_addr;
    const std::uint16_t nw = ctx.read_u16(neg_word_addr);
    ctx.clear_error();
    ctx.write_u16(neg_word_addr, static_cast<std::uint16_t>(0u - nw));
    ctx.edi = operand_addr;
    const std::uint32_t d = decode_d(operand, key_in);
    ctx.ebx = (key_in ^ d) & kMask32;
    ctx.ebp = (ebp_in + d) & kMask32;
    ctx.eax = kEaxFinal;
    ctx.edx = kJunkEdx;
    ctx.ecx = kJunkEdx;
    const std::uint32_t or_word_addr =
        (push_edx_addr + (kEaxFinal << 1u) - 0x78007AA6u) & kMask32;
    const std::uint16_t ow = ctx.read_u16(or_word_addr);
    ctx.clear_error();
    ctx.write_u16(or_word_addr, static_cast<std::uint16_t>(ow | kOrWordImm));
    const std::uint32_t neg_dword_addr =
        (push_edx_addr + kEaxFinal - 0x3C003D57u) & kMask32;
    const std::uint32_t nd = ctx.read_u32(neg_dword_addr);
    ctx.clear_error();
    ctx.write_u32(neg_dword_addr, (0u - nd) & kMask32);
    ctx.write_u32(push_edx_addr, ctx.ebp);
    ctx.esp = (push_edx_addr + 4u + 8u) & kMask32;
    ctx.eip = ctx.ebp;
    const std::uint64_t sum = static_cast<std::uint64_t>(ebp_in) + static_cast<std::uint64_t>(d);
    const std::uint32_t result = static_cast<std::uint32_t>(sum);
    ctx.set_flag(Flag::CF, sum > kMask32);
    ctx.set_flag(Flag::PF, parity_even(static_cast<std::uint8_t>(result & 0xFFu)));
    ctx.set_flag(Flag::AF, ((ebp_in ^ d ^ result) & 0x10u) != 0u);
    ctx.set_flag(Flag::ZF, result == 0u);
    ctx.set_flag(Flag::SF, (result & 0x80000000u) != 0u);
    ctx.set_flag(Flag::OF, ((~(ebp_in ^ d) & (ebp_in ^ result)) & 0x80000000u) != 0u);
    ctx.clear_error();
    return d;
}
}
}
