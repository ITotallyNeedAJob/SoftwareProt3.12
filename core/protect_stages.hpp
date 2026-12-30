#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp {
namespace peprotect {
bool apply_virtualize(std::vector<std::uint8_t>& image, std::uint32_t seed, std::string* err, std::string* reason);
bool apply_pack(std::vector<std::uint8_t>& image, std::uint32_t seed, std::string* err, std::string* reason);
}
}
