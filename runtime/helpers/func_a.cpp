#include "helpers/func_a.hpp"
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <optional>
#include <vector>
namespace devirt::native {
namespace detail {
std::uint8_t ror8(std::uint8_t v, unsigned n) noexcept {
    n &= 7u;
    if (n == 0u) return v;
    return static_cast<std::uint8_t>((v >> n) | (v << (8u - n)));
}
std::uint32_t rol32(std::uint32_t v, unsigned n) noexcept {
    n &= 31u;
    if (n == 0u) return v;
    return (v << n) | (v >> (32u - n));
}
std::optional<std::uint8_t> image_byte_at(std::uint32_t addr) {
    static std::vector<std::uint8_t> image;
    static bool tried = false;
    if (!tried) {
        tried = true;
#ifdef VMP_IMAGE_PATH
        const char* configured = VMP_IMAGE_PATH;
#else
        const char* configured = "image";
#endif
        if (const char* env = std::getenv("VMP_IMAGE_PATH")) configured = env;
        if (configured && *configured) {
            std::ifstream in(configured, std::ios::binary | std::ios::ate);
            if (in) {
                const std::streamoff n = in.tellg();
                if (n > 0 && n <= static_cast<std::streamoff>(
                        std::numeric_limits<std::size_t>::max())) {
                    image.resize(static_cast<std::size_t>(n));
                    in.seekg(0, std::ios::beg);
                    in.read(reinterpret_cast<char*>(image.data()), n);
                    if (in.gcount() != n) image.clear();
                }
            }
        }
    }
    if (addr >= image.size()) return std::nullopt;
    return image[addr];
}
}
void func_a(vmctx::FullVmContext& ctx) {
    using vmctx::FullVmContext;
    using u8  = std::uint8_t;
    using u32 = std::uint32_t;
    auto rd8 = [&ctx](u32 a) -> u8 {
        const u8 v = ctx.read_u8(a);
        if (ctx.last_error != vmctx::VmStatus::Ok) ctx.clear_error();
        return v;
    };
    auto rd32 = [&ctx](u32 a) -> u32 {
        const u32 v = ctx.read_u32(a);
        if (ctx.last_error != vmctx::VmStatus::Ok) ctx.clear_error();
        return v;
    };
    auto wr8 = [&ctx](u32 a, u8 v) {
        ctx.write_u8(a, v);
        if (ctx.last_error != vmctx::VmStatus::Ok) ctx.clear_error();
    };
    auto wr32 = [&ctx](u32 a, u32 v) {
        ctx.write_u32(a, v);
        if (ctx.last_error != vmctx::VmStatus::Ok) ctx.clear_error();
    };
    const u32 edi_in = ctx.edi;
    const u32 src_ptr = rd32(edi_in);
    ctx.edi = edi_in + 4u;
    u8 vm_byte = ctx.read_u8(src_ptr);
    if (ctx.last_error != vmctx::VmStatus::Ok) {
        ctx.clear_error();
        const auto evidence = detail::image_byte_at(src_ptr);
        if (evidence) {
            vm_byte = *evidence;
            ctx.write_u8(src_ptr, vm_byte);
            if (ctx.last_error != vmctx::VmStatus::Ok) ctx.clear_error();
        } else {
            ctx.last_error = vmctx::VmStatus::CaptureFileMissing;
        }
    }
    ctx.ecx = (ctx.ecx & 0xFFFF0000u) | static_cast<u32>(vm_byte);
    const u8 m0 = rd8(ctx.ebp);
    const u8 al0 = static_cast<u8>(
        static_cast<u8>(m0 ^ static_cast<u8>(ctx.ebx)) + static_cast<u8>(0x0Fu));
    ctx.eax = static_cast<u32>(al0);
    ctx.edx = 0x00006E03u;
    ctx.eflags = (ctx.eflags & ~0x8D5u) | 0x207u;
    ctx.vm_eflags = ctx.eflags;
    ctx.eip = 0x01E72107u;
    const u8 al_pre = static_cast<u8>(al0 + 3u);
    const u8 bl1    = static_cast<u8>(static_cast<u8>(ctx.ebx) ^ al_pre);
    wr8(static_cast<u32>(ctx.esp + al_pre), vm_byte);
    u8 count = static_cast<u8>(rd8(ctx.ebp + 1u) ^ bl1);
    count = static_cast<u8>(~count);
    count = static_cast<u8>(count + 1u);
    count = detail::ror8(count, 1u);
    count = static_cast<u8>(count - 0x37u);
    u8 key = static_cast<u8>(bl1 ^ count);
    ctx.ebp = ctx.ebp + 2u;
    u32 iterations = 0u;
    const u32 max_iterations = static_cast<u32>(count) + 1u;
    while (iterations < max_iterations) {
        const u8 s = rd8(ctx.ebp);
        ctx.ebp = ctx.ebp + 1u;
        u8 a = static_cast<u8>(s ^ key);
        a = static_cast<u8>(~a);
        a = detail::ror8(a, 1u);
        a = static_cast<u8>(~a);
        a = static_cast<u8>(0u - a);
        key = static_cast<u8>(key ^ a);
        const u32 val = rd32(static_cast<u32>(ctx.esp + a));
        ctx.edi = ctx.edi - 4u;
        wr32(ctx.edi, val);
        ++iterations;
        if (iterations >= static_cast<u32>(count)) break;
    }
    ctx.ecx = 0u;
    ctx.ebx = (ctx.ebx & 0xFFFFFF00u) | static_cast<u32>(key);
    const u32 mfinal = rd32(ctx.ebp);
    ctx.ebp = ctx.ebp + 4u;
    const u32 a_final = detail::rol32(
        static_cast<u32>(~static_cast<u32>(mfinal ^ ctx.ebx)) - 1u, 3u) - 1u;
    ctx.ebx ^= a_final;
    ctx.esi = static_cast<u32>(ctx.esi + a_final);
    ctx.eax = 0u;
    ctx.ecx = 0xBF9BF41Eu;
    ctx.edx = 0x863B36BDu;
    ctx.eflags = (ctx.eflags & ~0x8D5u) | 0x286u;
    ctx.vm_eflags = ctx.eflags;
    const u32 old_esp = ctx.esp;
    ctx.esp = (ctx.edi - 0xF4u) & 0xFFFFFFFCu;
    ctx.vm_esp = ctx.esp;
    for (u32 i = 0u; i < 29u; ++i) {
        wr32(static_cast<u32>(ctx.esp + 4u * i),
             rd32(static_cast<u32>(old_esp + 4u * i)));
    }
    ctx.vm_ebp = ctx.ebp;
    ctx.eip = ctx.esi;
    ctx.vm_eip = ctx.esi;
}
void func_a(X86Context& ctx) {
    vmctx::FullVmContext full = vmctx::to_full(ctx);
    full.eflags = 0x202u;
    full.vm_eflags = full.eflags;
    func_a(full);
    vmctx::from_full(full, ctx);
}
}
