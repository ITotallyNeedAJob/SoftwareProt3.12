#include "gap_fill.hpp"
namespace vmpfile {
bool read_rsds_gap(const std::uint8_t *data, std::size_t size, std::size_t off, PdbDebugGap &out) {
    out = PdbDebugGap{};
    if (data == nullptr || off > size || size - off < 24) return false;
    if (data[off] != 0x52 || data[off + 1] != 0x53 || data[off + 2] != 0x44 || data[off + 3] != 0x53) return false;
    for (std::size_t i = 0; i < 16; ++i) out.guid[i] = data[off + 4 + i];
    out.age = static_cast<std::uint32_t>(data[off + 20]) |
              static_cast<std::uint32_t>(data[off + 21]) << 8 |
              static_cast<std::uint32_t>(data[off + 22]) << 16 |
              static_cast<std::uint32_t>(data[off + 23]) << 24;
    out.present = true;
    return true;
}
}
