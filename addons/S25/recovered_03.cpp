#include "s25_common.hpp"
u32 set_auto_save_project_705F30(Settings* self,u32 value){
FIELD8(self,0x55)=(u8)value;
u32 guard=0;
s25_EC4E70(&guard);
s25_sync_EC56C0(self);
if(FIELD32(self,0x28)!=0){
s25_10F1630(S25_STR_AUTOSAVE,value);
u32 name=FIELD32(self,0x18)>=0x10?FIELD32(self,4):(u32)(std::uintptr_t)self+4;
u32 path=s25_10F1530(FIELD32(self,0x1C),name);
u64 stamp=s25_E7F4A0(path);
FIELD32(self,0x30)=(u32)stamp;
FIELD32(self,0x34)=(u32)(stamp>>32);
s25_2EDA7EB(self,value);
}
s25_2B39626(guard);
return value;
}
