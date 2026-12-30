#include "s25_common.hpp"
u32 append_u64_text_943820(Node* self,u32 lo,u32 hi){
char buf[0x1C];
s25_E2B1E0(buf,0x15,S25_FMT_LLU,lo,hi);
char* p=buf;
char* start=p+1;
while(*p!=0)++p;
u32 len=(u32)(p-start);
if(FIELD32(self,0x14)==0&&FIELD32(self,0x18)==0){
s25_vcall3(FIELD32(self,0xC),buf,len,FIELD32(self,8));
}
return len;
}
