#include "s25_common.hpp"
u32 set_watermark_enabled_7063B0(Node* self,const char* id,u32 flag){
s25_sync_EC56C0(self);
u32 list=FIELD32(self,0x24);
if(list==0)return 0;
u32 found=s25_10F05F0(list,S25_STR_WATERMARK);
while(found!=0){
u32 current=0;
s25_10F1370(found,S25_STR_ID,&current);
if(current==(u32)(std::uintptr_t)id)break;
u32 key=FIELD32(found,0x34)>=0x10?FIELD32(found,0x20):found+0x20;
found=s25_10F09E0(found,key);
}
if(flag!=0){
u32 obj=s25_114030A(0x8C);
obj=obj!=0?s25_10EEB40(obj,S25_STR_WATERMARK):0;
s25_10F0680(list,obj);
return obj;
}
return found;
}
