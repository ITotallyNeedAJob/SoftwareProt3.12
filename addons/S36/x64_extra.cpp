#include "x64_extra.hpp"
#include <cstring>
namespace vmp312 {
namespace x64 {
namespace extra {
namespace {
bool eq(const std::uint8_t* p, const std::uint8_t* q, std::size_t n) noexcept { return p != nullptr && std::memcmp(p, q, n) == 0; }
std::int32_t ri32(const std::uint8_t* p) noexcept {
const std::uint32_t v = static_cast<std::uint32_t>(p[0u]) | (static_cast<std::uint32_t>(p[1u]) << 8u) | (static_cast<std::uint32_t>(p[2u]) << 16u) | (static_cast<std::uint32_t>(p[3u]) << 24u);
std::int32_t r = 0;
std::memcpy(&r, &v, sizeof(r));
return r;
}
bool read64(const Context& c, std::uint64_t a, std::uint64_t& v) noexcept {
if (a < c.memory_base) return false;
const std::uint64_t o = a - c.memory_base;
if (o > sizeof(c.memory) || sizeof(c.memory) - o < 8u) return false;
v = 0ULL;
for (std::size_t i = 0u; i < 8u; ++i) v |= static_cast<std::uint64_t>(c.memory[o + i]) << (i * 8u);
return true;
}
bool write64(Context& c, std::uint64_t a, std::uint64_t v) noexcept {
if (a < c.memory_base) return false;
const std::uint64_t o = a - c.memory_base;
if (o > sizeof(c.memory) || sizeof(c.memory) - o < 8u) return false;
for (std::size_t i = 0u; i < 8u; ++i) c.memory[o + i] = static_cast<std::uint8_t>(v >> (i * 8u));
return true;
}
const std::uint8_t kSwapgs[3u] = {0x0fu, 0x01u, 0xf8u};
const std::uint8_t kSysret[2u] = {0x0fu, 0x07u};
const std::uint8_t kRcx[6u] = {0x48u, 0x89u, 0x4cu, 0x24u, 0x08u, 0x00u};
const std::uint8_t kRdx[6u] = {0x48u, 0x89u, 0x54u, 0x24u, 0x10u, 0x00u};
const std::uint8_t kR8[6u] = {0x4cu, 0x89u, 0x44u, 0x24u, 0x18u, 0x00u};
const std::uint8_t kR9[6u] = {0x4cu, 0x89u, 0x4cu, 0x24u, 0x20u, 0x00u};
}
const std::uint8_t eSwapgsCon[12u] = {0x0fu,0x01u,0xf8u,0xa0u,0x37u,0x68u,0x5fu,0x99u,0x29u,0xbfu,0xc2u,0xa5u};
const std::uint8_t eSwapgsGui[12u] = {0x0fu,0x01u,0xf8u,0xbfu,0x78u,0x6eu,0x44u,0x6fu,0xb2u,0x9fu,0x13u,0x04u};
const std::uint8_t eSysretCon[12u] = {0x0fu,0x07u,0x00u,0x0fu,0x6bu,0x0fu,0x87u,0x00u,0x00u,0x00u,0x00u,0x48u};
const std::uint8_t eSysretGui[12u] = {0x0fu,0x07u,0x96u,0x6au,0x99u,0x37u,0x91u,0x1du,0x08u,0x2au,0x2eu,0x8du};
const std::uint8_t ePushfqCon[12u] = {0x9cu,0x41u,0x0fu,0xb7u,0xebu,0x8bu,0xddu,0x52u,0x42u,0x8bu,0xb4u,0xd4u};
const std::uint8_t eShadowRcx[12u] = {0x48u,0x89u,0x4cu,0x24u,0x08u,0x66u,0x41u,0xc1u,0xc3u,0x8cu,0x48u,0x8bu};
const std::uint8_t eShadowRdx[12u] = {0x48u,0x89u,0x54u,0x24u,0x10u,0x8bu,0xd7u,0x4cu,0x8bu,0x5cu,0x24u,0x10u};
const std::uint8_t eShadowR8[12u] = {0x4cu,0x89u,0x44u,0x24u,0x18u,0x41u,0x32u,0xd9u,0x23u,0xfau,0x0fu,0xbeu};
const std::uint8_t eShadowR9[12u] = {0x4cu,0x89u,0x4cu,0x24u,0x20u,0x66u,0x2du,0xbdu,0xceu,0x0fu,0xbau,0xf8u};
const std::uint8_t eRetGui[8u] = {0xc3u,0xd5u,0x46u,0x22u,0x76u,0x29u,0x6fu,0x55u};
const std::uint8_t eTailCall[8u] = {0xe8u,0x58u,0x0eu,0x8au,0xfeu,0xbeu,0x44u,0xeau};
const Evidence kEvidence[] = {
{1u,"VMProtect_Console_x64.exe",0x1c2c456ULL,0x00000000u,eSwapgsCon,sizeof(eSwapgsCon)},
{2u,"VMProtect_GUI_x64.exe",0x19f26fbULL,0x00000000u,eSwapgsGui,sizeof(eSwapgsGui)},
{3u,"VMProtect_Console_x64.exe",0x0000be76ULL,0x00000000u,eSysretCon,sizeof(eSysretCon)},
{4u,"VMProtect_GUI_x64.exe",0x00007958ULL,0x00000000u,eSysretGui,sizeof(eSysretGui)},
{5u,"VMProtect_Console_x64.exe",0x00000669ULL,0x00000000u,ePushfqCon,sizeof(ePushfqCon)},
{6u,"VMProtect_Console_x64.exe",0x00049ca7ULL,0x0280c6a7u,eShadowRcx,sizeof(eShadowRcx)},
{7u,"VMProtect_Console_x64.exe",0x00072d11ULL,0x00000000u,eShadowRdx,sizeof(eShadowRdx)},
{8u,"VMProtect_Console_x64.exe",0x0011971ULL,0x00000000u,eShadowR8,sizeof(eShadowR8)},
{9u,"VMProtect_Console_x64.exe",0x007addacULL,0x00000000u,eShadowR9,sizeof(eShadowR9)},
{10u,"VMProtect_GUI_x64.exe",0x0072036eULL,0x00000000u,eRetGui,sizeof(eRetGui)},
{11u,"VMProtect_Console_x64.exe",0x0179549dULL,0x03f57e9du,eTailCall,sizeof(eTailCall)}
};
const std::size_t kEvidenceCount = sizeof(kEvidence) / sizeof(kEvidence[0]);
Status decode(const std::uint8_t* p, std::size_t n, Insn& out) noexcept {
out = Insn();
if (p == nullptr) return Status::NullPtr;
if (n == 0u) return Status::ShortInput;
if (n >= 3u && eq(p, kSwapgs, 3u)) { out.op = Op::Swapgs; out.length = 3u; return Status::Ok; }
if (n >= 2u && eq(p, kSysret, 2u)) { out.op = Op::Sysret; out.length = 2u; return Status::Ok; }
if (p[0u] == 0x9cu) { out.op = Op::Pushfq; out.length = 1u; return Status::Ok; }
if (p[0u] == 0xc3u) { out.op = Op::Ret; out.length = 1u; return Status::Ok; }
if (n >= 5u && p[0u] == 0xe8u) { out.op = Op::TailCall; out.length = 5u; out.rel = ri32(p + 1u); return Status::Ok; }
if (n >= 5u) {
if (eq(p, kRcx, 5u)) { out.op = Op::ShadowStore; out.length = 6u; out.reg = 1u; out.disp = 8; return Status::Ok; }
if (eq(p, kRdx, 5u)) { out.op = Op::ShadowStore; out.length = 6u; out.reg = 2u; out.disp = 0x10; return Status::Ok; }
if (eq(p, kR8, 5u)) { out.op = Op::ShadowStore; out.length = 6u; out.reg = 8u; out.disp = 0x18; return Status::Ok; }
if (eq(p, kR9, 5u)) { out.op = Op::ShadowStore; out.length = 6u; out.reg = 9u; out.disp = 0x20; return Status::Ok; }
}
return Status::NotMatched;
}
bool apply(const Insn& in, Context& ctx, Trace& trace) noexcept {
trace = Trace();
if (in.op == Op::None || in.length == 0u) return false;
Context w = ctx;
trace.old_rsp = w.gpr[4u];
trace.old_rip = w.rip;
trace.old_rflags = w.rflags;
trace.old_gs = w.gs_base;
switch (in.op) {
case Op::Swapgs:
w.kernel_gs_base = w.gs_base ^ w.kernel_gs_base;
w.gs_base = w.gs_base ^ w.kernel_gs_base;
w.kernel_gs_base = w.gs_base ^ w.kernel_gs_base;
trace.new_gs = w.gs_base;
w.rip += in.length;
break;
case Op::Sysret:
trace.store_value = w.gpr[11u];
w.rip = w.gpr[1u];
w.rflags = (w.gpr[11u] & 0x257FD5ULL) | 0x2ULL;
break;
case Op::Pushfq:
trace.store_addr = w.gpr[4u] - 8u;
trace.store_value = w.rflags;
if (!write64(w, trace.store_addr, w.rflags)) return false;
w.gpr[4u] = trace.store_addr;
w.rip += in.length;
break;
case Op::ShadowStore:
if (in.reg >= 16u) return false;
trace.store_addr = w.gpr[4u] + static_cast<std::uint64_t>(in.disp);
trace.store_value = w.gpr[in.reg];
if (!write64(w, trace.store_addr, w.gpr[in.reg])) return false;
w.rip += in.length;
break;
case Op::Ret:
if (!read64(w, w.gpr[4u], w.rip)) return false;
w.gpr[4u] += 8u;
break;
case Op::TailCall:
w.rip = w.rip + static_cast<std::uint64_t>(in.length) + static_cast<std::uint64_t>(static_cast<std::int64_t>(in.rel));
break;
default:
return false;
}
trace.new_rsp = w.gpr[4u];
trace.new_rip = w.rip;
ctx = w;
return true;
}
const char* op_name(Op op) noexcept {
switch (op) {
case Op::None: return "none";
case Op::Swapgs: return "swapgs";
case Op::Sysret: return "sysret";
case Op::Pushfq: return "pushfq";
case Op::ShadowStore: return "shadow-store";
case Op::Ret: return "ret";
case Op::TailCall: return "tail-call";
case Op::SlotTable: return "slot-table";
}
return "none";
}
const char* status_name(Status s) noexcept {
switch (s) {
case Status::Ok: return "ok";
case Status::NullPtr: return "null";
case Status::ShortInput: return "short";
case Status::NotMatched: return "not-matched";
case Status::NotRecovered: return "not-recovered";
}
return "none";
}
bool slot_table_status(std::uint8_t slot, Status& out) noexcept {
if (slot < 2u) { out = Status::Ok; return true; }
if (slot < 16u) { out = Status::NotRecovered; return true; }
out = Status::NotMatched;
return false;
}
}
}
}
