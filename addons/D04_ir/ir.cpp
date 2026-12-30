#include "ir.hpp"
#include <iomanip>
#include <sstream>
namespace d04{
namespace{
std::string hex8(unsigned int v){std::ostringstream o;o<<std::hex<<std::setfill('0')<<std::setw(2)<<v;return o.str();}
std::string hex32(std::uint32_t v){std::ostringstream o;o<<std::hex<<std::setfill('0')<<std::setw(8)<<v;return o.str();}
std::string hex16(std::uint32_t v){std::ostringstream o;o<<std::hex<<std::setfill('0')<<std::setw(4)<<v;return o.str();}
std::string hexn(std::uint32_t v){std::ostringstream o;o<<std::hex<<v;return o.str();}
unsigned int slot_of(const SourceInsn&s)noexcept{return s.operand_size>=1u?s.operand[0]:0u;}
std::uint32_t imm32_of(const SourceInsn&s)noexcept{if(s.operand_size<4u)return 0u;return std::uint32_t(s.operand[0])|(std::uint32_t(s.operand[1])<<8u)|(std::uint32_t(s.operand[2])<<16u)|(std::uint32_t(s.operand[3])<<24u);}
std::uint32_t imm16_of(const SourceInsn&s)noexcept{if(s.operand_size<2u)return 0u;return std::uint32_t(s.operand[0])|(std::uint32_t(s.operand[1])<<8u);}
Operand none(){return Operand{};}
Operand slot(unsigned int n){Operand o;o.kind=Kind::Slot;o.type=Ty::I32;o.a=n;return o;}
Operand stack(unsigned int n){Operand o;o.kind=Kind::Stack;o.type=Ty::I32;o.a=n;return o;}
Operand immediate(std::uint32_t v){Operand o;o.kind=Kind::Imm;o.type=Ty::I32;o.a=v;return o;}
Operand vreg(unsigned int n,Ty t){Operand o;o.kind=Kind::Reg;o.type=t;o.a=n;return o;}
Operand mem(Operand base){Operand o;o.kind=Kind::Mem;o.type=Ty::I32;o.a=base.a;o.b=base.b;o.name=base.name;return o;}
Operand fsym(const char* n){Operand o;o.kind=Kind::Sym;o.type=Ty::Ptr;o.name=n;return o;}
Insn base_insn(const SourceInsn&s,const SemEntry&e,const std::string&d){Insn i;i.bc_rva=s.bc_rva;i.source_opcode=s.opcode;i.handler_rva=s.handler_rva;i.mnemonic=e.mnemonic;i.dialect=d;return i;}
void fill(Insn&i,Op op,Operand d,Operand x,Operand y,Ty t,bool r,std::uint8_t aux=0){i.op=op;i.type=t;i.dst=d;i.x=x;i.y=y;i.resolved=r;i.aux=aux;}
void emit_b01(Insn&i,const SourceInsn&s){const std::string&m=i.mnemonic;
if(m=="POP_REG"&&s.operand_size>=1u){fill(i,Op::LOAD,slot(slot_of(s)),stack(0u),none(),Ty::I32,true);return;}
if((m=="PUSH_REG"||m=="PUSH_IMM8")&&s.operand_size>=1u){fill(i,Op::STORE,stack(0u),slot(slot_of(s)),none(),Ty::I32,true);return;}
if(m=="PUSH_IMM32"){fill(i,Op::STORE,stack(0u),immediate(imm32_of(s)),none(),Ty::I32,true);return;}
if(m=="PUSH_IMM16"){const bool cut=s.operand_size<2u;fill(i,Op::STORE,stack(0u),immediate(imm16_of(s)),none(),Ty::I32,true,cut?1u:0u);return;}
if(m=="VM_JMP"){fill(i,Op::BRANCH,none(),stack(0u),none(),Ty::Void,true);return;}
if(m=="VM_EXIT"){fill(i,Op::RET,none(),none(),none(),Ty::Void,true);return;}
if(m=="VM_ADD"){fill(i,Op::ADD,stack(0u),stack(0u),stack(1u),Ty::I32,true);return;}
fill(i,Op::UNRESOLVED,none(),none(),none(),Ty::Void,false);}
void emit_vm(Insn&i,const SourceInsn&s){const std::string&m=i.mnemonic;
if(m=="POP_TO_REG"){fill(i,Op::LOAD,slot(slot_of(s)),stack(0u),none(),Ty::I32,true);return;}
if(m=="PUSH_REG"){fill(i,Op::STORE,stack(0u),slot(slot_of(s)),none(),Ty::I32,true);return;}
if(m=="PUSH_IMM32"){fill(i,Op::STORE,stack(0u),immediate(imm32_of(s)),none(),Ty::I32,true);return;}
if(m=="PUSH_IMM16"){fill(i,Op::STORE,stack(0u),immediate(imm16_of(s)),none(),Ty::I32,true);return;}
if(m=="PUSH_STACK_PTR"){fill(i,Op::STORE,stack(0u),vreg(0u,Ty::Ptr),none(),Ty::Ptr,true);return;}
if(m=="POP_TO_STACKPTR"){fill(i,Op::LOAD,vreg(0u,Ty::Ptr),stack(0u),none(),Ty::Ptr,true);return;}
if(m=="LOAD_DWORD_AT_TOS"){fill(i,Op::LOAD,stack(0u),mem(stack(0u)),none(),Ty::I32,true);return;}
if(m=="LOAD_FS_AT_TOS"){fill(i,Op::LOAD,stack(0u),fsym("fs"),stack(0u),Ty::I32,true);return;}
if(m=="STORE_DWORD"){fill(i,Op::STORE,mem(stack(0u)),stack(1u),none(),Ty::I32,true);return;}
if(m=="VM_JMP_POP_ESI"){fill(i,Op::BRANCH,none(),stack(0u),none(),Ty::Void,true);return;}
if(m=="ALU_ADD"){fill(i,Op::ADD,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('+'));return;}
if(m=="ALU_SUB"){fill(i,Op::SUB,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('-'));return;}
if(m=="ALU_XOR"){fill(i,Op::XOR,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('^'));return;}
if(m=="ALU_AND"){fill(i,Op::XOR,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('&'));return;}
if(m=="ALU_OR"){fill(i,Op::XOR,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('|'));return;}
if(m=="ALU_XADD"){fill(i,Op::XOR,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('X'));return;}
if(m=="ALU_IMUL"){fill(i,Op::ADD,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('*'));return;}
if(m=="ALU_ADC"){fill(i,Op::ADD,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('A'));return;}
if(m=="ALU_SBB"){fill(i,Op::SUB,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('S'));return;}
if(m=="ALU_SHL"){fill(i,Op::ROT,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('l'));return;}
if(m=="ALU_SHR"){fill(i,Op::ROT,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('r'));return;}
if(m=="ALU_SHR_VAR"){fill(i,Op::ROT,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('R'));return;}
if(m=="ALU_SAR"){fill(i,Op::ROT,stack(1u),stack(0u),stack(1u),Ty::I32,true,static_cast<std::uint8_t>('a'));return;}
fill(i,Op::UNRESOLVED,none(),none(),none(),Ty::Void,false);}
std::string alu_tag(std::uint8_t a){switch(a){case 'X':return "xadd";case 'A':return "adc";case 'S':return "sbb";case 'l':return "shl";case 'r':return "shr";case 'R':return "shrvar";case 'a':return "sar";default:return "?";}}
std::string c_stmt(const Insn&i){const bool b=i.dialect=="b01";if(i.op==Op::UNRESOLVED){std::ostringstream o;if(b){o<<"vm_unresolved(0x"<<hex8(i.source_opcode)<<", R, ds, &dsp, &bc_ip);  /* "<<i.mnemonic<<": exact semantics UNRESOLVED */";}else{o<<"VM_UNRESOLVED_OP(0x"<<hex8(i.source_opcode)<<", 0x"<<hexn(i.bc_rva)<<");";}return o.str();}
if(b){switch(i.op){case Op::LOAD:{std::ostringstream o;o<<"R["<<i.dst.a<<"] = POP32();";return o.str();}
case Op::STORE:{if(i.aux==1u)return "/* truncated imm16 */";std::ostringstream o;if(i.x.kind==Kind::Imm){o<<"PUSH32(0x"<<hex32(i.x.a)<<");";}else{o<<"PUSH32(R["<<i.x.a<<"]);";}return o.str();}
case Op::BRANCH:return "bc_ip = POP32();  /* VM EIP <- TOS */";
case Op::RET:return "return;  /* VM_EXIT: restore host context */";
case Op::ADD:return "{ u32 a_=POP32(), b_=POP32(); PUSH32(a_+b_); }  /* approximate operand order */";
default:return "vm_unresolved(0x"+hex8(i.source_opcode)+", R, ds, &dsp, &bc_ip);";}}
std::ostringstream o;switch(i.op){case Op::LOAD:if(i.mnemonic=="POP_TO_REG"){o<<"VM_R(0x"<<hex8(i.dst.a)<<") = VM_POP();";}else if(i.mnemonic=="LOAD_FS_AT_TOS"){o<<"VM_SET(0, vm_fs_load(VM_TOP(0)));";}else if(i.mnemonic=="LOAD_DWORD_AT_TOS"){o<<"VM_SET(0, *(uint32_t *)(uintptr_t)VM_TOP(0));";}else{o<<"VM_SET_STACKPTR();";}break;
case Op::STORE:if(i.x.kind==Kind::Imm){o<<"VM_PUSH(0x"<<(i.mnemonic=="PUSH_IMM16"?hex16(i.x.a):hex32(i.x.a))<<"u);";}else if(i.x.kind==Kind::Reg){o<<"VM_PUSH((uint32_t)(uintptr_t)vm->sp);";}else if(i.dst.kind==Kind::Mem){o<<"VM_STORE_DWORD();";}else{o<<"VM_PUSH(VM_R(0x"<<hex8(i.x.a)<<"));";}break;
case Op::BRANCH:o<<"vm->bc = (uint8_t *)(uintptr_t)VM_POP(); goto vm_fetch;";break;
case Op::ADD:case Op::SUB:case Op::XOR:case Op::ROT:{const char c=static_cast<char>(i.aux);if(c=='+'||c=='-'||c=='&'||c=='|'||c=='^'||c=='*'){o<<"VM_BINOP("<<c<<");  /* a + b -> [sp+4], flags -> [sp] */";}else{o<<"VM_BINOP_FN(vm_alu_"<<alu_tag(i.aux)<<");";}break;}
default:o<<"VM_UNRESOLVED_OP(0x"<<hex8(i.source_opcode)<<", 0x"<<hexn(i.bc_rva)<<");";}return o.str();}
std::string operand_str(const Operand&o){std::ostringstream s;switch(o.kind){case Kind::Reg:s<<(o.type==Ty::Ptr?'p':'r')<<o.a;break;case Kind::Slot:s<<"R["<<o.a<<"]";break;case Kind::Stack:s<<"S["<<o.a<<"]";break;case Kind::Imm:s<<"i0x"<<hex32(o.a);break;case Kind::Mem:s<<"M["<<o.a<<"]";break;case Kind::Label:s<<"L"<<o.a;break;case Kind::Sym:s<<"@"<<o.name;break;default:s<<"-";}return s.str();}}
Module emit_module(const std::string&name,const std::string&source,const std::vector<SourceInsn>&src,const std::vector<SemEntry>&sem,const std::string&dialect,std::size_t*unresolved){Module m;m.name=name;m.source=source;std::size_t bad=0u;for(std::size_t k=0u;k<src.size();++k){const SemEntry e=k<sem.size()?sem[k]:SemEntry{};Insn i=base_insn(src[k],e,dialect);if(dialect=="b01"){emit_b01(i,src[k]);}else{emit_vm(i,src[k]);}if(!i.resolved){++bad;}m.insns.push_back(i);}if(unresolved!=nullptr){*unresolved=bad;}return m;}
std::string print_c(const Module&m){std::ostringstream o;for(std::size_t k=0u;k<m.insns.size();++k){if(k!=0u)o<<"\n";o<<c_stmt(m.insns[k]);}return o.str();}
std::string print_ir(const Module&m){std::ostringstream o;for(std::size_t k=0u;k<m.insns.size();++k){const Insn&i=m.insns[k];if(k!=0u)o<<"\n";o<<std::dec<<std::setfill('0')<<std::setw(4)<<k<<" "<<op_name(i.op)<<" "<<type_name(i.type)<<" "<<operand_str(i.dst)<<" "<<operand_str(i.x)<<" "<<operand_str(i.y)<<" bc=0x"<<hex32(i.bc_rva)<<" op="<<hex8(i.source_opcode)<<" h=0x"<<hex32(i.handler_rva)<<" "<<i.mnemonic;}return o.str();}
const char*op_name(Op op){switch(op){case Op::LOAD:return "LOAD";case Op::STORE:return "STORE";case Op::ADD:return "ADD";case Op::SUB:return "SUB";case Op::XOR:return "XOR";case Op::ROT:return "ROT";case Op::CMP:return "CMP";case Op::BRANCH:return "BRANCH";case Op::CALL:return "CALL";case Op::RET:return "RET";default:return "IR_UNRESOLVED";}}
const char*kind_name(Kind k){switch(k){case Kind::Reg:return "Reg";case Kind::Slot:return "Slot";case Kind::Stack:return "Stack";case Kind::Imm:return "Imm";case Kind::Mem:return "Mem";case Kind::Label:return "Label";case Kind::Sym:return "Sym";default:return "None";}}
const char*type_name(Ty t){switch(t){case Ty::I32:return "i32";case Ty::Ptr:return "ptr";default:return "void";}}
}
