#ifndef S19_X86_TO_R008_HPP
#define S19_X86_TO_R008_HPP
#include <cstddef>
#include <cstdint>
#include <vector>
#include "intel_engine.hpp"
#include "vm_compiler.hpp"
namespace s19 {
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
struct MapEvidence {
    u16 command_id;
    const char* opcode_class;
    const char* source;
    const char* confidence;
};
struct FrontendResult {
    bool ok;
    std::vector<r008::DecodedInsn> commands;
    std::vector<MapEvidence> evidence;
    std::vector<u64> addresses;
    std::size_t consumed;
    u16 rejected_opcode;
    u16 rejected_type;
};
bool map_instruction(const intel::DecodedInsn& in, r008::DecodedInsn& out, MapEvidence& ev);
FrontendResult map_bytes(const std::vector<u8>& bytes, u64 base, intel::CpuMode mode);
}
#endif
