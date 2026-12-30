#pragma once
#include <cstdint>
namespace s18{struct Kernel{const char*id;const char*family;const char*name;std::uint32_t evidence_rva;const char*evidence_id;};
inline const Kernel kKernels[]={
{"K18-ADD","F08-class","rolling_xor_alu",1136477u,"S18-E01"},
{"K18-LOAD","F03-class","dword_load_at_tos",1108150u,"S18-E05"},
{"K18-NAND","F09-class","not_or_nand",1154829u,"S18-E03"},
{"K18-NOR","F09-class","not_or_nor",1232019u,"S18-E04"},
{"K18-POPSP","F11-class","pop_to_stack_pointer",1153851u,"S18-E08"},
{"K18-PUSHSP","F11-class","push_stack_pointer",842065u,"S18-E07"},
{"K18-STORE","F03-derived","dword_store_at_tos",1262747u,"S18-E06"},
{"K18-SUB","F08-class","sub_stack",1117225u,"S18-E02"},
{nullptr,nullptr,nullptr,0u,nullptr}};}
