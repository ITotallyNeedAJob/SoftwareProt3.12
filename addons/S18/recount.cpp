#include "fixtures.hpp"
#include "ir.hpp"
#include "s18_semantics.hpp"
#include "s18_kernels.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
namespace{
d04::Operand stack(unsigned n){d04::Operand o;o.kind=d04::Kind::Stack;o.type=d04::Ty::I32;o.a=n;return o;}
d04::Operand regp(unsigned n){d04::Operand o;o.kind=d04::Kind::Reg;o.type=d04::Ty::Ptr;o.a=n;return o;}
d04::Operand mem(d04::Operand b){d04::Operand o;o.kind=d04::Kind::Mem;o.type=d04::Ty::I32;o.a=b.a;o.b=b.b;return o;}
void none(d04::Operand&o){o=d04::Operand{};}
const s18::Sem*sem_for(std::uint32_t h){for(const auto&s:s18::kSem){if(s.handler==h&&s.target!=nullptr)return &s;}return nullptr;}
bool kernel_for(const char*id){for(const auto&k:s18::kKernels){if(k.id!=nullptr&&std::strcmp(k.id,id)==0)return true;}return false;}
bool is_unresolved(const d04::Insn&i){return i.op==d04::Op::UNRESOLVED||!i.resolved;}
d04::Insn recovered(const d04::SourceInsn&si,const s18::Sem&s,const std::string&d){
 d04::Insn i;i.bc_rva=si.bc_rva;i.source_opcode=si.opcode;i.handler_rva=si.handler_rva;i.mnemonic=s.target;i.dialect=d;i.resolved=true;const char*t=s.target;i.type=d04::Ty::I32;
 if(std::strcmp(t,"S18_ADD")==0){i.op=d04::Op::ADD;i.dst=stack(1u);i.x=stack(0u);i.y=stack(1u);i.aux='+';return i;}
 if(std::strcmp(t,"S18_SUB")==0){i.op=d04::Op::SUB;i.dst=stack(1u);i.x=stack(0u);i.y=stack(1u);i.aux='-';return i;}
 if(std::strcmp(t,"S18_NAND")==0){i.op=d04::Op::XOR;i.dst=stack(1u);i.x=stack(0u);i.y=stack(1u);i.aux='N';return i;}
 if(std::strcmp(t,"S18_NOR")==0){i.op=d04::Op::XOR;i.dst=stack(1u);i.x=stack(0u);i.y=stack(1u);i.aux='O';return i;}
 if(std::strcmp(t,"S18_LOAD")==0){i.op=d04::Op::LOAD;i.dst=stack(0u);i.x=mem(stack(0u));none(i.y);return i;}
 if(std::strcmp(t,"S18_STORE")==0){i.op=d04::Op::STORE;i.dst=mem(stack(0u));i.x=stack(1u);none(i.y);return i;}
 if(std::strcmp(t,"S18_PUSH_SP")==0){i.op=d04::Op::STORE;i.dst=stack(0u);i.x=regp(0u);none(i.y);i.type=d04::Ty::Ptr;return i;}
 if(std::strcmp(t,"S18_POP_SP")==0){i.op=d04::Op::LOAD;i.dst=regp(0u);i.x=stack(0u);none(i.y);i.type=d04::Ty::Ptr;return i;}
 i=d04::Insn{};return i;}
}
int main(){
 std::size_t bt=0u,at=0u,total=0u,bad=0u;
 for(const auto&h:d04::fx::heads()){
  std::vector<d04::SourceInsn>sis;std::vector<d04::SemEntry>ses;
  const std::size_t n=std::min(h.mnemonics.size(),h.opcodes.size());
  for(std::size_t i=0u;i<n;++i){d04::SourceInsn si;si.bc_rva=i<h.bc_rvas.size()?h.bc_rvas[i]:0u;si.opcode=h.opcodes[i];const std::string bs=i<h.bytes.size()?h.bytes[i]:std::string();si.operand_size=static_cast<std::uint8_t>(std::min<std::size_t>(bs.size()>=1u?bs.size()-1u:0u,4u));if(h.mnemonics[i]=="PUSH_IMM8")si.operand_size=0u;for(std::size_t j=0u;j<si.operand_size;++j){unsigned int v=0u;std::sscanf(bs.c_str()+1u+j*2u,"%02x",&v);si.operand[j]=static_cast<std::uint8_t>(v);}si.handler_rva=i<h.handler_rvas.size()?h.handler_rvas[i]:0u;sis.push_back(si);d04::SemEntry se;se.mnemonic=h.mnemonics[i];ses.push_back(se);}
  std::size_t b=0u;d04::Module base=d04::emit_module(h.name,"",sis,ses,h.dialect,&b);
  std::size_t fixed=0u;d04::Module mod=d04::emit_module(h.name,"",sis,ses,h.dialect,nullptr);
  for(std::size_t i=0u;i<mod.insns.size();++i){
   if(!is_unresolved(mod.insns[i]))continue;
   const s18::Sem*s=sem_for(mod.insns[i].handler_rva);
   if(s==nullptr)continue;
   if(!kernel_for(s->kernel)){++bad;continue;}
   d04::Insn r=recovered(sis[i],*s,h.dialect);
   if(r.resolved&&r.op!=d04::Op::UNRESOLVED){mod.insns[i]=r;++fixed;}
  }
  std::size_t a=0u;for(const auto&x:mod.insns)if(is_unresolved(x))++a;
  if(a!=b-fixed){++bad;}
  std::printf("%-28s insns=%4zu before=%4zu after=%4zu fixed=%4zu\n",h.name,mod.insns.size(),b,a,fixed);
  bt+=b;at+=a;total+=mod.insns.size();
 }
 std::printf("TOTAL insns=%zu before=%zu after=%zu bad=%zu\n",total,bt,at,bad);
 return bad==0u?0:1;}
