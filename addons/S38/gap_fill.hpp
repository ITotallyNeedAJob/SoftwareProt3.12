#ifndef VMP_S38_GAP_FILL_HPP
#define VMP_S38_GAP_FILL_HPP
#include <array>
#include <cstddef>
#include <cstdint>
namespace vmpfile {
enum DwarfCfaGap : std::uint8_t { kCfaGnuWindowSave = 0x2d };
enum X64RegGap : std::uint32_t { kX64R8Gap = 8, kX64R9Gap = 9, kX64R10Gap = 10, kX64R11Gap = 11 };
struct PdbDebugGap {
    std::array<std::uint8_t, 16> guid{};
    std::uint32_t age = 0;
    bool present = false;
};
bool read_rsds_gap(const std::uint8_t *data, std::size_t size, std::size_t off, PdbDebugGap &out);
}
#endif
