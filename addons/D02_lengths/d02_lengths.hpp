#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
namespace d02 {
struct Recovery {
std::uint8_t opcode;
std::uint8_t length;
std::uint8_t operand_bytes;
std::uint32_t handler_i1;
std::uint32_t handler_i2;
const char* evidence_id;
};
constexpr std::size_t recovery_count = 11u;
extern const Recovery recoveries[recovery_count];
class LengthMap {
public:
void load_base() noexcept;
void apply_recoveries() noexcept;
bool known(std::uint8_t opcode) const noexcept;
std::uint8_t length(std::uint8_t opcode) const noexcept;
private:
std::array<std::uint8_t, 256u> bytes_{};
};
struct Insn {
std::uint32_t rva;
std::uint8_t opcode;
std::uint8_t length;
};
struct WalkResult {
bool ok = false;
std::size_t count = 0u;
std::uint32_t end_rva = 0u;
std::array<Insn, 128u> insns{};
};
WalkResult walk(const LengthMap& map, std::uint32_t base_rva, const std::uint8_t* bytes, std::size_t size, std::size_t max_insns) noexcept;
}
