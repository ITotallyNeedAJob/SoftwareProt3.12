#pragma once
#include <cstdint>
namespace n11{
struct Sem{std::uint32_t rva;const char*effect;const char*evidence;const char*kernel;};
inline constexpr Sem kSem[]={
{0x000cc104u,"N11_SHLD32","N11-E07","K11-07"},
{0x000cd065u,"N11_FETCH","N11-E04","K11-04"},
{0x000ce003u,"N11_SEEK2","N11-E05","K11-05"},
{0x000d332du,"N11_SHR32","N11-E08","K11-08"},
{0x000d4b4du,"N11_FETCH","N11-E04","K11-04"},
{0x000d64c4u,"N11_SEEK2","N11-E05","K11-05"},
{0x000d6a55u,"N11_SHL32","N11-E06","K11-06"},
{0x000ddbe0u,"N11_DEREF8","N11-E03","K11-03"},
{0x000df0cfu,"N11_SHLD32","N11-E07","K11-07"},
{0x00106f99u,"N11_DEREF16","N11-E02","K11-02"},
{0x00108329u,"N11_SUB8","N11-E09","K11-09"},
{0x00109dd8u,"N11_SHLD32","N11-E07","K11-07"},
{0x001140acu,"N11_CPUID4","N11-E01","K11-01"},
{0x00121282u,"N11_SHLD32","N11-E07","K11-07"},
{0x00126c01u,"N11_FETCH","N11-E04","K11-04"},
{0x00131604u,"N11_SEEK2","N11-E05","K11-05"},
{0x00141bcbu,"N11_FETCH","N11-E04","K11-04"},
{0x0014ddf3u,"N11_SUB8","N11-E09","K11-09"},
{0x0014e13cu,"N11_FETCH","N11-E04","K11-04"},
{0x00153934u,"N11_SHR32","N11-E08","K11-08"},
{0x00158d8eu,"N11_FETCH","N11-E04","K11-04"},
{0x001592afu,"N11_SHLD32","N11-E07","K11-07"},
{0x0015e0efu,"N11_SHLD32","N11-E07","K11-07"},
{0u,nullptr,nullptr,nullptr}};}
