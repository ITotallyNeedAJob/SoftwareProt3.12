#include "s25_common.hpp"
u32 enable_indexed_item_core(Doc* doc,const char* key,const char* typeKey,u32 index){
Variant* v=(Variant*)s25_1108DE0(doc,key,1);
u32 type=s25_1108500(v,2);
u32 lo;
if(type==7){Variant* t=(Variant*)s25_1108DE0(doc,typeKey,2);lo=t->lo;}
else{lo=s25_1108B90(v,2);}
(void)index;
u32 want=lo-1;
u32 base=FIELD32(v,0);
u32 begin=FIELD32(base,4);
u32 end=FIELD32(base,8);
u32 count=(end-begin)>>2;
if(want>=count){s25_throw_out_of_range(S25_STR_OUT_OF_RANGE,S25_THROW_SITE);return 0;}
u32 item=FIELD32((void*)(std::uintptr_t)(begin+want*4),0);
if(item!=0)s25_vcall1(item,1);
return 0;
}
u32 enable_file_item_6E9D20(Doc* d,u32 i){return enable_indexed_item_core(d,S25_STR_FILES,S25_STR_UINT64,i);}
u32 enable_license_item_6E9F60(Doc* d,u32 i){return enable_indexed_item_core(d,S25_STR_LICENSES,S25_STR_UINT64,i);}
u32 enable_reference_item_6EA140(Doc* d,u32 i){return enable_indexed_item_core(d,S25_STR_REFERENCES,S25_STR_UINT64,i);}
u32 enable_watermark_item_6EA1E0(Doc* d,u32 i){return enable_indexed_item_core(d,S25_STR_WATERMARKS,S25_STR_UINT64,i);}
