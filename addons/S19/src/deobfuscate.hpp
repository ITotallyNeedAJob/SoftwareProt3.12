#ifndef S19_DEOBFUSCATE_HPP
#define S19_DEOBFUSCATE_HPP
#include <cstddef>
#include <cstdint>
#include <vector>
#include "vm_compiler.hpp"
namespace s19 {
struct DecodedRecord {
    r008::u32 command_id;
    r008::u32 subtype;
    r008::u8 reg;
    r008::u64 immediate;
    r008::u64 link;
};
struct DeobResult {
    bool ok;
    std::vector<DecodedRecord> records;
    std::size_t rejected_offset;
};
DeobResult deobfuscate(const std::vector<r008::u8>& bytes, bool encrypted, r008::u32 seed);
}
#endif
