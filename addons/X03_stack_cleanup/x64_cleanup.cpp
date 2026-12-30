#include "x64_cleanup.hpp"
namespace vmp311 {
namespace x03 {
namespace {
const std::uint8_t e001[]{0x48u,0x8du,0x64u,0x24u,0x10u};
const std::uint8_t e002[]{0x9du};
const std::uint8_t e003[]{0x48u,0x83u,0xc4u,0x30u};
const std::uint8_t e004[]{0x48u,0x83u,0xc4u,0x20u};
const std::uint8_t e005[]{0x48u,0x8du,0x65u,0x11u};
const std::uint8_t e006[]{0x48u,0x81u,0xc4u,0xacu,0x38u,0x2bu,0xf5u};
const std::uint8_t e007[]{0x5fu,0xc3u};
const std::uint8_t e008[]{0x41u,0x5fu,0xc3u};
std::uint32_t load32(const std::uint8_t* p) noexcept {
return static_cast<std::uint32_t>(p[0]) |
(static_cast<std::uint32_t>(p[1]) << 8u) |
(static_cast<std::uint32_t>(p[2]) << 16u) |
(static_cast<std::uint32_t>(p[3]) << 24u);
}
std::int64_t sx8(std::uint8_t v) noexcept {
return static_cast<std::int64_t>(static_cast<std::int8_t>(v));
}
std::int64_t sx32(std::uint32_t v) noexcept {
return static_cast<std::int64_t>(static_cast<std::int32_t>(v));
}
bool commit(CleanupOp& out, const CleanupOp& r) noexcept {
out = r;
return true;
}
}
const CleanupEvidence kCleanupEvidence[] = {
{1u,"VMProtect_Console_x64.exe",0x1795498ULL,0x003f57e98u,e001,sizeof(e001)},
{2u,"VMProtect_Console_x64.exe",0x1795497ULL,0x003f57e97u,e002,sizeof(e002)},
{3u,"VMProtect_Console_x64.exe",0x007af183ULL,0x002f71b83u,e003,sizeof(e003)},
{4u,"VMProtect_Console_x64.exe",0x007af9feULL,0x002f723feu,e004,sizeof(e004)},
{5u,"VMProtect_Console_x64.exe",0x1d65b57ULL,0x004528557u,e005,sizeof(e005)},
{6u,"VMProtect_Console_x64.exe",0x02474fc3ULL,0x004c379c3u,e006,sizeof(e006)},
{7u,"VMProtect_Console_x64.exe",0x00107201ULL,0x0028c9c01u,e007,sizeof(e007)},
{8u,"VMProtect_Console_x64.exe",0x00569e0dULL,0x002d2c80du,e008,sizeof(e008)}
};
const std::size_t kCleanupEvidenceCount = sizeof(kCleanupEvidence) / sizeof(kCleanupEvidence[0]);
bool decode_cleanup(const std::uint8_t* p, std::size_t n, CleanupOp& out) noexcept {
if (p == nullptr || n == 0u) return false;
CleanupOp r;
if (n >= 5u && p[0] == 0x48u && p[1] == 0x8du && p[2] == 0x64u && p[3] == 0x24u) {
r.kind = CleanupKind::LeaRspImm8;
r.effect = RspEffect::AddImm;
r.length = 5u;
r.delta = sx8(p[4u]);
return commit(out, r);
}
if (n >= 8u && p[0] == 0x48u && p[1] == 0x8du && p[2] == 0xa4u && p[3] == 0x24u) {
r.kind = CleanupKind::LeaRspImm32;
r.effect = RspEffect::AddImm;
r.length = 8u;
r.delta = sx32(load32(p + 4u));
return commit(out, r);
}
if (n >= 4u && p[0] == 0x48u && p[1] == 0x8du && p[2] == 0x65u) {
r.kind = CleanupKind::LeaRbpImm8;
r.effect = RspEffect::SetFromRbp;
r.length = 4u;
r.delta = sx8(p[3u]);
return commit(out, r);
}
if (n >= 7u && p[0] == 0x48u && p[1] == 0x8du && p[2] == 0xa5u) {
r.kind = CleanupKind::LeaRbpImm32;
r.effect = RspEffect::SetFromRbp;
r.length = 7u;
r.delta = sx32(load32(p + 3u));
return commit(out, r);
}
if (n >= 4u && p[0] == 0x48u && p[1] == 0x83u && p[2] == 0xc4u) {
r.kind = CleanupKind::AddRspImm8;
r.effect = RspEffect::AddImm;
r.length = 4u;
r.delta = sx8(p[3u]);
return commit(out, r);
}
if (n >= 7u && p[0] == 0x48u && p[1] == 0x81u && p[2] == 0xc4u) {
r.kind = CleanupKind::AddRspImm32;
r.effect = RspEffect::AddImm;
r.length = 7u;
r.delta = sx32(load32(p + 3u));
return commit(out, r);
}
if (p[0u] == 0x9du) {
r.kind = CleanupKind::Popfq;
r.effect = RspEffect::PopFlags;
r.length = 1u;
return commit(out, r);
}
if (p[0u] >= 0x58u && p[0u] <= 0x5fu) {
r.kind = CleanupKind::PopGpr;
r.effect = RspEffect::Pop;
r.length = 1u;
r.reg = static_cast<std::uint8_t>(p[0u] - 0x58u);
return commit(out, r);
}
if (n >= 2u && p[0u] == 0x41u && p[1u] >= 0x58u && p[1u] <= 0x5fu) {
r.kind = CleanupKind::PopGpr;
r.effect = RspEffect::Pop;
r.length = 2u;
r.reg = static_cast<std::uint8_t>(8u + (p[1u] - 0x58u));
r.extended = true;
return commit(out, r);
}
return false;
}
bool apply_cleanup(const CleanupOp& op, X64Context& ctx) noexcept {
switch (op.effect) {
case RspEffect::AddImm:
ctx.rsp = ctx.rsp + static_cast<std::uint64_t>(op.delta);
return true;
case RspEffect::SetFromRbp:
ctx.rsp = ctx.rbp + static_cast<std::uint64_t>(op.delta);
return true;
case RspEffect::Pop:
ctx.rsp = ctx.rsp + 8ULL;
return true;
case RspEffect::PopFlags:
ctx.rflags = ctx.pop_source;
ctx.rsp = ctx.rsp + 8ULL;
return true;
case RspEffect::None:
default:
return false;
}
}
const char* cleanup_name(CleanupKind kind) noexcept {
switch (kind) {
case CleanupKind::LeaRspImm8: return "lea rsp,[rsp+imm8]";
case CleanupKind::LeaRspImm32: return "lea rsp,[rsp+imm32]";
case CleanupKind::LeaRbpImm8: return "lea rsp,[rbp+imm8]";
case CleanupKind::LeaRbpImm32: return "lea rsp,[rbp+imm32]";
case CleanupKind::AddRspImm8: return "add rsp,imm8";
case CleanupKind::AddRspImm32: return "add rsp,imm32";
case CleanupKind::PopGpr: return "pop reg";
case CleanupKind::Popfq: return "popfq";
case CleanupKind::None:
default:
return "none";
}
}
}
}
