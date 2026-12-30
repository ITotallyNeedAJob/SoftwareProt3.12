#include "x01_syscall.hpp"
#include <array>
#include <cstring>
namespace x01 {
namespace {
std::uint32_t rd32(const std::uint8_t* p) noexcept {
    return static_cast<std::uint32_t>(p[0u]) |
           (static_cast<std::uint32_t>(p[1u]) << 8u) |
           (static_cast<std::uint32_t>(p[2u]) << 16u) |
           (static_cast<std::uint32_t>(p[3u]) << 24u);
}
std::int32_t ri32(const std::uint8_t* p) noexcept {
    const std::uint32_t u = rd32(p);
    std::int32_t v = 0;
    std::memcpy(&v, &u, sizeof(v));
    return v;
}
bool eq(const std::uint8_t* p, std::size_t n, const std::uint8_t* q) noexcept {
    for (std::size_t i = 0u; i < n; ++i) if (p[i] != q[i]) return false;
    return true;
}
const std::uint8_t kMovRdx[5u] = {0x48u,0x8bu,0x54u,0x24u,0x10u};
const std::uint8_t kMovStack[5u] = {0x48u,0xc7u,0x44u,0x24u,0x10u};
const std::uint8_t kPushStack[4u] = {0xffu,0x74u,0x24u,0x08u};
const std::array<SyscallSpec, 21u>& table() noexcept {
    static const std::array<SyscallSpec, 21u> t = {{
        {2600u,0x16u,"WINDOWS_XP"},{3790u,0x16u,"WINDOWS_2003"},
        {6000u,0x16u,"WINDOWS_VISTA"},{6001u,0x16u,"WINDOWS_VISTA_SP1"},
        {6002u,0x16u,"WINDOWS_VISTA_SP2"},{7600u,0x16u,"WINDOWS_7"},
        {7601u,0x16u,"WINDOWS_7_SP1"},{9200u,0x17u,"WINDOWS_8"},
        {9600u,0x18u,"WINDOWS_8_1"},{10240u,0x19u,"WINDOWS_10_TH1"},
        {10586u,0x19u,"WINDOWS_10_TH2"},{14393u,0x19u,"WINDOWS_10_RS1"},
        {15063u,0x19u,"WINDOWS_10_RS2"},{16299u,0x19u,"WINDOWS_10_RS3"},
        {17134u,0x19u,"WINDOWS_10_RS4"},{17763u,0x19u,"WINDOWS_10_RS5"},
        {18362u,0x19u,"WINDOWS_10_19H1"},{18363u,0x19u,"WINDOWS_10_19H2"},
        {19041u,0x19u,"WINDOWS_10_20H1"},{19042u,0x19u,"WINDOWS_10_20H2"},
        {19045u,0x19u,"WINDOWS_10_22H2"},
    }};
    return t;
}
}
const std::uint8_t kConStub[96u] = {
    0x68u,0x0au,0xe3u,0x16u,0x6fu,0xe8u,0xcdu,0x0au,0x19u,0x01u,0x0fu,0x05u,0xe8u,0x2bu,0x82u,0x22u,
    0x01u,0x48u,0x8bu,0x54u,0x24u,0x10u,0x48u,0xc7u,0x44u,0x24u,0x10u,0x30u,0x4cu,0x85u,0x4eu,0xffu,
    0x74u,0x24u,0x08u,0x9du,0x48u,0x8du,0x64u,0x24u,0x10u,0xe8u,0x58u,0x0eu,0x8au,0xfeu,0xbeu,0x44u,
    0xeau,0x95u,0x69u,0x2fu,0x9fu,0x1fu,0x7bu,0x0bu,0xf7u,0x2bu,0x43u,0x93u,0xc7u,0x0fu,0xf7u,0xcfu,
    0xffu,0xafu,0x77u,0x7fu,0x37u,0x67u,0x06u,0x5du,0x35u,0x3fu,0xa1u,0x84u,0xdeu,0x8du,0xceu,0x8du,
    0x07u,0x7du,0xe0u,0x53u,0x67u,0x39u,0x72u,0x31u,0x76u,0x77u,0xfau,0x60u,0xb6u,0x7eu,0xa0u,0x9fu,
};
const std::uint8_t kSelftestStub[8u] = {0xb8u,0x19u,0x00u,0x00u,0x00u,0x0fu,0x05u,0xc3u};
bool decode_syscall(const std::uint8_t* p, std::size_t n, ControlOp& out) noexcept {
    out = ControlOp();
    if (p == nullptr || n < 2u || p[0u] != 0x0fu || p[1u] != 0x05u) return false;
    out.kind = Kind::Syscall;
    out.length = 2u;
    return true;
}
bool decode_popfq(const std::uint8_t* p, std::size_t n, ControlOp& out) noexcept {
    out = ControlOp();
    if (p == nullptr || n < 1u || p[0u] != 0x9du) return false;
    out.kind = Kind::Popfq;
    out.length = 1u;
    return true;
}
bool decode_cleanup(const std::uint8_t* p, std::size_t n, ControlOp& out) noexcept {
    out = ControlOp();
    if (p == nullptr || n < 5u || p[0u] != 0x48u || p[1u] != 0x8du || p[2u] != 0x64u || p[3u] != 0x24u) return false;
    out.kind = Kind::LeaRsp;
    out.length = 5u;
    out.imm = p[4u];
    return true;
}
bool decode_ret(const std::uint8_t* p, std::size_t n, ControlOp& out) noexcept {
    out = ControlOp();
    if (p == nullptr || n < 1u || p[0u] != 0xc3u) return false;
    out.kind = Kind::Ret;
    out.length = 1u;
    return true;
}
bool parse_mov_eax_imm32(const std::uint8_t* p, std::size_t n, std::uint32_t& id) noexcept {
    if (p == nullptr || n < 5u || p[0u] != 0xb8u) return false;
    id = rd32(p + 1u);
    return true;
}
StubDecode decode_stub(const std::uint8_t* p, std::size_t n) noexcept {
    StubDecode r{};
    r.error = "ok";
    if (p == nullptr || n == 0u) { r.error = "null-or-empty"; return r; }
    std::size_t o = 0u;
    auto fail = [&](const char* e) -> StubDecode { r.ok = false; r.error = e; return r; };
    auto take = [&](std::uint32_t at, Kind k, std::uint32_t len, std::uint32_t imm, std::int32_t rel, const char* mn) {
        Insn& in = r.insns[r.count];
        in.kind = k;
        in.offset = at;
        in.length = len;
        in.imm = imm;
        in.rel = rel;
        in.mnemonic = mn;
        ++r.count;
        o = static_cast<std::size_t>(at) + len;
    };
    const std::uint32_t a0 = static_cast<std::uint32_t>(o);
    if (n - o < 5u || p[o] != 0x68u) return fail("push-imm32");
    take(a0, Kind::PushImm32, 5u, rd32(p + o + 1u), 0, "push");
    const std::uint32_t a1 = static_cast<std::uint32_t>(o);
    if (n - o < 5u || p[o] != 0xe8u) return fail("call-rel32-1");
    take(a1, Kind::CallRel32, 5u, 0u, ri32(p + o + 1u), "call");
    const std::uint32_t a2 = static_cast<std::uint32_t>(o);
    ControlOp c{};
    if (!decode_syscall(p + o, n - o, c)) return fail("syscall");
    take(a2, Kind::Syscall, c.length, 0u, 0, "syscall");
    r.syscall_offset = a2;
    const std::uint32_t a3 = static_cast<std::uint32_t>(o);
    if (n - o < 5u || p[o] != 0xe8u) return fail("call-rel32-2");
    take(a3, Kind::CallRel32, 5u, 0u, ri32(p + o + 1u), "call");
    const std::uint32_t a4 = static_cast<std::uint32_t>(o);
    if (n - o < 5u || !eq(p + o, 5u, kMovRdx)) return fail("mov-rdx-stack");
    take(a4, Kind::MovRdxStack, 5u, 0u, 0, "mov");
    const std::uint32_t a5 = static_cast<std::uint32_t>(o);
    if (n - o < 9u || !eq(p + o, 5u, kMovStack)) return fail("mov-stack-imm32");
    take(a5, Kind::MovStackImm32, 9u, rd32(p + o + 5u), 0, "mov");
    const std::uint32_t a6 = static_cast<std::uint32_t>(o);
    if (n - o < 4u || !eq(p + o, 4u, kPushStack)) return fail("push-stack");
    take(a6, Kind::PushStack, 4u, 0u, 0, "push");
    const std::uint32_t a7 = static_cast<std::uint32_t>(o);
    if (!decode_popfq(p + o, n - o, c)) return fail("popfq");
    take(a7, Kind::Popfq, c.length, 0u, 0, "popfq");
    r.popfq_offset = a7;
    const std::uint32_t a8 = static_cast<std::uint32_t>(o);
    if (!decode_cleanup(p + o, n - o, c)) return fail("stack-cleanup");
    take(a8, Kind::LeaRsp, c.length, c.imm, 0, "lea");
    r.cleanup_offset = a8;
    r.cleanup_imm = c.imm;
    const std::uint32_t a9 = static_cast<std::uint32_t>(o);
    if (n - o < 5u || p[o] != 0xe8u) return fail("call-rel32-3");
    take(a9, Kind::CallRel32, 5u, 0u, ri32(p + o + 1u), "call");
    const std::uint32_t a10 = static_cast<std::uint32_t>(o);
    if (n - o < 5u || p[o] != 0xbeu) return fail("mov-esi-imm32");
    take(a10, Kind::MovEsiImm32, 5u, rd32(p + o + 1u), 0, "mov");
    r.mov_imm = rd32(p + a10 + 1u);
    r.consumed = static_cast<std::uint32_t>(o);
    r.ok = true;
    return r;
}
const char* kind_name(Kind k) noexcept {
    switch (k) {
        case Kind::None: return "none";
        case Kind::PushImm32: return "push-imm32";
        case Kind::CallRel32: return "call-rel32";
        case Kind::Syscall: return "syscall";
        case Kind::MovRdxStack: return "mov-rdx-stack";
        case Kind::MovStackImm32: return "mov-stack-imm32";
        case Kind::PushStack: return "push-stack";
        case Kind::Popfq: return "popfq";
        case Kind::LeaRsp: return "lea-rsp";
        case Kind::MovEsiImm32: return "mov-esi-imm32";
        case Kind::Ret: return "ret";
        case Kind::Count: return "count";
    }
    return "none";
}
std::size_t syscall_table_size() noexcept { return table().size(); }
SyscallSpec syscall_spec(std::size_t i) noexcept {
    const std::array<SyscallSpec, 21u>& t = table();
    return i < t.size() ? t[i] : t[0u];
}
std::uint32_t syscall_id_for_build(std::uint32_t build) noexcept {
    const std::array<SyscallSpec, 21u>& t = table();
    for (const SyscallSpec& s : t) if (s.build == build) return s.id;
    return 0u;
}
}
