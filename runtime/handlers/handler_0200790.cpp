#include "handlers/handler_0200790.hpp"
#include <cstddef>
#include <string>
namespace w211 {
namespace constants {
const std::uint32_t kDumpBase       = 0x00FE0000u;
const std::uint32_t kCaptureBase    = 0x00BB0000u;
const std::uint32_t kEbxMaskImmDump = 0x00BE0000u;
const std::uint32_t kEbxMaskImmExec = 0x007B0000u;
const std::uint32_t kEax1           = 0x4800AC57u;
const std::uint32_t kEax2           = 0x016BC3DFu;
const std::uint32_t kEdxNot         = 0xECF8E8C2u;
const std::uint32_t kEcXConst       = 0x434568D3u;
const std::uint32_t kXorMask        = 0xD8083A9Au;
const std::uint32_t kOperandOffset  = 0x00000020u;
const std::uint32_t kEbpAdvance     = 0x00000024u;
const std::uint32_t kEdiAdvance     = 0x48008E32u;
const std::uint32_t kStoreDelta     = 0x48008E72u;
const std::uint32_t kTailCf         = 0x00000001u;
}
namespace {
using devirt::vmctx::FullVmContext;
using devirt::vmctx::VmStatus;
using F = devirt::vmctx::Flag;
std::uint32_t adc_flags(std::uint32_t a, std::uint32_t b,
                        std::uint32_t cin, std::uint32_t res) noexcept {
    std::uint32_t f = 0u;
    const std::uint64_t full = static_cast<std::uint64_t>(a) +
                               static_cast<std::uint64_t>(b) + cin;
    if ((full >> 32u) != 0u)                     f |= static_cast<std::uint32_t>(F::CF);
    std::uint32_t b0 = res & 0xFFu;
    unsigned parity = 0u;
    while (b0 != 0u) { parity ^= (b0 & 1u); b0 >>= 1u; }
    if (parity == 0u)                            f |= static_cast<std::uint32_t>(F::PF);
    if (((a ^ b ^ res) & 0x10u) != 0u)           f |= static_cast<std::uint32_t>(F::AF);
    if (res == 0u)                               f |= static_cast<std::uint32_t>(F::ZF);
    if ((res & 0x80000000u) != 0u)               f |= static_cast<std::uint32_t>(F::SF);
    if (((~(a ^ b) & (a ^ res)) & 0x80000000u) != 0u)
                                                 f |= static_cast<std::uint32_t>(F::OF);
    return f;
}
}
F14Result handler_f14_decode(FullVmContext& ctx) {
    using namespace constants;
    F14Result r{};
    ctx.clear_error();
    const std::uint32_t edi0 = ctx.edi;
    const std::uint32_t ebx0 = ctx.ebx;
    const std::uint32_t esi0 = ctx.esi;
    const std::uint32_t ebp0 = ctx.ebp;
    const std::uint32_t ebx_mask = edi0 - kEbxMaskImmExec;
    ctx.ebx = ebx_mask;
    ctx.edi   = edi0 + kEdiAdvance;
    ctx.vm_eip = ctx.edi;
    const std::uint32_t k_addr = edi0 - 4u;
    const std::uint32_t K = ctx.read_u32(k_addr);
    bool ok = (ctx.last_error == VmStatus::Ok);
    r.key_loaded = K;
    const std::uint32_t key_new = (~K) & kEdxNot;
    const std::uint32_t store_addr = edi0 + kStoreDelta;
    if (!ctx.write_u32(store_addr, key_new)) ok = false;
    r.key_updated   = key_new;
    r.store_address = store_addr;
    const std::uint32_t o_addr = ebp0 + kOperandOffset;
    const std::uint32_t O = ctx.read_u32(o_addr);
    if (ctx.last_error != VmStatus::Ok) ok = false;
    ctx.ebp = ebp0 + kEbpAdvance;
    ctx.vm_ebp = ctx.ebp;
    const std::uint32_t D = (O ^ ebx_mask ^ kXorMask) + 1u;
    ctx.ecx = kEcXConst;
    ctx.eax = kEax2;
    ctx.edx = D;
    r.decoded = D;
    const std::uint32_t d_plus_1 = D + 1u;
    ctx.edx = d_plus_1;
    const std::uint32_t ebx_new  = ebx0 ^ d_plus_1;
    ctx.ebx = ebx_new;
    r.ebx_updated = ebx_new;
    const std::uint32_t esi_new = esi0 + d_plus_1 + kTailCf;
    const std::uint32_t new_flags_lo = adc_flags(esi0, d_plus_1, kTailCf, esi_new);
    const std::uint32_t keep_mask = ~(static_cast<std::uint32_t>(F::CF) |
                                      static_cast<std::uint32_t>(F::PF) |
                                      static_cast<std::uint32_t>(F::AF) |
                                      static_cast<std::uint32_t>(F::ZF) |
                                      static_cast<std::uint32_t>(F::SF) |
                                      static_cast<std::uint32_t>(F::OF));
    ctx.eflags    = (ctx.eflags & keep_mask) | new_flags_lo;
    ctx.vm_eflags = ctx.eflags;
    ctx.esi = esi_new;
    ctx.eip = esi_new;
    r.dispatch_target = esi_new;
    r.eflags_final    = ctx.eflags;
    r.ok = ok;
    return r;
}
bool seed_from_w1c_capture(FullVmContext& ctx, std::uint32_t capture_index,
                           const std::string& capture_dir, std::string* error) {
    if (capture_index != 718u && capture_index != 3231u) {
        if (error) *error = "index is not an F14-class W1C capture";
        return false;
    }
    return devirt::vmctx::load_from_capture(ctx, capture_dir, capture_index, error);
}
}
