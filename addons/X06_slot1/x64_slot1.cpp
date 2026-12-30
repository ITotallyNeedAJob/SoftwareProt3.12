#include "x64_slot1.hpp"
namespace vmp312 {
namespace x06 {
namespace {
const std::uint8_t e001[]{0x49u,0x89u,0x54u,0x21u,0x08u};
const std::uint8_t e002[]{0x49u,0x8bu,0x4cu,0x21u,0x08u};
const std::uint8_t e003[]{0x49u,0x8bu,0x54u,0x21u,0x08u};
const std::uint8_t e004[]{0x49u,0x8bu,0x6cu,0x21u,0x08u};
const std::uint8_t e005[]{0x4du,0x8bu,0x5cu,0x21u,0x08u};
const std::uint8_t e006[]{0x49u,0x8bu,0x51u,0x08u};
const std::uint8_t e007[]{0x49u,0x89u,0x54u,0x21u,0x08u};
const std::uint8_t e008[]{0x49u,0x8bu,0x5cu,0x21u,0x08u};
const std::uint8_t e009[]{0x4du,0x8bu,0x54u,0x21u,0x08u};
const std::uint8_t e010[]{0x49u,0x8bu,0x51u,0x08u};
const std::uint8_t e011[]{0x48u,0x89u,0x4cu,0x24u,0x08u,0x66u,0x41u,0xc1u,0xc3u,0x8cu,0x48u,0x8bu,0x4cu,0x24u,0x08u,0x48u,0xffu,0xc5u,0x49u,0x89u,0x54u,0x21u,0x08u,0x49u,0x89u,0x0cu,0x21u,0x44u,0x0fu,0xbfu,0xc7u,0x8bu,0xcdu,0x41u,0x22u,0xc3u,0x41u,0x58u,0x41u,0x58u,0xffu,0xe3u,0x48u,0x81u,0xeeu};
const char* const kRegNames[16u] = {
"RAX","RCX","RDX","RBX","RSP","RBP","RSI","RDI",
"R8","R9","R10","R11","R12","R13","R14","R15"
};
}
const SlotEvidence kSlotEvidence[] = {
{1u,"VMProtect_Console_x64.exe",0x00049cb9ULL,0x0280cbb9u,e001,sizeof(e001),SlotAccess::Store,2u,true},
{2u,"VMProtect_Console_x64.exe",0x00049c92ULL,0x0280c692u,e002,sizeof(e002),SlotAccess::Load,1u,true},
{3u,"VMProtect_Console_x64.exe",0x00038edcULL,0x027fb8dcu,e003,sizeof(e003),SlotAccess::Load,2u,true},
{4u,"VMProtect_Console_x64.exe",0x00039bb3ULL,0x027fc5b3u,e004,sizeof(e004),SlotAccess::Load,5u,true},
{5u,"VMProtect_Console_x64.exe",0x0003b43bULL,0x027fde3bu,e005,sizeof(e005),SlotAccess::Load,11u,true},
{6u,"VMProtect_Console_x64.exe",0x000283757ULL,0x02a46157u,e006,sizeof(e006),SlotAccess::Load,2u,false},
{7u,"VMProtect_GUI_x64.exe",0x001f7ba9ULL,0x035be5a9u,e007,sizeof(e007),SlotAccess::Store,2u,true},
{8u,"VMProtect_GUI_x64.exe",0x00029ab1ULL,0x033f04b1u,e008,sizeof(e008),SlotAccess::Load,3u,true},
{9u,"VMProtect_GUI_x64.exe",0x001e1301ULL,0x035a7d01u,e009,sizeof(e009),SlotAccess::Load,10u,true},
{10u,"VMProtect_GUI_x64.exe",0x00368d62ULL,0x0372f762u,e010,sizeof(e010),SlotAccess::Load,2u,false},
{11u,"VMProtect_Console_x64.exe",0x00049ca7ULL,0x0280c6a7u,e011,sizeof(e011),SlotAccess::None,0u,false}
};
const std::size_t kSlotEvidenceCount = sizeof(kSlotEvidence) / sizeof(kSlotEvidence[0]);
const char* reg_name(std::uint8_t reg) noexcept {
return reg < 16u ? kRegNames[reg] : kRegNames[0u];
}
const char* access_name(SlotAccess access) noexcept {
switch (access) {
case SlotAccess::Load: return "load";
case SlotAccess::Store: return "store";
case SlotAccess::None:
default:
return "none";
}
}
bool decode_slot1(const std::uint8_t* p, std::size_t n, SlotOp& out) noexcept {
if (p == nullptr || n < 4u) return false;
const std::uint8_t rex = p[0u];
if (rex != 0x49u && rex != 0x4du) return false;
SlotAccess access;
if (p[1u] == 0x8bu) access = SlotAccess::Load;
else if (p[1u] == 0x89u) access = SlotAccess::Store;
else return false;
const std::uint8_t modrm = p[2u];
if ((modrm & 0xc0u) != 0x40u) return false;
const std::uint8_t reg = static_cast<std::uint8_t>(
((modrm >> 3u) & 7u) | ((rex & 0x04u) != 0u ? 8u : 0u));
bool sib = false;
std::uint8_t disp = 0u;
std::uint8_t length = 0u;
if ((modrm & 7u) == 4u) {
if (n < 5u) return false;
if (p[3u] != 0x21u) return false;
disp = p[4u];
length = 5u;
sib = true;
} else if ((modrm & 7u) == 1u) {
disp = p[3u];
length = 4u;
} else {
return false;
}
if (disp != 0x08u) return false;
SlotOp r;
r.access = access;
r.status = SlotStatus::Ok;
r.slot = 1u;
r.reg = reg;
r.width_bytes = 8u;
r.length = length;
r.disp8 = disp;
r.sib = sib;
out = r;
return true;
}
bool slot_offset(std::uint8_t slot, std::uint8_t& offset) noexcept {
if (slot == 0u) {
offset = 0u;
return true;
}
if (slot == 1u) {
offset = 8u;
return true;
}
return false;
}
bool apply_slot1(const SlotOp& op, VmContext64& ctx, std::uint64_t* gprs, std::size_t gpr_count) noexcept {
if (op.status != SlotStatus::Ok || op.slot != 1u || op.width_bytes != 8u) return false;
std::uint8_t offset = 0u;
if (!slot_offset(op.slot, offset) || offset != 8u) return false;
if (gprs == nullptr || static_cast<std::size_t>(op.reg) >= gpr_count) return false;
if (op.access == SlotAccess::Store) ctx.slots[1u] = gprs[op.reg];
else if (op.access == SlotAccess::Load) gprs[op.reg] = ctx.slots[1u];
else return false;
return true;
}
}
}
