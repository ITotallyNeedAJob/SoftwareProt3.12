#include "s25_common.hpp"
const char* build_version_string_690430() { return S25_STR_BUILD; }
ByteVec* decode_build_bytes_690390(ByteVec* out, const char* src) {
FIELD32(out,0)=0;
FIELD32(out,4)=0;
FIELD32(out,8)=0;
u32 n=s25_F2C150(src);
s25_E4AAC0(n,out,out);
u8* dst=(u8*)(std::uintptr_t)FIELD32(out,0);
u32 i=0;
while(i<n){dst[i]=(u8)s25_F2ABC0(src,n-i-1);++i;}
return out;
}
