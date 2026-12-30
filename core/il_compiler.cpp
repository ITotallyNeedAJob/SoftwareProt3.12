#include <string>
#include "il_compiler.hpp"
#include <algorithm>
#include <utility>
const ILOpCode ILOpCodes[icCNT] = {
	{".byte ??", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{".byte", Pop0, Push0, ShortInlineI, Primitive, Next, false, 0},
	{".word", Pop0, Push0, InlineVar, Primitive, Next, false, 0},
	{".dword", Pop0, Push0, InlineI, Primitive, Next, false, 0},
	{".qword", Pop0, Push0, InlineI8, Primitive, Next, false, 0},
	{"", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{".byte", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{"", Pop0, Push0, InlineI, Primitive, Next, false, 0},
	{"nop", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{"break", Pop0, Push0, InlineNone, Primitive, Break, false, 0},
	{"ldarg.0", Pop0, Push1, InlineNone, Macro, Next, false, 1},
	{"ldarg.1", Pop0, Push1, InlineNone, Macro, Next, false, 1},
	{"ldarg.2", Pop0, Push1, InlineNone, Macro, Next, false, 1},
	{"ldarg.3", Pop0, Push1, InlineNone, Macro, Next, false, 1},
	{"ldloc.0", Pop0, Push1, InlineNone, Macro, Next, false, 1},
	{"ldloc.1", Pop0, Push1, InlineNone, Macro, Next, false, 1},
	{"ldloc.2", Pop0, Push1, InlineNone, Macro, Next, false, 1},
	{"ldloc.3", Pop0, Push1, InlineNone, Macro, Next, false, 1},
	{"stloc.0", Pop1, Push0, InlineNone, Macro, Next, false, -1},
	{"stloc.1", Pop1, Push0, InlineNone, Macro, Next, false, -1},
	{"stloc.2", Pop1, Push0, InlineNone, Macro, Next, false, -1},
	{"stloc.3", Pop1, Push0, InlineNone, Macro, Next, false, -1},
	{"ldarg.s", Pop0, Push1, ShortInlineVar, Macro, Next, false, 1},
	{"ldarga.s", Pop0, Pushi, ShortInlineVar, Macro, Next, false, 1},
	{"starg.s", Pop1, Push0, ShortInlineVar, Macro, Next, false, -1},
	{"ldloc.s", Pop0, Push1, ShortInlineVar, Macro, Next, false, 1},
	{"ldloca.s", Pop0, Pushi, ShortInlineVar, Macro, Next, false, 1},
	{"stloc.s", Pop1, Push0, ShortInlineVar, Macro, Next, false, -1},
	{"ldnull", Pop0, Pushref, InlineNone, Primitive, Next, false, 1},
	{"ldc.i4.m1", Pop0, Pushi, InlineNone, Macro, Next, false, 1},
	{"ldc.i4.0", Pop0, Pushi, InlineNone, Macro, Next, false, 1},
	{"ldc.i4.1", Pop0, Pushi, InlineNone, Macro, Next, false, 1},
	{"ldc.i4.2", Pop0, Pushi, InlineNone, Macro, Next, false, 1},
	{"ldc.i4.3", Pop0, Pushi, InlineNone, Macro, Next, false, 1},
	{"ldc.i4.4", Pop0, Pushi, InlineNone, Macro, Next, false, 1},
	{"ldc.i4.5", Pop0, Pushi, InlineNone, Macro, Next, false, 1},
	{"ldc.i4.6", Pop0, Pushi, InlineNone, Macro, Next, false, 1},
	{"ldc.i4.7", Pop0, Pushi, InlineNone, Macro, Next, false, 1},
	{"ldc.i4.8", Pop0, Pushi, InlineNone, Macro, Next, false, 1},
	{"ldc.i4.s", Pop0, Pushi, ShortInlineI, Macro, Next, false, 1},
	{"ldc.i4", Pop0, Pushi, InlineI, Primitive, Next, false, 1},
	{"ldc.i8", Pop0, Pushi8, InlineI8, Primitive, Next, false, 1},
	{"ldc.r4", Pop0, Pushr4, ShortInlineR, Primitive, Next, false, 1},
	{"ldc.r8", Pop0, Pushr8, InlineR, Primitive, Next, false, 1},
	{"dup", Pop1, Push1_push1, InlineNone, Primitive, Next, false, 1},
	{"pop", Pop1, Push0, InlineNone, Primitive, Next, false, -1},
	{"jmp", Pop0, Push0, InlineMethod, Primitive, Call, true, 0},
	{"call", Varpop, Varpush, InlineMethod, Primitive, Call, false, 0},
	{"calli", Varpop, Varpush, InlineSig, Primitive, Call, false, 0},
	{"ret", Varpop, Push0, InlineNone, Primitive, Return, true, 0},
	{"br.s", Pop0, Push0, ShortInlineBrTarget, Macro, Branch, true, 0},
	{"brfalse.s", Popi, Push0, ShortInlineBrTarget, Macro, Cond_Branch, false, -1},
	{"brtrue.s", Popi, Push0, ShortInlineBrTarget, Macro, Cond_Branch, false, -1},
	{"beq.s", Pop1_pop1, Push0, ShortInlineBrTarget, Macro, Cond_Branch, false, -2},
	{"bge.s", Pop1_pop1, Push0, ShortInlineBrTarget, Macro, Cond_Branch, false, -2},
	{"bgt.s", Pop1_pop1, Push0, ShortInlineBrTarget, Macro, Cond_Branch, false, -2},
	{"ble.s", Pop1_pop1, Push0, ShortInlineBrTarget, Macro, Cond_Branch, false, -2},
	{"blt.s", Pop1_pop1, Push0, ShortInlineBrTarget, Macro, Cond_Branch, false, -2},
	{"bne.un.s", Pop1_pop1, Push0, ShortInlineBrTarget, Macro, Cond_Branch, false, -2},
	{"bge.un.s", Pop1_pop1, Push0, ShortInlineBrTarget, Macro, Cond_Branch, false, -2},
	{"bgt.un.s", Pop1_pop1, Push0, ShortInlineBrTarget, Macro, Cond_Branch, false, -2},
	{"ble.un.s", Pop1_pop1, Push0, ShortInlineBrTarget, Macro, Cond_Branch, false, -2},
	{"blt.un.s", Pop1_pop1, Push0, ShortInlineBrTarget, Macro, Cond_Branch, false, -2},
	{"br", Pop0, Push0, InlineBrTarget, Primitive, Branch, true, 0},
	{"brfalse", Popi, Push0, InlineBrTarget, Primitive, Cond_Branch, false, -1},
	{"brtrue", Popi, Push0, InlineBrTarget, Primitive, Cond_Branch, false, -1},
	{"beq", Pop1_pop1, Push0, InlineBrTarget, Macro, Cond_Branch, false, -2},
	{"bge", Pop1_pop1, Push0, InlineBrTarget, Macro, Cond_Branch, false, -2},
	{"bgt", Pop1_pop1, Push0, InlineBrTarget, Macro, Cond_Branch, false, -2},
	{"ble", Pop1_pop1, Push0, InlineBrTarget, Macro, Cond_Branch, false, -2},
	{"blt", Pop1_pop1, Push0, InlineBrTarget, Macro, Cond_Branch, false, -2},
	{"bne.un", Pop1_pop1, Push0, InlineBrTarget, Macro, Cond_Branch, false, -2},
	{"bge.un", Pop1_pop1, Push0, InlineBrTarget, Macro, Cond_Branch, false, -2},
	{"bgt.un", Pop1_pop1, Push0, InlineBrTarget, Macro, Cond_Branch, false, -2},
	{"ble.un", Pop1_pop1, Push0, InlineBrTarget, Macro, Cond_Branch, false, -2},
	{"blt.un", Pop1_pop1, Push0, InlineBrTarget, Macro, Cond_Branch, false, -2},
	{"switch", Popi, Push0, InlineSwitch, Primitive, Cond_Branch, false, -1},
	{"ldind.i1", Popi, Pushi, InlineNone, Primitive, Next, false, 0},
	{"ldind.u1", Popi, Pushi, InlineNone, Primitive, Next, false, 0},
	{"ldind.i2", Popi, Pushi, InlineNone, Primitive, Next, false, 0},
	{"ldind.u2", Popi, Pushi, InlineNone, Primitive, Next, false, 0},
	{"ldind.i4", Popi, Pushi, InlineNone, Primitive, Next, false, 0},
	{"ldind.u4", Popi, Pushi, InlineNone, Primitive, Next, false, 0},
	{"ldind.i8", Popi, Pushi8, InlineNone, Primitive, Next, false, 0},
	{"ldind.i", Popi, Pushi, InlineNone, Primitive, Next, false, 0},
	{"ldind.r4", Popi, Pushr4, InlineNone, Primitive, Next, false, 0},
	{"ldind.r8", Popi, Pushr8, InlineNone, Primitive, Next, false, 0},
	{"ldind.ref", Popi, Pushref, InlineNone, Primitive, Next, false, 0},
	{"stind.ref", Popi_popi, Push0, InlineNone, Primitive, Next, false, -2},
	{"stind.i1", Popi_popi, Push0, InlineNone, Primitive, Next, false, -2},
	{"stind.i2", Popi_popi, Push0, InlineNone, Primitive, Next, false, -2},
	{"stind.i4", Popi_popi, Push0, InlineNone, Primitive, Next, false, -2},
	{"stind.i8", Popi_popi8, Push0, InlineNone, Primitive, Next, false, -2},
	{"stind.r4", Popi_popr4, Push0, InlineNone, Primitive, Next, false, -2},
	{"stind.r8", Popi_popr8, Push0, InlineNone, Primitive, Next, false, -2},
	{"add", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"sub", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"mul", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"div", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"div.un", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"rem", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"rem.un", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"and", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"or", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"xor", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"shl", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"shr", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"shr.un", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"neg", Pop1, Push1, InlineNone, Primitive, Next, false, 0},
	{"not", Pop1, Push1, InlineNone, Primitive, Next, false, 0},
	{"conv.i1", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.i2", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.i4", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.i8", Pop1, Pushi8, InlineNone, Primitive, Next, false, 0},
	{"conv.r4", Pop1, Pushr4, InlineNone, Primitive, Next, false, 0},
	{"conv.r8", Pop1, Pushr8, InlineNone, Primitive, Next, false, 0},
	{"conv.u4", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.u8", Pop1, Pushi8, InlineNone, Primitive, Next, false, 0},
	{"callvirt", Varpop, Varpush, InlineMethod, Objmodel, Call, false, 0},
	{"cpobj", Popi_popi, Push0, InlineType, Objmodel, Next, false, -2},
	{"ldobj", Popi, Push1, InlineType, Objmodel, Next, false, 0},
	{"ldstr", Pop0, Pushref, InlineString, Objmodel, Next, false, 1},
	{"newobj", Varpop, Pushref, InlineMethod, Objmodel, Call, false, 1},
	{"castclass", Popref, Pushref, InlineType, Objmodel, Next, false, 0},
	{"isinst", Popref, Pushi, InlineType, Objmodel, Next, false, 0},
	{"conv.r.un", Pop1, Pushr8, InlineNone, Primitive, Next, false, 0},
	{"unbox", Popref, Pushi, InlineType, Primitive, Next, false, 0},
	{"throw", Popref, Push0, InlineNone, Objmodel, Throw, true, -1},
	{"ldfld", Popref, Push1, InlineField, Objmodel, Next, false, 0},
	{"ldflda", Popref, Pushi, InlineField, Objmodel, Next, false, 0},
	{"stfld", Popref_pop1, Push0, InlineField, Objmodel, Next, false, -2},
	{"ldsfld", Pop0, Push1, InlineField, Objmodel, Next, false, 1},
	{"ldsflda", Pop0, Pushi, InlineField, Objmodel, Next, false, 1},
	{"stsfld", Pop1, Push0, InlineField, Objmodel, Next, false, -1},
	{"stobj", Popi_pop1, Push0, InlineType, Primitive, Next, false, -2},
	{"conv.ovf.i1.un", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.i2.un", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.i4.un", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.i8.un", Pop1, Pushi8, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.u1.un", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.u2.un", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.u4.un", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.u8.un", Pop1, Pushi8, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.i.un", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.u.un", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"box", Pop1, Pushref, InlineType, Primitive, Next, false, 0},
	{"newarr", Popi, Pushref, InlineType, Objmodel, Next, false, 0},
	{"ldlen", Popref, Pushi, InlineNone, Objmodel, Next, false, 0},
	{"ldelema", Popref_popi, Pushi, InlineType, Objmodel, Next, false, -1},
	{"ldelem.i1", Popref_popi, Pushi, InlineNone, Objmodel, Next, false, -1},
	{"ldelem.u1", Popref_popi, Pushi, InlineNone, Objmodel, Next, false, -1},
	{"ldelem.i2", Popref_popi, Pushi, InlineNone, Objmodel, Next, false, -1},
	{"ldelem.u2", Popref_popi, Pushi, InlineNone, Objmodel, Next, false, -1},
	{"ldelem.i4", Popref_popi, Pushi, InlineNone, Objmodel, Next, false, -1},
	{"ldelem.u4", Popref_popi, Pushi, InlineNone, Objmodel, Next, false, -1},
	{"ldelem.i8", Popref_popi, Pushi8, InlineNone, Objmodel, Next, false, -1},
	{"ldelem.i", Popref_popi, Pushi, InlineNone, Objmodel, Next, false, -1},
	{"ldelem.r4", Popref_popi, Pushr4, InlineNone, Objmodel, Next, false, -1},
	{"ldelem.r8", Popref_popi, Pushr8, InlineNone, Objmodel, Next, false, -1},
	{"ldelem.ref", Popref_popi, Pushref, InlineNone, Objmodel, Next, false, -1},
	{"stelem.i", Popref_popi_popi, Push0, InlineNone, Objmodel, Next, false, -3},
	{"stelem.i1", Popref_popi_popi, Push0, InlineNone, Objmodel, Next, false, -3},
	{"stelem.i2", Popref_popi_popi, Push0, InlineNone, Objmodel, Next, false, -3},
	{"stelem.i4", Popref_popi_popi, Push0, InlineNone, Objmodel, Next, false, -3},
	{"stelem.i8", Popref_popi_popi8, Push0, InlineNone, Objmodel, Next, false, -3},
	{"stelem.r4", Popref_popi_popr4, Push0, InlineNone, Objmodel, Next, false, -3},
	{"stelem.r8", Popref_popi_popr8, Push0, InlineNone, Objmodel, Next, false, -3},
	{"stelem.ref", Popref_popi_popref, Push0, InlineNone, Objmodel, Next, false, -3},
	{"ldelem", Popref_popi, Push1, InlineType, Objmodel, Next, false, -1},
	{"stelem", Popref_popi_pop1, Push0, InlineType, Objmodel, Next, false, 0},
	{"unbox.any", Popref, Push1, InlineType, Objmodel, Next, false, 0},
	{"conv.ovf.i1", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.u1", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.i2", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.u2", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.i4", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.u4", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.i8", Pop1, Pushi8, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.u8", Pop1, Pushi8, InlineNone, Primitive, Next, false, 0},
	{"refanyval", Pop1, Pushi, InlineType, Primitive, Next, false, 0},
	{"ckfinite", Pop1, Pushr8, InlineNone, Primitive, Next, false, 0},
	{"mkrefany", Popi, Push1, InlineType, Primitive, Next, false, 0},
	{"ldtoken", Pop0, Pushi, InlineTok, Primitive, Next, false, 1},
	{"conv.u2", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.u1", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.i", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.i", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"conv.ovf.u", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"add.ovf", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"add.ovf.un", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"mul.ovf", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"mul.ovf.un", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"sub.ovf", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"sub.ovf.un", Pop1_pop1, Push1, InlineNone, Primitive, Next, false, -1},
	{"endfinally", Pop0, Push0, InlineNone, Primitive, Return, true, 0},
	{"leave", Pop0, Push0, InlineBrTarget, Primitive, Branch, true, 0},
	{"leave.s", Pop0, Push0, ShortInlineBrTarget, Primitive, Branch, true, 0},
	{"stind.i", Popi_popi, Push0, InlineNone, Primitive, Next, false, -2},
	{"conv.u", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"arglist", Pop0, Pushi, InlineNone, Primitive, Next, false, 1},
	{"ceq", Pop1_pop1, Pushi, InlineNone, Primitive, Next, false, -1},
	{"cgt", Pop1_pop1, Pushi, InlineNone, Primitive, Next, false, -1},
	{"cgt.un", Pop1_pop1, Pushi, InlineNone, Primitive, Next, false, -1},
	{"clt", Pop1_pop1, Pushi, InlineNone, Primitive, Next, false, -1},
	{"clt.un", Pop1_pop1, Pushi, InlineNone, Primitive, Next, false, -1},
	{"ldftn", Pop0, Pushi, InlineMethod, Primitive, Next, false, 1},
	{"ldvirtftn", Popref, Pushi, InlineMethod, Primitive, Next, false, 0},
	{"ldarg", Pop0, Push1, InlineVar, Primitive, Next, false, 1},
	{"ldarga", Pop0, Pushi, InlineVar, Primitive, Next, false, 1},
	{"starg", Pop1, Push0, InlineVar, Primitive, Next, false, -1},
	{"ldloc", Pop0, Push1, InlineVar, Primitive, Next, false, 1},
	{"ldloca", Pop0, Pushi, InlineVar, Primitive, Next, false, 1},
	{"stloc", Pop1, Push0, InlineVar, Primitive, Next, false, -1},
	{"localloc", Popi, Pushi, InlineNone, Primitive, Next, false, 0},
	{"endfilter", Popi, Push0, InlineNone, Primitive, Return, true, -1},
	{"unaligned.", Pop0, Push0, ShortInlineI, Prefix, Meta, false, 0},
	{"volatile.", Pop0, Push0, InlineNone, Prefix, Meta, false, 0},
	{"tail.", Pop0, Push0, InlineNone, Prefix, Meta, false, 0},
	{"initobj", Popi, Push0, InlineType, Objmodel, Next, false, -1},
	{"constrained.", Pop0, Push0, InlineType, Prefix, Meta, false, 0},
	{"cpblk", Popi_popi_popi, Push0, InlineNone, Primitive, Next, false, -3},
	{"initblk", Popi_popi_popi, Push0, InlineNone, Primitive, Next, false, -3},
	{"no.", Pop0, Push0, InlineNone, Prefix, Meta, false, 0},
	{"rethrow", Pop0, Push0, InlineNone, Objmodel, Throw, true, 0},
	{"sizeof", Pop0, Pushi, InlineType, Primitive, Next, false, 1},
	{"refanytype", Pop1, Pushi, InlineNone, Primitive, Next, false, 0},
	{"readonly.", Pop0, Push0, InlineNone, Prefix, Meta, false, 0},
	{"", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{"", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{"", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{"", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{"", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{"", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{"", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{"", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{"", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{"", Pop0, Push0, InlineNone, Primitive, Next, false, 0},
	{"", Pop0, Push0, InlineNone, Primitive, Next, false, 0}
};
namespace vmpil {
uint32_t rand32(const CompileContext &ctx) {
    ctx.rngState = ctx.rngState * 0x343fdu + 0x269ec3u;
    return ctx.rngState;
}
static uint32_t rotr32(uint32_t x, unsigned n) {
    n &= 31;
    return n ? ((x >> n) | (x << (32 - n))) : x;
}
std::string ILCommand::text() const {
    return ILOpCodes[type_].name ? ILOpCodes[type_].name : "";
}
void ILVMCommand::Compile() {
    if (vm_) vm_->CompileCommand(*this);
}
void ILVMCommand::WriteToFile(std::vector<uint8_t> &out) const {
    if (!dump_.size()) return;
    for (size_t i = 0; i < dump_.size(); ++i) out.push_back(dump_[i]);
}
void ILCommand::CompileToNative() {
    const ILOpCode &opcode = ILOpCodes[type_];
    native_dump_.clear();
    switch (type_) {
    case icByte: case icWord: case icDword: case icQword: case icCase: break;
    case icNop: native_dump_.PushByte(0x00); break;
    case icBreak: native_dump_.PushByte(0x01); break;
    case icLdarg_0: native_dump_.PushByte(0x02); break;
    case icLdarg_1: native_dump_.PushByte(0x03); break;
    case icLdarg_2: native_dump_.PushByte(0x04); break;
    case icLdarg_3: native_dump_.PushByte(0x05); break;
    case icLdloc_0: native_dump_.PushByte(0x06); break;
    case icLdloc_1: native_dump_.PushByte(0x07); break;
    case icLdloc_2: native_dump_.PushByte(0x08); break;
    case icLdloc_3: native_dump_.PushByte(0x09); break;
    case icStloc_0: native_dump_.PushByte(0x0a); break;
    case icStloc_1: native_dump_.PushByte(0x0b); break;
    case icStloc_2: native_dump_.PushByte(0x0c); break;
    case icStloc_3: native_dump_.PushByte(0x0d); break;
    case icLdarg_s: native_dump_.PushByte(0x0e); break;
    case icLdarga_s: native_dump_.PushByte(0x0f); break;
    case icStarg_s: native_dump_.PushByte(0x10); break;
    case icLdloc_s: native_dump_.PushByte(0x11); break;
    case icLdloca_s: native_dump_.PushByte(0x12); break;
    case icStloc_s: native_dump_.PushByte(0x13); break;
    case icLdnull: native_dump_.PushByte(0x14); break;
    case icLdc_i4_m1: native_dump_.PushByte(0x15); break;
    case icLdc_i4_0: native_dump_.PushByte(0x16); break;
    case icLdc_i4_1: native_dump_.PushByte(0x17); break;
    case icLdc_i4_2: native_dump_.PushByte(0x18); break;
    case icLdc_i4_3: native_dump_.PushByte(0x19); break;
    case icLdc_i4_4: native_dump_.PushByte(0x1a); break;
    case icLdc_i4_5: native_dump_.PushByte(0x1b); break;
    case icLdc_i4_6: native_dump_.PushByte(0x1c); break;
    case icLdc_i4_7: native_dump_.PushByte(0x1d); break;
    case icLdc_i4_8: native_dump_.PushByte(0x1e); break;
    case icLdc_i4_s: native_dump_.PushByte(0x1f); break;
    case icLdc_i4: native_dump_.PushByte(0x20); break;
    case icLdc_i8: native_dump_.PushByte(0x21); break;
    case icLdc_r4: native_dump_.PushByte(0x22); break;
    case icLdc_r8: native_dump_.PushByte(0x23); break;
    case icDup: native_dump_.PushByte(0x25); break;
    case icPop: native_dump_.PushByte(0x26); break;
    case icJmp: native_dump_.PushByte(0x27); break;
    case icCall: native_dump_.PushByte(0x28); break;
    case icCalli: native_dump_.PushByte(0x29); break;
    case icRet: native_dump_.PushByte(0x2a); break;
    case icBr_s: native_dump_.PushByte(0x2b); break;
    case icBrfalse_s: native_dump_.PushByte(0x2c); break;
    case icBrtrue_s: native_dump_.PushByte(0x2d); break;
    case icBeq_s: native_dump_.PushByte(0x2e); break;
    case icBge_s: native_dump_.PushByte(0x2f); break;
    case icBgt_s: native_dump_.PushByte(0x30); break;
    case icBle_s: native_dump_.PushByte(0x31); break;
    case icBlt_s: native_dump_.PushByte(0x32); break;
    case icBne_un_s: native_dump_.PushByte(0x33); break;
    case icBge_un_s: native_dump_.PushByte(0x34); break;
    case icBgt_un_s: native_dump_.PushByte(0x35); break;
    case icBle_un_s: native_dump_.PushByte(0x36); break;
    case icBlt_un_s: native_dump_.PushByte(0x37); break;
    case icBr: native_dump_.PushByte(0x38); break;
    case icBrfalse: native_dump_.PushByte(0x39); break;
    case icBrtrue: native_dump_.PushByte(0x3a); break;
    case icBeq: native_dump_.PushByte(0x3b); break;
    case icBge: native_dump_.PushByte(0x3c); break;
    case icBgt: native_dump_.PushByte(0x3d); break;
    case icBle: native_dump_.PushByte(0x3e); break;
    case icBlt: native_dump_.PushByte(0x3f); break;
    case icBne_un: native_dump_.PushByte(0x40); break;
    case icBge_un: native_dump_.PushByte(0x41); break;
    case icBgt_un: native_dump_.PushByte(0x42); break;
    case icBle_un: native_dump_.PushByte(0x43); break;
    case icBlt_un: native_dump_.PushByte(0x44); break;
    case icSwitch: native_dump_.PushByte(0x45); break;
    case icLdind_i1: native_dump_.PushByte(0x46); break;
    case icLdind_u1: native_dump_.PushByte(0x47); break;
    case icLdind_i2: native_dump_.PushByte(0x48); break;
    case icLdind_u2: native_dump_.PushByte(0x49); break;
    case icLdind_i4: native_dump_.PushByte(0x4a); break;
    case icLdind_u4: native_dump_.PushByte(0x4b); break;
    case icLdind_i8: native_dump_.PushByte(0x4c); break;
    case icLdind_i: native_dump_.PushByte(0x4d); break;
    case icLdind_r4: native_dump_.PushByte(0x4e); break;
    case icLdind_r8: native_dump_.PushByte(0x4f); break;
    case icLdind_ref: native_dump_.PushByte(0x50); break;
    case icStind_ref: native_dump_.PushByte(0x51); break;
    case icStind_i1: native_dump_.PushByte(0x52); break;
    case icStind_i2: native_dump_.PushByte(0x53); break;
    case icStind_i4: native_dump_.PushByte(0x54); break;
    case icStind_i8: native_dump_.PushByte(0x55); break;
    case icStind_r4: native_dump_.PushByte(0x56); break;
    case icStind_r8: native_dump_.PushByte(0x57); break;
    case icAdd: native_dump_.PushByte(0x58); break;
    case icSub: native_dump_.PushByte(0x59); break;
    case icMul: native_dump_.PushByte(0x5a); break;
    case icDiv: native_dump_.PushByte(0x5b); break;
    case icDiv_un: native_dump_.PushByte(0x5c); break;
    case icRem: native_dump_.PushByte(0x5d); break;
    case icRem_un: native_dump_.PushByte(0x5e); break;
    case icAnd: native_dump_.PushByte(0x5f); break;
    case icOr: native_dump_.PushByte(0x60); break;
    case icXor: native_dump_.PushByte(0x61); break;
    case icShl: native_dump_.PushByte(0x62); break;
    case icShr: native_dump_.PushByte(0x63); break;
    case icShr_un: native_dump_.PushByte(0x64); break;
    case icNeg: native_dump_.PushByte(0x65); break;
    case icNot: native_dump_.PushByte(0x66); break;
    case icConv_i1: native_dump_.PushByte(0x67); break;
    case icConv_i2: native_dump_.PushByte(0x68); break;
    case icConv_i4: native_dump_.PushByte(0x69); break;
    case icConv_i8: native_dump_.PushByte(0x6a); break;
    case icConv_r4: native_dump_.PushByte(0x6b); break;
    case icConv_r8: native_dump_.PushByte(0x6c); break;
    case icConv_u4: native_dump_.PushByte(0x6d); break;
    case icConv_u8: native_dump_.PushByte(0x6e); break;
    case icCallvirt: native_dump_.PushByte(0x6f); break;
    case icCpobj: native_dump_.PushByte(0x70); break;
    case icLdobj: native_dump_.PushByte(0x71); break;
    case icLdstr: native_dump_.PushByte(0x72); break;
    case icNewobj: native_dump_.PushByte(0x73); break;
    case icCastclass: native_dump_.PushByte(0x74); break;
    case icIsinst: native_dump_.PushByte(0x75); break;
    case icConv_r_un: native_dump_.PushByte(0x76); break;
    case icUnbox: native_dump_.PushByte(0x79); break;
    case icThrow: native_dump_.PushByte(0x7a); break;
    case icLdfld: native_dump_.PushByte(0x7b); break;
    case icLdflda: native_dump_.PushByte(0x7c); break;
    case icStfld: native_dump_.PushByte(0x7d); break;
    case icLdsfld: native_dump_.PushByte(0x7e); break;
    case icLdsflda: native_dump_.PushByte(0x7f); break;
    case icStsfld: native_dump_.PushByte(0x80); break;
    case icStobj: native_dump_.PushByte(0x81); break;
    case icConv_ovf_i1_un: native_dump_.PushByte(0x82); break;
    case icConv_ovf_i2_un: native_dump_.PushByte(0x83); break;
    case icConv_ovf_i4_un: native_dump_.PushByte(0x84); break;
    case icConv_ovf_i8_un: native_dump_.PushByte(0x85); break;
    case icConv_ovf_u1_un: native_dump_.PushByte(0x86); break;
    case icConv_ovf_u2_un: native_dump_.PushByte(0x87); break;
    case icConv_ovf_u4_un: native_dump_.PushByte(0x88); break;
    case icConv_ovf_u8_un: native_dump_.PushByte(0x89); break;
    case icConv_ovf_i_un: native_dump_.PushByte(0x8a); break;
    case icConv_ovf_u_un: native_dump_.PushByte(0x8b); break;
    case icBox: native_dump_.PushByte(0x8c); break;
    case icNewarr: native_dump_.PushByte(0x8d); break;
    case icLdlen: native_dump_.PushByte(0x8e); break;
    case icLdelema: native_dump_.PushByte(0x8f); break;
    case icLdelem_i1: native_dump_.PushByte(0x90); break;
    case icLdelem_u1: native_dump_.PushByte(0x91); break;
    case icLdelem_i2: native_dump_.PushByte(0x92); break;
    case icLdelem_u2: native_dump_.PushByte(0x93); break;
    case icLdelem_i4: native_dump_.PushByte(0x94); break;
    case icLdelem_u4: native_dump_.PushByte(0x95); break;
    case icLdelem_i8: native_dump_.PushByte(0x96); break;
    case icLdelem_i: native_dump_.PushByte(0x97); break;
    case icLdelem_r4: native_dump_.PushByte(0x98); break;
    case icLdelem_r8: native_dump_.PushByte(0x99); break;
    case icLdelem_ref: native_dump_.PushByte(0x9a); break;
    case icStelem_i: native_dump_.PushByte(0x9b); break;
    case icStelem_i1: native_dump_.PushByte(0x9c); break;
    case icStelem_i2: native_dump_.PushByte(0x9d); break;
    case icStelem_i4: native_dump_.PushByte(0x9e); break;
    case icStelem_i8: native_dump_.PushByte(0x9f); break;
    case icStelem_r4: native_dump_.PushByte(0xa0); break;
    case icStelem_r8: native_dump_.PushByte(0xa1); break;
    case icStelem_ref: native_dump_.PushByte(0xa2); break;
    case icLdelem: native_dump_.PushByte(0xa3); break;
    case icStelem: native_dump_.PushByte(0xa4); break;
    case icUnbox_any: native_dump_.PushByte(0xa5); break;
    case icConv_ovf_i1: native_dump_.PushByte(0xb3); break;
    case icConv_ovf_u1: native_dump_.PushByte(0xb4); break;
    case icConv_ovf_i2: native_dump_.PushByte(0xb5); break;
    case icConv_ovf_u2: native_dump_.PushByte(0xb6); break;
    case icConv_ovf_i4: native_dump_.PushByte(0xb7); break;
    case icConv_ovf_u4: native_dump_.PushByte(0xb8); break;
    case icConv_ovf_i8: native_dump_.PushByte(0xb9); break;
    case icConv_ovf_u8: native_dump_.PushByte(0xba); break;
    case icLdtoken: native_dump_.PushByte(0xd0); break;
    case icConv_u2: native_dump_.PushByte(0xd1); break;
    case icConv_u1: native_dump_.PushByte(0xd2); break;
    case icConv_i: native_dump_.PushByte(0xd3); break;
    case icConv_ovf_i: native_dump_.PushByte(0xd4); break;
    case icConv_ovf_u: native_dump_.PushByte(0xd5); break;
    case icAdd_ovf: native_dump_.PushByte(0xd6); break;
    case icAdd_ovf_un: native_dump_.PushByte(0xd7); break;
    case icMul_ovf: native_dump_.PushByte(0xd8); break;
    case icMul_ovf_un: native_dump_.PushByte(0xd9); break;
    case icSub_ovf: native_dump_.PushByte(0xda); break;
    case icSub_ovf_un: native_dump_.PushByte(0xdb); break;
    case icEndfinally: native_dump_.PushByte(0xdc); break;
    case icLeave: native_dump_.PushByte(0xdd); break;
    case icLeave_s: native_dump_.PushByte(0xde); break;
    case icStind_i: native_dump_.PushByte(0xdf); break;
    case icConv_u: native_dump_.PushByte(0xe0); break;
    case icArglist: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x00); break;
    case icCeq: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x01); break;
    case icCgt: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x02); break;
    case icCgt_un: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x03); break;
    case icClt: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x04); break;
    case icClt_un: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x05); break;
    case icLdftn: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x06); break;
    case icLdvirtftn: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x07); break;
    case icLdarg: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x09); break;
    case icLdarga: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x0a); break;
    case icStarg: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x0b); break;
    case icLdloc: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x0c); break;
    case icLdloca: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x0d); break;
    case icStloc: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x0e); break;
    case icLocalloc: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x0f); break;
    case icEndfilter: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x11); break;
    case icUnaligned: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x12); break;
    case icVolatile: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x13); break;
    case icTail: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x14); break;
    case icInitobj: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x15); break;
    case icConstrained: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x16); break;
    case icCpblk: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x17); break;
    case icInitblk: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x18); break;
    case icNo: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x19); break;
    case icRethrow: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x1a); break;
    case icSizeof: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x1c); break;
    case icRefanytype: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x1d); break;
    case icReadonly: native_dump_.PushByte(0xfe); native_dump_.PushByte(0x1e); break;
    default: throw std::runtime_error("Runtime error at CompileToNative: " + text());
    }
    switch (opcode.operand_type) {
    case InlineNone: case InlinePhi: case Inline8: break;
    case ShortInlineI: case ShortInlineVar:
        native_dump_.PushByte(static_cast<uint8_t>(operand_value_)); break;
    case InlineVar: native_dump_.PushWord(static_cast<uint16_t>(operand_value_)); break;
    case InlineI8: case InlineR: native_dump_.PushQWord(operand_value_); break;
    case InlineSwitch: native_dump_.PushDWord(static_cast<uint32_t>(operand_value_)); break;
    case ShortInlineBrTarget:
        native_dump_.PushByte(static_cast<uint8_t>(operand_value_)); break;
    case InlineBrTarget: native_dump_.PushDWord(static_cast<uint32_t>(operand_value_)); break;
    default: native_dump_.PushDWord(static_cast<uint32_t>(operand_value_)); break;
    }
}
ILVMCommand *ILCommand::AddVMCommand(const CompileContext &ctx, ILCommandType type,
        uint64_t value, uint32_t options, uint64_t token, ILCommand *to) {
    ILVMCommand *vm = new ILVMCommand(this, type, value, token);
    vm->set_vm(ctx.vm);
    vm_commands_.push_back(vm);
    if (options & voLinkCommand) vm_links_.push_back(vm);
    if (type == icBr || type == icRet) section_options_ |= rtCloseSection;
    if (to) internal_links_.push_back(std::make_pair(vm, to));
    if ((compilation_options_ & coLockToKey) && type == icLdc_i4 &&
        (options & voNoCryptValue) == 0) {
        vm->set_crypt_command(icAdd, osDWord, ctx.productCode);
    }
    return vm;
}
void ILCommand::set_link_value(size_t index, uint64_t value) {
    if (index >= vm_links_.size()) return;
    vm_links_[index]->set_value(value);
    vm_links_[index]->Compile();
}
void ILCommand::AddCmpSection(const CompileContext &ctx, ILCommandType cmp_command) {
    ILCommandType cmp_type;
    switch (cmp_command) {
    case icBne_un: case icClt_un: case icBlt_un: case icBle_un:
    case icCgt_un: case icBgt_un: case icBge_un: cmp_type = icCmp_un; break;
    default: cmp_type = icCmp; break;
    }
#define VMC(t, v) AddVMCommand(ctx, (t), (v))
    switch (cmp_command) {
    case icCeq: case icBeq:
        VMC(icLdc_i4, 1); VMC(cmp_type, 0); VMC(icNot, 0);
        VMC(icLdc_i4, 1); VMC(icAnd, 0); break;
    case icBne_un:
        VMC(icLdc_i4, 0); VMC(cmp_type, 0);
        VMC(icLdc_i4, 1); VMC(icAnd, 0); break;
    case icClt: case icClt_un: case icBlt: case icBlt_un:
        VMC(icLdc_i4, 1); VMC(cmp_type, 0);
        VMC(icLdc_i4, 1); VMC(icShr_un, 0);
        VMC(icLdc_i4, 1); VMC(icAnd, 0); break;
    case icBle: case icBle_un:
        VMC(icLdc_i4, 1); VMC(cmp_type, 0);
        VMC(icLdc_i4, 1); VMC(icAdd, 0); VMC(icNot, 0);
        VMC(icLdc_i4, 1); VMC(icShr_un, 0);
        VMC(icLdc_i4, 1); VMC(icAnd, 0); break;
    case icCgt: case icCgt_un: case icBgt: case icBgt_un:
        VMC(icLdc_i4, static_cast<uint32_t>(-1)); VMC(cmp_type, 0);
        VMC(icNot, 0); VMC(icLdc_i4, 1); VMC(icAdd, 0);
        VMC(icLdc_i4, 1); VMC(icShr_un, 0);
        VMC(icLdc_i4, 1); VMC(icAnd, 0); break;
    case icBge: case icBge_un:
        VMC(icLdc_i4, static_cast<uint32_t>(-1)); VMC(cmp_type, 0);
        VMC(icNot, 0); VMC(icLdc_i4, 1); VMC(icShr_un, 0);
        VMC(icLdc_i4, 1); VMC(icAnd, 0); break;
    default: break;
    }
#undef VMC
}
void ILCommand::AddJmpWithFlagSection(const CompileContext &ctx, bool is_true) {
    const uint64_t bool_type = ctx.sessionKeyIndex ? ctx.sessionKeyIndex : 0x80000001ull;
    AddVMCommand(ctx, icLdc_i4, bool_type, 0, bool_type);
    AddVMCommand(ctx, icConv, 0);
    AddVMCommand(ctx, icNeg, 0);
    if (!is_true) AddVMCommand(ctx, icNot, 0);
    AddVMCommand(ctx, icLdc_i4, 0, voLinkCommand);
    AddVMCommand(ctx, icAnd, 0);
    AddVMCommand(ctx, icDup, 0);
    AddVMCommand(ctx, icLdc_i4, bool_type, 0, bool_type);
    AddVMCommand(ctx, icConv, 0);
    AddVMCommand(ctx, icNeg, 0);
    AddVMCommand(ctx, icNot, 0);
    AddVMCommand(ctx, icLdc_i4, 0, voLinkCommand);
    AddVMCommand(ctx, icAnd, 0);
    AddVMCommand(ctx, icAdd, 0);
    AddVMCommand(ctx, icBr, 0);
}
void ILCommand::AddExtSection(const CompileContext &ctx) {
    AddVMCommand(ctx, icLdc_i4, 0);
    AddVMCommand(ctx, icPop, 0);
}
void ILCommand::AddCryptorSection(const CompileContext &ctx,
        const std::vector<ValueCommand> &cryptor, bool is_decrypt) {
    if (cryptor.empty()) return;
    for (size_t i = 0; i < cryptor.size(); ++i) {
        const ValueCommand &vc = cryptor[i];
        AddVMCommand(ctx, icLdc_i4, vc.value);
        switch (vc.type(is_decrypt)) {
        case ccDec: AddVMCommand(ctx, icSub, 0); break;
        case ccInc: AddVMCommand(ctx, icAdd, 0); break;
        case ccSub: AddVMCommand(ctx, icSub, 0); break;
        case ccAdd: AddVMCommand(ctx, icAdd, 0); break;
        case ccXor: AddVMCommand(ctx, icXor, 0); break;
        default: throw std::runtime_error("invalid cryptor command");
        }
    }
}
static uint64_t element_token(unsigned element_type) {
    return 0x01000000ull | element_type;
}
static unsigned element_type_for(ILCommandType t) {
    switch (t) {
    case icLdelem_i1: case icStelem_i1: case icLdind_i1: case icStind_i1:
    case icConv_i1: case icConv_ovf_i1: case icConv_ovf_i1_un: return 0x03;
    case icLdelem_i2: case icStelem_i2: case icLdind_i2: case icStind_i2:
    case icConv_i2: case icConv_ovf_i2: case icConv_ovf_i2_un: return 0x05;
    case icLdelem_i4: case icStelem_i4: case icLdind_i4: case icStind_i4:
    case icConv_i4: case icConv_ovf_i4: case icConv_ovf_i4_un: return 0x08;
    case icLdelem_i8: case icStelem_i8: case icLdind_i8: case icStind_i8:
    case icConv_i8: case icConv_ovf_i8: case icConv_ovf_i8_un: return 0x09;
    case icLdelem_u1: case icLdind_u1: case icConv_u1:
    case icConv_ovf_u1: case icConv_ovf_u1_un: return 0x04;
    case icLdelem_u2: case icLdind_u2: case icConv_u2:
    case icConv_ovf_u2: case icConv_ovf_u2_un: return 0x06;
    case icLdelem_u4: case icLdind_u4: case icConv_u4:
    case icConv_ovf_u4: case icConv_ovf_u4_un: return 0x0a;
    case icConv_u8: case icConv_ovf_u8: case icConv_ovf_u8_un: return 0x0b;
    case icLdelem_r4: case icStelem_r4: case icLdind_r4: case icStind_r4:
    case icConv_r4: return 0x0c;
    case icLdelem_r8: case icStelem_r8: case icLdind_r8: case icStind_r8:
    case icConv_r8: case icConv_r_un: return 0x0d;
    case icLdelem_ref: case icStelem_ref: case icLdind_ref: case icStind_ref:
        return 0x1c;
    case icConv_u: case icConv_ovf_u: case icConv_ovf_u_un: return 0x18;
    default: return 0x1b;
    }
}
void ILCommand::CompileToVM(const CompileContext &ctx) {
    const uint64_t internal_token = element_token(element_type_for(type_));
    bool link0 = linked() && param() == 0;
#define VMC(t, v) AddVMCommand(ctx, (t), (v))
#define VMCT(t, v, tok) AddVMCommand(ctx, (t), (v), 0, (tok))
    switch (type_) {
    case icNop: break;
    case icLdarg: case icLdarg_s: case icLdarg_0: case icLdarg_1:
    case icLdarg_2: case icLdarg_3:
        VMC(icLdarg, param_); break;
    case icLdarga: case icLdarga_s:
        VMC(icLdarga, param_); break;
    case icStarg: case icStarg_s:
        VMC(icStarg, param_); break;
    case icLdloc: case icLdloc_s: case icLdloc_0: case icLdloc_1:
    case icLdloc_2: case icLdloc_3:
        VMC(icLdarg, param_); break;
    case icLdloca: case icLdloca_s:
        VMC(icLdarga, param_); break;
    case icStloc: case icStloc_s: case icStloc_0: case icStloc_1:
    case icStloc_2: case icStloc_3:
        VMC(icStarg, param_); break;
    case icLdc_i4_0: VMC(icLdc_i4, 0); break;
    case icLdc_i4_1: VMC(icLdc_i4, 1); break;
    case icLdc_i4_2: VMC(icLdc_i4, 2); break;
    case icLdc_i4_3: VMC(icLdc_i4, 3); break;
    case icLdc_i4_4: VMC(icLdc_i4, 4); break;
    case icLdc_i4_5: VMC(icLdc_i4, 5); break;
    case icLdc_i4_6: VMC(icLdc_i4, 6); break;
    case icLdc_i4_7: VMC(icLdc_i4, 7); break;
    case icLdc_i4_8: VMC(icLdc_i4, 8); break;
    case icLdc_i4: case icLdc_i4_s:
        AddVMCommand(ctx, icLdc_i4, operand_value_, link0 ? voLinkCommand : 0u); break;
    case icLdc_i4_m1: VMC(icLdc_i4, static_cast<uint32_t>(-1)); break;
    case icLdc_i8: VMC(icLdc_i8, operand_value_); break;
    case icLdc_r4: VMC(icLdc_r4, operand_value_); break;
    case icLdc_r8: VMC(icLdc_r8, operand_value_); break;
    case icLdnull: VMC(icLdnull, 0); break;
    case icConv_i: case icConv_u: case icConv_i1: case icConv_u1:
    case icConv_i2: case icConv_u2: case icConv_i4: case icConv_u4:
    case icConv_i8: case icConv_u8: case icConv_r4: case icConv_r8:
        VMCT(icLdc_i4, internal_token, internal_token); VMC(icConv, 0); break;
    case icConv_ovf_i: case icConv_ovf_u: case icConv_ovf_i1: case icConv_ovf_u1:
    case icConv_ovf_i2: case icConv_ovf_u2: case icConv_ovf_i4: case icConv_ovf_u4:
    case icConv_ovf_i8: case icConv_ovf_u8:
        VMCT(icLdc_i4, internal_token, internal_token); VMC(icConv_ovf, 0); break;
    case icConv_ovf_i_un: case icConv_ovf_u_un: case icConv_ovf_i1_un:
    case icConv_ovf_u1_un: case icConv_ovf_i2_un: case icConv_ovf_u2_un:
    case icConv_ovf_i4_un: case icConv_ovf_u4_un: case icConv_ovf_i8_un:
    case icConv_ovf_u8_un: case icConv_r_un:
        VMCT(icLdc_i4, internal_token, internal_token); VMC(icConv_ovf_un, 0); break;
    case icRem: VMC(icRem, 0); break;
    case icRem_un: VMC(icRem_un, 0); break;
    case icAdd: VMC(icAdd, 0); break;
    case icSub: VMC(icSub, 0); break;
    case icDiv: VMC(icDiv, 0); break;
    case icDiv_un: VMC(icDiv_un, 0); break;
    case icMul: VMC(icMul, 0); break;
    case icAnd: VMC(icAnd, 0); break;
    case icOr: VMC(icOr, 0); break;
    case icXor: VMC(icXor, 0); break;
    case icShl: VMC(icShl, 0); break;
    case icShr: VMC(icShr, 0); break;
    case icShr_un: VMC(icShr_un, 0); break;
    case icNeg: VMC(icNeg, 0); break;
    case icNot: VMC(icNot, 0); break;
    case icAdd_ovf: VMC(icAdd_ovf, 0); break;
    case icAdd_ovf_un: VMC(icAdd_ovf_un, 0); break;
    case icMul_ovf: VMC(icMul_ovf, 0); break;
    case icMul_ovf_un: VMC(icMul_ovf_un, 0); break;
    case icSub_ovf: VMC(icSub_ovf, 0); break;
    case icSub_ovf_un: VMC(icSub_ovf_un, 0); break;
    case icCeq: AddCmpSection(ctx, icCeq); break;
    case icClt: AddCmpSection(ctx, icClt); break;
    case icClt_un: AddCmpSection(ctx, icClt_un); break;
    case icCgt: AddCmpSection(ctx, icCgt); break;
    case icCgt_un: AddCmpSection(ctx, icCgt_un); break;
    case icCall:
        if (section_options_ & rtLinkedFrom) {
            AddVMCommand(ctx, icLdc_i4, 0, voLinkCommand); VMC(icCallvm, 0);
        } else { VMCT(icLdc_i4, operand_value_, token_); VMC(icCall, 0); }
        break;
    case icCallvirt:
        if (section_options_ & rtLinkedFrom) {
            AddVMCommand(ctx, icLdc_i4, 0, voLinkCommand); VMC(icCallvmvirt, 0);
        } else { VMCT(icLdc_i4, operand_value_, token_); VMC(icCallvirt, 0); }
        break;
    case icNewobj: VMCT(icLdc_i4, operand_value_, token_); VMC(icNewobj, 0); break;
    case icNewarr: VMCT(icLdc_i4, operand_value_, token_); VMC(icNewarr, 0); break;
    case icInitobj: VMCT(icLdc_i4, operand_value_, token_); VMC(icInitobj, 0); break;
    case icConstrained: VMCT(icLdc_i4, operand_value_, token_); VMC(icConstrained, 0); break;
    case icStelem_i: case icStelem_i1: case icStelem_i2: case icStelem_i4:
    case icStelem_i8: case icStelem_r4: case icStelem_r8: case icStelem_ref:
        VMCT(icLdc_i4, internal_token, internal_token); VMC(icStelem_ref, 0); break;
    case icStelem: VMCT(icLdc_i4, operand_value_, token_); VMC(icStelem_ref, 0); break;
    case icLdelem_i: case icLdelem_i1: case icLdelem_u1: case icLdelem_i2:
    case icLdelem_u2: case icLdelem_i4: case icLdelem_u4: case icLdelem_i8:
    case icLdelem_r4: case icLdelem_r8: case icLdelem_ref:
        VMCT(icLdc_i4, internal_token, internal_token); VMC(icLdelem_ref, 0); break;
    case icLdelem: VMCT(icLdc_i4, operand_value_, token_); VMC(icLdelem_ref, 0); break;
    case icLdelema: VMC(icLdelema, 0); break;
    case icLdlen: VMC(icLdlen, 0); break;
    case icLdfld: VMCT(icLdc_i4, operand_value_, token_); VMC(icLdfld, 0); break;
    case icLdsfld: VMC(icLdnull, 0); VMCT(icLdc_i4, operand_value_, token_); VMC(icLdfld, 0); break;
    case icLdflda: VMCT(icLdc_i4, operand_value_, token_); VMC(icLdflda, 0); break;
    case icLdsflda: VMC(icLdnull, 0); VMCT(icLdc_i4, operand_value_, token_); VMC(icLdflda, 0); break;
    case icStfld: VMCT(icLdc_i4, operand_value_, token_); VMC(icStfld, 0); break;
    case icStsfld: VMCT(icLdc_i4, operand_value_, token_); VMC(icStsfld, 0); break;
    case icLdstr: VMCT(icLdc_i4, operand_value_, token_); VMC(icLdstr, 0); break;
    case icLdftn: VMCT(icLdc_i4, operand_value_, token_); VMC(icLdftn, 0); break;
    case icLdvirtftn: VMCT(icLdc_i4, operand_value_, token_); VMC(icLdvirtftn, 0); break;
    case icStind_i: case icStind_i1: case icStind_i2: case icStind_i4:
    case icStind_i8: case icStind_r4: case icStind_r8: case icStind_ref:
        VMCT(icLdc_i4, internal_token, internal_token); VMC(icStind_ref, 0); break;
    case icStobj: VMCT(icLdc_i4, operand_value_, token_); VMC(icStind_ref, 0); break;
    case icLdind_i: case icLdind_i1: case icLdind_i2: case icLdind_i4:
    case icLdind_i8: case icLdind_u1: case icLdind_u2: case icLdind_u4:
    case icLdind_r4: case icLdind_r8: case icLdind_ref:
        VMCT(icLdc_i4, internal_token, internal_token); VMC(icLdind_ref, 0); break;
    case icLdobj: VMCT(icLdc_i4, operand_value_, token_); VMC(icLdind_ref, 0); break;
    case icPop: VMC(icPop, 0); break;
    case icDup: VMC(icDup, 0); break;
    case icBox: VMCT(icLdc_i4, operand_value_, token_); VMC(icBox, 0); break;
    case icUnbox: VMCT(icLdc_i4, operand_value_, token_); VMC(icUnbox, 0); break;
    case icUnbox_any: VMCT(icLdc_i4, operand_value_, token_); VMC(icUnbox_any, 0); break;
    case icLdtoken: VMCT(icLdc_i4, operand_value_, token_); VMC(icLdtoken, 0); break;
    case icBr: case icBr_s:
        AddVMCommand(ctx, icLdc_i4, 0, voLinkCommand); VMC(icBr, 0); break;
    case icBeq: case icBeq_s: AddCmpSection(ctx, icBeq); AddJmpWithFlagSection(ctx, true); break;
    case icBne_un: case icBne_un_s: AddCmpSection(ctx, icBne_un); AddJmpWithFlagSection(ctx, true); break;
    case icBlt: case icBlt_s: AddCmpSection(ctx, icBlt); AddJmpWithFlagSection(ctx, true); break;
    case icBlt_un: case icBlt_un_s: AddCmpSection(ctx, icBlt_un); AddJmpWithFlagSection(ctx, true); break;
    case icBle: case icBle_s: AddCmpSection(ctx, icBle); AddJmpWithFlagSection(ctx, true); break;
    case icBle_un: case icBle_un_s: AddCmpSection(ctx, icBle_un); AddJmpWithFlagSection(ctx, true); break;
    case icBgt: case icBgt_s: AddCmpSection(ctx, icBgt); AddJmpWithFlagSection(ctx, true); break;
    case icBgt_un: case icBgt_un_s: AddCmpSection(ctx, icBgt_un); AddJmpWithFlagSection(ctx, true); break;
    case icBge: case icBge_s: AddCmpSection(ctx, icBge); AddJmpWithFlagSection(ctx, true); break;
    case icBge_un: case icBge_un_s: AddCmpSection(ctx, icBge_un); AddJmpWithFlagSection(ctx, true); break;
    case icBrtrue: case icBrtrue_s: AddJmpWithFlagSection(ctx, true); break;
    case icBrfalse: case icBrfalse_s: AddJmpWithFlagSection(ctx, false); break;
    case icLeave: case icLeave_s:
        VMC(icLdc_i4, static_cast<uint32_t>(operand_value_ - ctx.imageBase));
        AddVMCommand(ctx, icLdc_i4, 0, voLinkCommand); VMC(icLeave, 0); break;
    case icSwitch:
        VMC(icDup, 0); VMC(icLdc_i4, operand_value_);
        AddCmpSection(ctx, icBlt_un); AddJmpWithFlagSection(ctx, true);
        AddVMCommand(ctx, icPop, 0, voLinkCommand);
        AddVMCommand(ctx, icLdc_i4, 0, voLinkCommand); VMC(icBr, 0);
        AddVMCommand(ctx, icLdc_i4, 2, voLinkCommand); VMC(icShl, 0);
        AddVMCommand(ctx, icLdc_i4, 0, voLinkCommand); VMC(icAdd, 0);
        VMC(icLdmem_i4, 0); VMC(icBr, 0); break;
    case icCase: AddVMCommand(ctx, icDword, 0, voLinkCommand); break;
    case icEndfinally: VMC(icEndfinally, 0); break;
    case icEndfilter: VMC(icEndfilter, 0); break;
    case icRet:
        if (operand_value_) { VMCT(icLdc_i4, operand_value_, token_); VMC(icBox, 0); }
        else VMC(icLdnull, 0);
        VMC(icLdc_i4, 0);
        if ((ctx.flags & cpMemoryProtection) && !(section_options_ & rtLinkedFrom)) {
            ILVMCommand *c = VMC(icLdc_i4, 0);
            (void)c;
            VMC(icCallvm, 0);
            VMC(icLdc_i4, rand32(ctx));
            VMC(icAdd, 0);
            VMC(icLdc_i4, ctx.crcTableCount);
            VMC(icRem_un, 0);
            VMC(icLdc_i4, ctx.crcInfoPodSize);
            VMC(icMul, 0);
            VMC(icLdc_i4, ctx.crcTableAddress);
            VMC(icAdd, 0);
            VMC(icStarg, param_);
            VMC(icLdarg, param_);
            VMC(icLdc_i4, ctx.crcInfoSizeOff);
            VMC(icAdd, 0); VMC(icLdmem_i4, 0);
            AddCryptorSection(ctx, std::vector<ValueCommand>(), true);
            VMC(icLdarg, param_);
            VMC(icLdc_i4, ctx.crcInfoHashOff);
            VMC(icAdd, 0); VMC(icLdmem_i4, 0);
            VMC(icAdd, 0); VMC(icAdd, 0);
        }
        VMC(icBr, 0); break;
    case icThrow: VMC(icThrow, 0); break;
    case icRethrow: VMC(icRethrow, 0); break;
    case icCastclass: VMCT(icLdc_i4, operand_value_, token_); VMC(icCastclass, 0); break;
    case icIsinst: VMCT(icLdc_i4, operand_value_, token_); VMC(icIsinst, 0); break;
    case icCkfinite: VMC(icCkfinite, 0); break;
    case icLocalloc: VMC(icLocalloc, 0); break;
    case icSizeof: VMCT(icLdc_i4, operand_value_, token_); VMC(icSizeof, 0); break;
    default: throw std::runtime_error("Runtime error at CompileToVM: " + text());
    }
#undef VMC
#undef VMCT
}
ILOpcodeInfo::ILOpcodeInfo(ILOpcodeList *owner, ILCommandType type, uint64_t entry)
    : IObject(), owner_(owner), command_type_(type), entry_(entry), opcode_(0) {}
ILOpcodeInfo::~ILOpcodeInfo() {}
ILOpcodeList::~ILOpcodeList() { for (size_t i = 0; i < items_.size(); ++i) { delete items_[i]; } }
ILOpcodeInfo *ILOpcodeList::Add(ILCommandType type, uint64_t entry) {
    ILOpcodeInfo *op = new ILOpcodeInfo(this, type, entry);
    items_.push_back(op);
    return op;
}
ILOpcodeInfo *ILOpcodeList::GetOpcodeInfo(ILCommandType type) const {
    for (size_t i = 0; i < items_.size(); ++i)
        if (items_[i]->command_type() == type) return items_[i];
    return nullptr;
}
void ILVirtualMachine::Init(const std::vector<ILCommandType> &supported) {
    for (size_t i = 0; i < supported.size(); ++i)
        opcode_list_.Add(supported[i], element_token(0x100u + static_cast<unsigned>(supported[i])));
    const size_t c = opcode_list_.count();
    for (size_t i = 0; i < opcode_list_.count(); ++i) {
        size_t j = static_cast<size_t>(rand32(ctx_)) % c;
        opcode_list_.SwapObjects(i, j);
    }
    while (opcode_list_.count() < 0x100) {
        size_t j = static_cast<size_t>(rand32(ctx_)) % opcode_list_.count();
        ILOpcodeInfo *op = opcode_list_.item(j);
        opcode_list_.Add(op->command_type(), op->entry());
    }
    opcode_stack_.clear(); opcode_pos_.clear();
    for (size_t i = 0; i < opcode_list_.count(); ++i) {
        ILOpcodeInfo *op = opcode_list_.item(i);
        op->set_opcode(static_cast<uint8_t>(i));
        opcode_stack_[op->Key()].push_back(op);
        opcode_pos_[op->Key()] = 0;
    }
}
ILOpcodeInfo *ILVirtualMachine::GetOpcode(ILCommandType type) {
    auto it = opcode_stack_.find(static_cast<uint64_t>(type));
    if (it == opcode_stack_.end() || it->second.empty()) return nullptr;
    std::vector<ILOpcodeInfo *> &q = it->second;
    size_t &pos = opcode_pos_[static_cast<uint64_t>(type)];
    ILOpcodeInfo *res = q[pos++ % q.size()];
    return res;
}
static void EncryptBuffer(uint32_t *buffer, uint64_t key) {
    uint32_t key0 = static_cast<uint32_t>(key >> 32);
    uint32_t key1 = static_cast<uint32_t>(key);
    buffer[0] = rotr32(buffer[0] - key0, 7) ^ key1;
    buffer[1] = rotr32(buffer[1] - key0, 11) ^ key1;
    buffer[2] = rotr32(buffer[2] - key0, 17) ^ key1;
    buffer[3] = rotr32(buffer[3] - key0, 23) ^ key1;
}
void ILVirtualMachine::CompileCommand(ILVMCommand &vm_command) {
    Data dump;
    ILOpcodeInfo *opcode = nullptr;
    uint64_t value = vm_command.value();
    if (vm_command.crypt_command() == icAdd) {
        uint32_t crypted_value[4];
        for (size_t i = 0; i < 4; ++i) crypted_value[i] = rand32(ctx_);
        switch (vm_command.crypt_size()) {
        case osDWord: crypted_value[3] = static_cast<uint32_t>(value); break;
        case osQWord: std::memcpy(&crypted_value[2], &value, sizeof(uint64_t)); break;
        default: break;
        }
        uint32_t dw = 0;
        for (size_t i = 1; i < 4; ++i) dw += crypted_value[i];
        crypted_value[0] = 0u - dw;
        EncryptBuffer(crypted_value, vm_command.crypt_key());
        ILVMCommand *link_command = vm_command.link_command();
        for (size_t i = 3; i > 0; --i) {
            if (!link_command) break;
            link_command->set_value(crypted_value[i - 1]);
            link_command->Compile();
            link_command = link_command->link_command();
        }
        value = crypted_value[3];
    }
    switch (vm_command.command_type()) {
    case icLdarg: case icLdarga: case icStarg:
    case icLdloc: case icLdloca: case icStloc:
        opcode = GetOpcode(vm_command.command_type());
        dump.PushWord(static_cast<uint16_t>(vm_command.value()));
        break;
    case icLdc_i4:
        opcode = GetOpcode(vm_command.command_type());
        dump.PushDWord(static_cast<uint32_t>(value)); break;
    case icLdc_i8:
        opcode = GetOpcode(vm_command.command_type());
        dump.PushQWord(value); break;
    case icLdc_r4:
        opcode = GetOpcode(vm_command.command_type());
        dump.PushDWord(static_cast<uint32_t>(value)); break;
    case icLdc_r8:
        opcode = GetOpcode(vm_command.command_type());
        dump.PushQWord(value); break;
    case icByte: dump.PushByte(static_cast<uint8_t>(vm_command.value())); break;
    case icWord: dump.PushWord(static_cast<uint16_t>(vm_command.value())); break;
    case icDword: dump.PushDWord(static_cast<uint32_t>(vm_command.value())); break;
    case icQword: dump.PushQWord(vm_command.value()); break;
    default: opcode = GetOpcode(vm_command.command_type()); break;
    }
    if (opcode) dump.InsertByte(0, opcode->opcode());
    else if (!vm_command.is_data())
        throw std::runtime_error("Runtime error at CompileToVM: " +
                                 std::string(ILOpCodes[vm_command.command_type()].name));
    vm_command.set_dump(dump);
}
void ILVirtualMachineProcessor::InitCommands(const CompileContext &ctx,
        const std::vector<ILCommandType> &supported) {
    (void)ctx;
    for (size_t i = 0; i < supported.size(); ++i) {
        ILOpcodeInfo *info = vm_->opcode_item(i < vm_->opcode_count() ? i : 0);
        ILCommand *c1 = new ILCommand(icLdc_i4, info ? info->opcode() : 0);
        ILCommand *c2 = new ILCommand(icLdftn, info ? info->entry() : 0);
        c1->CompileToNative();
        c2->CompileToNative();
        commands_.push_back(c1);
        commands_.push_back(c2);
    }
}
void ILFunction::CompileToVM(const std::vector<uint64_t> &param_types,
        uint64_t return_type, const std::vector<uint64_t> &local_types) {
    const size_t prologue_start = commands_.size();
    if (!param_types.empty()) {
        AddCommand(icLdc_i4, param_types.size());
        AddCommand(icNewarr, 0x1c                          );
        for (size_t i = 0; i < param_types.size(); ++i) {
            ILCommand *dup = AddCommand(icDup, 0);
            (void)dup;
            switch (i) {
            case 0: AddCommand(icLdc_i4_0, 0); break;
            case 1: AddCommand(icLdc_i4_1, 0); break;
            case 2: AddCommand(icLdc_i4_2, 0); break;
            case 3: AddCommand(icLdc_i4_3, 0); break;
            case 4: AddCommand(icLdc_i4_4, 0); break;
            case 5: AddCommand(icLdc_i4_5, 0); break;
            case 6: AddCommand(icLdc_i4_6, 0); break;
            case 7: AddCommand(icLdc_i4_7, 0); break;
            case 8: AddCommand(icLdc_i4_8, 0); break;
            default: AddCommand(icLdc_i4, i); break;
            }
            switch (i) {
            case 0: AddCommand(icLdarg_0, 0); break;
            case 1: AddCommand(icLdarg_1, 0); break;
            case 2: AddCommand(icLdarg_2, 0); break;
            case 3: AddCommand(icLdarg_3, 0); break;
            default: AddCommand(icLdarg_s, i); break;
            }
            AddCommand(icBox, param_types[i]);
            AddCommand(icStelem_ref, 0);
        }
        AddCommand(icStloc_0, 0);
    }
    AddCommand(icNewobj, 0x80000001ull);
    AddCommand(param_types.empty() ? icLdnull : icLdloc_0, 0);
    AddCommand(icLdc_i4, 0);
    AddCommand(icCall, 0x80000002ull);
    if (!return_type) AddCommand(icPop, 0);
    std::vector<uint64_t> arg_list = param_types;
    arg_list.insert(arg_list.end(), local_types.begin(), local_types.end());
    for (size_t i = 0; i < arg_list.size(); ++i) {
        size_t j = static_cast<size_t>(rand32(ctx_)) % arg_list.size();
        std::swap(arg_list[i], arg_list[j]);
    }
    for (size_t j = 0; j < arg_list.size(); ++j) {
        bool is_param = j < param_types.size();
        size_t index = is_param ? j : j - param_types.size();
        AddCommand(icDup, 0);
        AddCommand(icLdc_i4, index);
        AddCommand(icLdelema, 0);
        AddCommand(icLdc_i4, arg_list[j]);
        AddCommand(icInitarg, 0);
        if (is_param) param_map_[static_cast<uint32_t>(index)] = static_cast<uint32_t>(j);
        else variable_map_[static_cast<uint32_t>(index)] = static_cast<uint32_t>(j);
    }
    if ((ctx_.flags & cpMemoryProtection)) {
        uint32_t temp = static_cast<uint32_t>(arg_list.size());
        AddCommand(icLdnull, 0);
        AddCommand(icDup, 0);
        AddCommand(icLdc_i4, 0x08         );
        AddCommand(icInitarg, 0);
        param_map_[0xffffffffu] = temp;
    }
    AddCommand(icPop, 0);
    for (size_t i = prologue_start; i < commands_.size(); ++i)
        commands_[i]->set_native_only(true);
    for (size_t i = 0; i < commands_.size(); ++i) {
        ILCommand *c = commands_[i];
        if (c->native_only()) continue;
        if (c->type() == icRet && return_type) c->set_operand_value(return_type);
        switch (c->type()) {
        case icLdloc: case icLdloc_s: case icLdloca: case icLdloca_s:
        case icStloc: case icStloc_s: {
            uint32_t idx = static_cast<uint32_t>(c->operand_value());
            auto it = variable_map_.find(idx);
            if (it != variable_map_.end()) c->set_param(it->second);
            break;
        }
        case icLdarg: case icLdarg_s: case icLdarga: case icLdarga_s: {
            uint32_t idx = static_cast<uint32_t>(c->operand_value());
            auto it = param_map_.find(idx);
            if (it != param_map_.end()) c->set_param(it->second);
            break;
        }
        default: break;
        }
        c->CompileToVM(ctx_);
        for (size_t k = 0; k < c->vm_count(); ++k)
            bytecode_.push_back(c->vm_item(k));
    }
}
}
