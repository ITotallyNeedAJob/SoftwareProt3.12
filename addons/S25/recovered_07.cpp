#include "s25_common.hpp"
u32 add_arch_target_core(Doc* doc,const char* key){
Variant* v=(Variant*)s25_1108DE0(doc,key,1);
u32 target=s25_vcall_slot(FIELD32(v,0),0xC8);
u32 count=FIELD32((void*)(std::uintptr_t)target,0x4C);
if(count==0){s25_11079C0(doc);return 1;}
u32 holder=s25_11076D0(doc,4);
FIELD32(holder,0)=count;
s25_1107270(doc,S25_STR_FOLDERS,0xFFF0B9D8,holder);
s25_1107FB0(doc,(u32)-2);
return 1;
}
u32 add_elf_target_6F7630(Doc* d){return add_arch_target_core(d,S25_STR_ELF_ARCH);}
u32 add_net_target_6F7700(Doc* d){return add_arch_target_core(d,S25_STR_NET_ARCH);}
u32 add_pe_target_6F7770(Doc* d){return add_arch_target_core(d,S25_STR_PE_ARCH);}
