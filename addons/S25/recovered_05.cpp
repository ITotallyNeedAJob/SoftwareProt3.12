#include "s25_common.hpp"
u32 format_hex_6B2410(char* dst,u32 width,u32 hi,u32 lo){
const char* fmt=width==3?S25_FMT_X16:S25_FMT_X8;
s25_E653D0(dst,fmt,lo,hi);
return (u32)(std::uintptr_t)dst;
}
