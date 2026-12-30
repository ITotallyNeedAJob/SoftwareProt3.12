#include "fixtures.hpp"
#include "ir.hpp"
#include "s18_semantics.hpp"
#include "s18_kernels.hpp"
#include "handlers/n11_kernels.hpp"
#include "handlers/n11_registry.hpp"
#include "handlers/n11_semantics.hpp"
#include "handlers/n11_vectors.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <string>
namespace{
using u=std::uint32_t;
enum E:std::uint8_t{CPUID4,DEREF16,DEREF8,FETCH,SEEK2,SHL32,SHLD32,SHR32,SUB8};
u shld(u a,u b,u n){n&=31u;return n?((a<<n)|(b>>(32u-n))):a;}
struct S{u d[4];u ebp;u f;u m;};
S apply(E e,const S&s){S t=s;u a=s.d[1],b=s.d[2],n=s.d[3]&31u,r=0u;switch(e){
case SHLD32:r=shld(a,b,n);t.d[1]=(a&65535u)|((s.f&65535u)<<16);t.d[2]=(r&65535u)<<16;t.d[3]=(s.d[3]&4294901760u)|(r>>16);t.ebp=s.ebp+2u;break;
case SHR32:r=a>>(b&31u);t.d[2]=(b&4294901760u)|(r>>16);t.d[1]=(r&65535u)<<16;t.ebp=s.ebp-2u;break;
case SHL32:r=(a<<(b&31u))&4294967295u;t.d[2]=(b&4294901760u)|(r>>16);t.d[1]=(r&65535u)<<16;t.ebp=s.ebp-2u;break;
case SUB8:r=((a&255u)-((a>>16)&255u))&255u;t.d[1]=r<<16;t.ebp=s.ebp-2u;break;
case SEEK2:t.ebp=s.ebp+2u;break;
case FETCH:break;
case CPUID4:t.d[0]=0u;t.d[1]=0u;t.d[2]=0u;t.ebp=s.ebp-8u;break;
case DEREF8:t.d[1]=(a&65535u)|((s.m&255u)<<16);t.ebp=s.ebp+2u;break;
case DEREF16:t.d[1]=(a&65535u)|((s.m&65535u)<<16);t.ebp=s.ebp+2u;break;
}return t;}
bool ok(E e,const S&s,const S&t){S q=apply(e,s);if(q.ebp!=t.ebp)return false;switch(e){
case SHLD32:return (q.d[1]&65535u)==(t.d[1]&65535u)&&q.d[2]==t.d[2]&&(q.d[3]&65535u)==(t.d[3]&65535u)&&(q.d[3]&4294901760u)==(s.d[3]&4294901760u);
case SHR32:case SHL32:return (q.d[0]&65535u)==(t.d[0]&65535u)&&q.d[1]==t.d[1]&&q.d[2]==t.d[2];
case SUB8:return (q.d[0]&65535u)==(t.d[0]&65535u)&&q.d[1]==t.d[1];
case CPUID4:return q.d[0]==t.d[0]&&q.d[1]==t.d[1]&&q.d[2]==t.d[2];
case DEREF8:case DEREF16:return q.d[1]==t.d[1];
default:return true;}}
const s18::Sem* s18_for(u h){for(const auto&s:s18::kSem)if(s.handler==h&&s.target!=nullptr)return &s;return nullptr;}
bool n11_known(u h){return n11::effect_for_rva(h)!=nullptr&&n11::kernel_registered(n11::kernel_for_rva(h));}
int checks=0;
int failures=0;
void check(bool v,const char* label){++checks;if(!v){++failures;std::cout<<"FAIL "<<label<<"\n";}}
}
int main(){
const n11::Summary& sum=n11::summary();
check(sum.unresolved_before==67u,"residual before 67");
check(sum.unresolved_after==3u,"residual after 3");
check(sum.instructions_resolved==64u,"64 instructions resolved");
check(sum.handlers_resolved==23u,"23 handlers resolved");
check(sum.contexts_built==672u,"672 paired contexts");
check(sum.contexts_reached==624u,"624 reachable contexts");
check(sum.contexts_verified==624u,"624 verified contexts");
check(sum.vectors==39u,"39 strict vectors");
check(sum.vector_failures==0u,"zero vector failures");
check(n11::kernel_count()==9u,"9 kernels registered");
check(n11::semantic_count()==23u,"23 semantics rows");
check(n11::vector_count()==39u,"39 vectors in table");
u handlers[64u]={};
std::size_t nh=0u;
for(const auto&s:n11::kSem){
if(s.rva==0u||s.effect==nullptr)continue;
check(n11::effect_for_rva(s.rva)!=nullptr,"rva effect lookup");
check(n11::kernel_registered(s.kernel),"semantic kernel registered");
bool seen=false;
for(std::size_t i=0u;i<nh;++i)if(handlers[i]==s.rva)seen=true;
if(!seen&&nh<64u)handlers[nh++]=s.rva;
}
check(nh==23u,"23 distinct handlers");
for(const auto&k:n11::kKernels){
if(k.id==nullptr)continue;
check(n11::kernel_registered(k.id),"kernel id registered");
}
std::size_t nv=0u,nbad=0u;
for(const auto&v:n11::kVectors){
if(v.eff==0u&&v.a==0u&&v.b==0u&&v.c==0u&&v.d==0u)continue;
S s{{v.a,v.b,v.c,v.d},v.ebp,v.f,v.m};
S t{{v.x,v.y,v.z,v.w},(v.ebp+v.delta)&4294967295u,v.f,v.m};
++nv;
if(!ok(static_cast<E>(v.eff),s,t))++nbad;
}
check(nv==39u,"39 vectors evaluated");
check(nbad==0u,"all vectors reproduce paired contexts");
std::size_t before=0u,s18fixed=0u,n11fixed=0u,after=0u;
for(const auto&h:d04::fx::heads()){
std::vector<d04::SourceInsn>sis;
std::vector<d04::SemEntry>ses;
const std::size_t n=std::min(h.mnemonics.size(),h.opcodes.size());
for(std::size_t i=0u;i<n;++i){
d04::SourceInsn si;
si.bc_rva=i<h.bc_rvas.size()?h.bc_rvas[i]:0u;
si.opcode=h.opcodes[i];
const std::string bs=i<h.bytes.size()?h.bytes[i]:std::string();
si.operand_size=static_cast<std::uint8_t>(std::min<std::size_t>(bs.size()>=1u?bs.size()-1u:0u,4u));
if(h.mnemonics[i]=="PUSH_IMM8")si.operand_size=0u;
for(std::size_t j=0u;j<si.operand_size;++j){unsigned int x=0u;std::sscanf(bs.c_str()+1u+j*2u,"%02x",&x);si.operand[j]=static_cast<std::uint8_t>(x);}
si.handler_rva=i<h.handler_rvas.size()?h.handler_rvas[i]:0u;
sis.push_back(si);
d04::SemEntry se;se.mnemonic=h.mnemonics[i];ses.push_back(se);
}
d04::Module m=d04::emit_module(h.name,"",sis,ses,h.dialect,nullptr);
for(const auto&ins:m.insns){
if(!(ins.op==d04::Op::UNRESOLVED||!ins.resolved))continue;
++before;
if(s18_for(ins.handler_rva)!=nullptr){++s18fixed;continue;}
if(n11_known(ins.handler_rva)){++n11fixed;continue;}
++after;
}
}
check(before==508u,"508 baseline unresolved");
check(s18fixed==441u,"441 resolved by prior kernels");
check(n11fixed==64u,"64 resolved by n11 kernels");
check(after==3u,"3 residual unresolved");
check(before-s18fixed==67u,"67 residual before n11");
std::cout<<"N11 kernels="<<n11::kernel_count()<<" handlers="<<nh<<" vectors="<<nv
<<"/"<<nbad<<" ir="<<before<<"/"<<s18fixed<<"/"<<n11fixed<<"/"<<after<<"\n";
return failures==0?0:1;}
