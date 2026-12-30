#pragma once
#include <cstdint>
namespace n11{
struct Kernel{const char*id;const char*name;const char*evidence;const char*formula;};
inline constexpr Kernel kKernels[]={
{"K11-01","N11_CPUID4","N11-E01","d22=0;d23=0;d24=0;d25=0;ebp-=8"},
{"K11-02","N11_DEREF16","N11-E02","d24=(d24&65535)|(mem16(d24)<<16);ebp+=2"},
{"K11-03","N11_DEREF8","N11-E03","d24=(d24&65535)|(mem8(d24)<<16);ebp+=2"},
{"K11-04","N11_FETCH","N11-E04","ebp+=0"},
{"K11-05","N11_SEEK2","N11-E05","ebp+=2"},
{"K11-06","N11_SHL32","N11-E06","r=(d24<<(d25&31))&4294967295;d24=(r&65535)<<16;d25=(d25&4294901760)|(r>>16);ebp-=2"},
{"K11-07","N11_SHLD32","N11-E07","d25=(shld(d24,d25,d26&31)&65535)<<16;d26=(d26&4294901760)|(shld(d24,d25,d26&31)>>16);ebp+=2"},
{"K11-08","N11_SHR32","N11-E08","r=d24>>(d25&31);d24=(r&65535)<<16;d25=(d25&4294901760)|(r>>16);ebp-=2"},
{"K11-09","N11_SUB8","N11-E09","r=((d24&255)-((d24>>16)&255))&255;d24=r<<16;ebp-=2"},
{nullptr,nullptr,nullptr,nullptr}};}
