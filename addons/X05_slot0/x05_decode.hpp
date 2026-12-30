#ifndef X05_SLOT0_DECODE_HPP
#define X05_SLOT0_DECODE_HPP
#include <cstddef>
#include <cstdint>
namespace x05 {
constexpr std::uint8_t kSlotBytes = 8u;
constexpr std::uint8_t kSlotCount = 16u;
constexpr std::uint8_t kContextBaseRegister = 9u;
enum class slot_role : std::uint8_t {
    none = 0u,
    context_slot0_rcx = 1u,
    context_slot1_rdx = 2u,
    context_slot_generic = 3u
};
struct slot_access {
    std::uint8_t rex{0u};
    std::uint8_t opcode{0u};
    std::uint8_t modrm{0u};
    std::uint8_t sib{0u};
    std::uint8_t mod{0u};
    std::uint8_t reg{0u};
    std::uint8_t base{0u};
    std::uint8_t index{0u};
    std::uint8_t scale{0u};
    std::uint8_t slot{0u};
    std::uint8_t size_bytes{0u};
    std::uint8_t length{0u};
    std::uint32_t displacement{0u};
    const char* source{""};
    const char* base_register{""};
    slot_role role{slot_role::none};
};
bool decode_slot_store(const std::uint8_t* p, std::size_t n, slot_access& out) noexcept;
const char* role_name(slot_role role) noexcept;
std::uint64_t slot_address(std::uint64_t context_base, std::uint8_t slot) noexcept;
std::uint8_t slot_offset(std::uint8_t slot) noexcept;
}
#endif
