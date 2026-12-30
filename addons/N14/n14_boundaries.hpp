#pragma once
#include <cstdint>
namespace n14{
struct Boundary{const char* station;const char* verdict;const char* item;const char* status;std::uint32_t count;};
inline constexpr Boundary kBoundaries[]={
{"N01","NOT_RECOVERED","controlled clock injection","NO_SEED",0u},
{"N02","PARTIAL","clone matching","NO_VERIFIED_CLONE",0u},
{"N03","PASS","symbolic table","256_OF_256",256u},
{"N05","NOT_RECOVERED","etw tracing","NO_EVENTS",0u},
{"N06","NOT_ANTI_VM","red pill sites","NO_DIVERGENCE",0u},
{"N07","NOT_RECOVERED","chosen plaintext","NO_CIPHERTEXT",0u},
{"N08","NOT_RECOVERED","per-build seed","NO_REPLAY",0u},
{"N09","PASS","gui functions","BYTE_VERIFIED",67u},
{"N10","BLOCKED_BY_TOOLING","time travel debugging","NO_TRACE",0u},
{"N11","PARTIAL","handler kernels","RESOLVED_64",64u},
{"N12","NOT_RECOVERED","x64 handler table","NO_TABLE",0u},
{"N13","PARTIAL","live api names","TRIPLES_74",74u},
{"N14","PASS","version boundaries","ABSENT_4_RELOCATED_1",5u},
{"N15","NOT_RECOVERED","seed correlation","NO_REPLAY",0u},
{nullptr,nullptr,nullptr,nullptr,0u}};
struct Absence{const char* item;const char* status;std::uint32_t hits;};
inline constexpr Absence kAbsences[]={
{"GUID format","ABSENT",0u},
{"LZMA dict","ABSENT",0u},
{"capstone/udis86","ABSENT",0u},
{"MiniDumpFixer","ABSENT",0u},
{nullptr,nullptr,0u}};
inline constexpr std::uint32_t kScintillaOffsets[10]={0xa37e84u,0xa39863u,0xa38393u,0xa39b44u,0xa39b7du,0xa39b58u,0x1d2f50cu,0xa39d5bu,0xa39db3u,0xa39dffu};
inline constexpr std::uint32_t kVariantScans=14960u;
inline constexpr std::uint32_t kScannedGbTenths=15436u;
inline constexpr std::uint32_t kVariantHits=625u;
inline constexpr std::uint32_t kCandidateFunctions=17u;
inline constexpr std::uint32_t kVerifiedClones=0u;
inline constexpr std::uint32_t kRecoveredConstants=0u;
}
