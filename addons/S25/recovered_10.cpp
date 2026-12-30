#include "s25_common.hpp"
u32 sync_document_7056C0(Settings* self){
u32 guard=0;
s25_EC4E70(&guard);
u32 src=FIELD32(self,0x18)>=0x10?FIELD32(self,4):(u32)(std::uintptr_t)self+4;
u64 stamp=s25_E7F4A0(src);
u32 lo=(u32)stamp;
u32 hi=(u32)(stamp>>32);
if((lo|hi)!=0&&FIELD32(self,0x30)==lo&&FIELD32(self,0x34)==hi){s25_2FABB10(guard);return 0;}
if(!s25_10F0860(FIELD32(self,0x1C),FIELD32(self,4),0)){
s25_10EF1B0(FIELD32(self,0x1C));
u32 codec=s25_114030A(0x88);
if(codec!=0)codec=s25_10EE910(codec,S25_STR_UTF8,S25_STR_DOCUMENT,(u32)(std::uintptr_t)S25_SEPARATOR);
s25_10F0680(FIELD32(self,0x1C),codec);
}
u32 doc=s25_10F05F0(FIELD32(self,0x1C),S25_STR_DOCUMENT);
FIELD32(self,0x20)=doc;
if(doc==0){
u32 obj=s25_114030A(0x8C);
if(obj!=0)obj=s25_10EEB40(obj,S25_STR_DOCUMENT);
FIELD32(self,0x20)=obj;
s25_10F0680(FIELD32(self,0x1C),obj);
doc=FIELD32(self,0x20);
}
u32 settings=s25_10F05F0(doc,S25_STR_SETTINGS);
FIELD32(self,0x28)=settings;
if(settings==0){
u32 obj=s25_114030A(0x8C);
if(obj!=0)obj=s25_10EEB40(obj,S25_STR_SETTINGS);
FIELD32(self,0x28)=obj;
s25_10F0680(doc,obj);
}
u32 marks=s25_10F05F0(doc,S25_STR_WATERMARKS);
FIELD32(self,0x24)=marks;
if(marks==0){
u32 obj=s25_114030A(0x8C);
if(obj!=0)obj=s25_10EEB40(obj,S25_STR_WATERMARKS);
FIELD32(self,0x24)=obj;
s25_10F0680(doc,obj);
FIELD8(self,0x54)=1;
}else{FIELD8(self,0x54)=0;}
u32 finalSrc=FIELD32(self,0x14)>=0x10?FIELD32(self,4):(u32)(std::uintptr_t)self+4;
u64 now=s25_E7F4A0(finalSrc);
FIELD32(self,0x30)=(u32)now;
FIELD32(self,0x34)=(u32)(now>>32);
s25_2FABB10(guard);
return 0;
}
