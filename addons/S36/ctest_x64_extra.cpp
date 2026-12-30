#include "x64_extra.hpp"
#include <cstdio>
#include <cstring>
using namespace vmp312::x64::extra;
namespace {
int g_checks = 0;
int g_failures = 0;
#define CHECK(x) do { ++g_checks; bool ok = static_cast<bool>(x); if (!ok) { std::printf("FAIL %d: %s\n", __LINE__, #x); ++g_failures; } } while (0)
void put64(Context& c, std::uint64_t a, std::uint64_t v) {
for (std::size_t i = 0u; i < 8u; ++i) c.memory[static_cast<std::size_t>(a - c.memory_base) + i] = static_cast<std::uint8_t>(v >> (i * 8u));
}
std::uint64_t get64(const Context& c, std::uint64_t a) {
std::uint64_t v = 0ULL;
for (std::size_t i = 0u; i < 8u; ++i) v |= static_cast<std::uint64_t>(c.memory[static_cast<std::size_t>(a - c.memory_base) + i]) << (i * 8u);
return v;
}
void t_evidence() {
CHECK(kEvidenceCount == 11u);
for (std::size_t i = 0u; i < kEvidenceCount; ++i) {
CHECK(kEvidence[i].bytes != nullptr);
CHECK(kEvidence[i].size > 0u);
CHECK(kEvidence[i].file != nullptr);
}
}
void t_decode() {
Insn in;
CHECK(decode(nullptr, 4u, in) == Status::NullPtr);
CHECK(decode(eSwapgsCon, 0u, in) == Status::ShortInput);
CHECK(decode(eSwapgsCon, 12u, in) == Status::Ok && in.op == Op::Swapgs && in.length == 3u);
CHECK(decode(eSwapgsGui, 12u, in) == Status::Ok && in.op == Op::Swapgs);
CHECK(decode(eSysretCon, 12u, in) == Status::Ok && in.op == Op::Sysret && in.length == 2u);
CHECK(decode(eSysretGui, 12u, in) == Status::Ok && in.op == Op::Sysret);
CHECK(decode(ePushfqCon, 12u, in) == Status::Ok && in.op == Op::Pushfq && in.length == 1u);
CHECK(decode(eShadowRcx, 12u, in) == Status::Ok && in.op == Op::ShadowStore && in.reg == 1u && in.disp == 8);
CHECK(decode(eShadowRdx, 12u, in) == Status::Ok && in.op == Op::ShadowStore && in.reg == 2u && in.disp == 0x10);
CHECK(decode(eShadowR8, 12u, in) == Status::Ok && in.op == Op::ShadowStore && in.reg == 8u && in.disp == 0x18);
CHECK(decode(eShadowR9, 12u, in) == Status::Ok && in.op == Op::ShadowStore && in.reg == 9u && in.disp == 0x20);
CHECK(decode(eRetGui, 8u, in) == Status::Ok && in.op == Op::Ret && in.length == 1u);
CHECK(decode(eTailCall, 8u, in) == Status::Ok && in.op == Op::TailCall && in.length == 5u && in.rel == -24506792);
const std::uint8_t junk[4u] = {0x90u, 0x90u, 0x90u, 0x90u};
CHECK(decode(junk, sizeof(junk), in) == Status::NotMatched);
CHECK(std::strcmp(op_name(Op::Swapgs), "swapgs") == 0);
CHECK(std::strcmp(status_name(Status::NotRecovered), "not-recovered") == 0);
}
void t_swapgs() {
Insn in;
CHECK(decode(eSwapgsCon, 12u, in) == Status::Ok);
Context c;
c.gs_base = 0x1000ULL;
c.kernel_gs_base = 0x2000ULL;
Trace tr;
CHECK(apply(in, c, tr));
CHECK(c.gs_base == 0x2000ULL && c.kernel_gs_base == 0x1000ULL);
CHECK(tr.old_gs == 0x1000ULL && tr.new_gs == 0x2000ULL);
CHECK(c.rip == 3u);
}
void t_sysret() {
Insn in;
CHECK(decode(eSysretCon, 12u, in) == Status::Ok);
Context c;
c.gpr[1u] = 0x401000ULL;
c.gpr[11u] = 0x247ULL;
Trace tr;
CHECK(apply(in, c, tr));
CHECK(c.rip == 0x401000ULL);
CHECK(c.rflags == 0x247ULL);
CHECK(tr.store_value == 0x247ULL);
}
void t_pushfq() {
Insn in;
CHECK(decode(ePushfqCon, 12u, in) == Status::Ok);
Context c;
c.memory_base = 0x1000ULL;
c.gpr[4u] = 0x1100ULL;
c.rflags = 0x246ULL;
Trace tr;
CHECK(apply(in, c, tr));
CHECK(c.gpr[4u] == 0x10f8ULL);
CHECK(tr.store_addr == 0x10f8ULL && tr.store_value == 0x246ULL);
CHECK(get64(c, 0x10f8ULL) == 0x246ULL);
CHECK(c.rip == 1u);
}
void t_shadow() {
const std::uint8_t* arr[4u] = {eShadowRcx, eShadowRdx, eShadowR8, eShadowR9};
const std::uint8_t reg[4u] = {1u, 2u, 8u, 9u};
const std::int64_t disp[4u] = {8, 0x10, 0x18, 0x20};
for (std::size_t i = 0u; i < 4u; ++i) {
Insn in;
CHECK(decode(arr[i], 12u, in) == Status::Ok && in.op == Op::ShadowStore);
Context c;
c.memory_base = 0x1000ULL;
c.gpr[4u] = 0x1100ULL;
c.gpr[reg[i]] = 0xDEADBEEF00000000ULL + i;
Trace tr;
CHECK(apply(in, c, tr));
CHECK(tr.store_addr == 0x1100ULL + static_cast<std::uint64_t>(disp[i]));
CHECK(get64(c, tr.store_addr) == c.gpr[reg[i]]);
CHECK(c.gpr[4u] == 0x1100ULL);
CHECK(c.rip == 6u);
}
}
void t_ret() {
Insn in;
CHECK(decode(eRetGui, 8u, in) == Status::Ok);
Context c;
c.memory_base = 0x1000ULL;
c.gpr[4u] = 0x1100ULL;
put64(c, 0x1100ULL, 0x49ff14ULL);
Trace tr;
CHECK(apply(in, c, tr));
CHECK(c.rip == 0x49ff14ULL && c.gpr[4u] == 0x1108ULL);
}
void t_tailcall() {
Insn in;
CHECK(decode(eTailCall, 8u, in) == Status::Ok);
Context c;
c.rip = 0x179549dULL;
Trace tr;
CHECK(apply(in, c, tr));
CHECK(c.rip == 0x362faULL);
CHECK(tr.new_rip == 0x362faULL);
}
void t_slots() {
Status s = Status::NotMatched;
CHECK(slot_table_status(0u, s) && s == Status::Ok);
CHECK(slot_table_status(1u, s) && s == Status::Ok);
for (std::uint8_t i = 2u; i < 16u; ++i) CHECK(slot_table_status(i, s) && s == Status::NotRecovered);
CHECK(!slot_table_status(16u, s) && s == Status::NotMatched);
}
}
int main() {
std::printf("x64_extra KAT\n");
t_evidence();
t_decode();
t_swapgs();
t_sysret();
t_pushfq();
t_shadow();
t_ret();
t_tailcall();
t_slots();
std::printf("checks=%d failures=%d\n", g_checks, g_failures);
return g_failures == 0 ? 0 : 1;
}
