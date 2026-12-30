#ifndef VMP311_X06_SLOT1_HPP
#define VMP311_X06_SLOT1_HPP
#include <cstddef>
#include <cstdint>
namespace vmp311 {
namespace x06 {
enum class SlotAccess : std::uint8_t {
None = 0u,
Load = 1u,
Store = 2u
};
enum class SlotStatus : std::uint8_t {
Ok = 0u,
NotRecovered = 1u
};
struct SlotOp {
SlotAccess access{SlotAccess::None};
SlotStatus status{SlotStatus::NotRecovered};
std::uint8_t slot{0u};
std::uint8_t reg{0u};
std::uint8_t width_bytes{0u};
std::uint8_t length{0u};
std::uint8_t disp8{0u};
bool sib{false};
};
struct VmContext64 {
std::uint64_t slots[16u]{};
};
struct SlotEvidence {
unsigned id;
const char* file;
std::uint64_t offset;
std::uint32_t rva;
const std::uint8_t* bytes;
std::size_t size;
SlotAccess access;
std::uint8_t reg;
bool sib;
};
extern const SlotEvidence kSlotEvidence[];
extern const std::size_t kSlotEvidenceCount;
const char* reg_name(std::uint8_t reg) noexcept;
const char* access_name(SlotAccess access) noexcept;
bool decode_slot1(const std::uint8_t* p, std::size_t n, SlotOp& out) noexcept;
bool slot_offset(std::uint8_t slot, std::uint8_t& offset) noexcept;
bool apply_slot1(const SlotOp& op, VmContext64& ctx, std::uint64_t* gprs, std::size_t gpr_count) noexcept;
}
}
#endif
