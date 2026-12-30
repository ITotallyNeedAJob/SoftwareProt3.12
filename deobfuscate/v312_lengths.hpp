#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
namespace v312 {
class V312LengthMap {
public:
void load_embedded() noexcept;
bool load_x03_json(const std::string& path, std::string* error);
bool loaded() const noexcept { return loaded_; }
std::uint8_t length(std::uint8_t opcode) const noexcept { return length_[opcode]; }
bool known(std::uint8_t opcode) const noexcept { return length_[opcode] != 0u; }
const std::string& source() const noexcept { return source_; }
std::array<std::size_t, 6u> histogram() const noexcept;
static const std::array<std::uint8_t, 256u>& embedded_table() noexcept;
private:
std::array<std::uint8_t, 256u> length_{};
bool loaded_ = false;
std::string source_;
};
}
