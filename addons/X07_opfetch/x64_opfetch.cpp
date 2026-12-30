#include "x64_opfetch.hpp"
namespace x64opfetch {
namespace {
std::int32_t read_le32(const std::uint8_t* p) noexcept {
return static_cast<std::int32_t>(static_cast<std::uint32_t>(p[0u]) | (static_cast<std::uint32_t>(p[1u]) << 8u) | (static_cast<std::uint32_t>(p[2u]) << 16u) | (static_cast<std::uint32_t>(p[3u]) << 24u));
}
bool have(std::size_t n, std::size_t pos, std::size_t count) noexcept {
return pos <= n && count <= n - pos;
}
}
bool decode(const std::uint8_t* p, std::size_t n, FetchDecode& out) noexcept {
out = FetchDecode();
if (p == nullptr || n < 19u) return false;
if (p[0u] != 0x8bu) return false;
if ((p[1u] & 0xC7u) != 0x04u) return false;
if (p[2u] != 0x26u) return false;
if (((p[1u] >> 3u) & 0x07u) != 0u) return false;
if (p[3u] != 0xE9u || !have(n, 4u, 4u)) return false;
const std::int32_t rel = read_le32(p + 4u);
if (rel < 0) return false;
const std::size_t target = 8u + static_cast<std::size_t>(rel);
if (target > n) return false;
std::size_t pos = target;
if (!have(n, pos, 3u)) return false;
const std::uint8_t sel_op = p[pos + 1u];
if (p[pos] != 0x0Fu || (sel_op != 0xBEu && sel_op != 0xB6u)) return false;
const std::uint8_t modrm = p[pos + 2u];
if ((modrm & 0xC0u) != 0xC0u) return false;
if (((modrm >> 3u) & 0x07u) != 1u) return false;
if ((modrm & 0x07u) != 2u) return false;
pos += 3u;
if (!have(n, pos, 8u)) return false;
if (p[pos] != 0x4Cu || p[pos + 1u] != 0x8Du || p[pos + 2u] != 0x1Cu) return false;
const std::uint8_t sib = p[pos + 3u];
if ((sib & 0x07u) != 0x05u) return false;
if (((sib >> 6u) & 0x03u) != 3u) return false;
if (((sib >> 3u) & 0x07u) != 2u) return false;
out.bytecode_base = Reg::Rsi;
out.bytecode_width = 4u;
out.jump_rel32 = rel;
out.selector_src = Reg::Rdx;
out.selector_dst = Reg::Rcx;
out.selector_signed = sel_op == 0xBEu;
out.table_scale = 8u;
out.table_index = Reg::Rdx;
out.table_disp32 = read_le32(p + pos + 4u);
out.window_lo = -32;
out.window_hi = 226;
out.window_bytes = 259u;
pos += 8u;
out.length = pos;
out.ok = true;
return true;
}
std::uint32_t table_offset(const FetchDecode& d, std::uint8_t selector) noexcept {
return static_cast<std::uint32_t>(selector) * static_cast<std::uint32_t>(d.table_scale);
}
bool selector_in_bounds(const FetchDecode& d, std::uint8_t selector) noexcept {
if (!d.ok || d.table_scale != 8u) return false;
if (static_cast<std::int32_t>(selector) + d.window_lo > d.window_hi) return false;
return table_offset(d, selector) <= 2040u;
}
const char* reg_name(Reg r) noexcept {
switch (r) {
case Reg::Rax: return "RAX";
case Reg::Rcx: return "RCX";
case Reg::Rdx: return "RDX";
case Reg::Rbx: return "RBX";
case Reg::Rsp: return "RSP";
case Reg::Rbp: return "RBP";
case Reg::Rsi: return "RSI";
case Reg::Rdi: return "RDI";
case Reg::R8: return "R8";
case Reg::R9: return "R9";
case Reg::R10: return "R10";
case Reg::R11: return "R11";
case Reg::R12: return "R12";
case Reg::R13: return "R13";
case Reg::R14: return "R14";
case Reg::R15: return "R15";
default: return "NONE";
}
}
}
