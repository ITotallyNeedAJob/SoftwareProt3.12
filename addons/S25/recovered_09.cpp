#include "s25_common.hpp"
u32 set_language_705FF0(Settings* self,const char* lang){
u32 slot=FIELD32(self,0x38);
if(slot!=(u32)(std::uintptr_t)lang){u32 n=0;while(lang[n]!=0)++n;s25_7CC5C0(&slot,lang,n);FIELD32(self,0x38)=slot;}
s25_E649A0(FIELD32(self,0x50),FIELD32(self,0x38));
u32 guard=0;
s25_EC4E70(&guard);
s25_sync_EC56C0(self);
if(FIELD32(self,0x28)!=0){
u32 name=0;
s25_7CC5C0(&name,S25_STR_LANGUAGE,8);
s25_10F15B0(FIELD32(self,0x28),&name,FIELD32(self,0x38));
u32 nptr=FIELD32(name,0x14)>=0x10?FIELD32(name,0):(u32)(std::uintptr_t)&name;
u32 path=s25_10F1530(FIELD32(self,0x1C),nptr);
u64 stamp=s25_E7F4A0(path);
FIELD32(self,0x30)=(u32)stamp;
FIELD32(self,0x34)=(u32)(stamp>>32);
s25_2C55A68((u32)stamp,guard);
}
s25_27C1A8B(guard,0);
return slot;
}
