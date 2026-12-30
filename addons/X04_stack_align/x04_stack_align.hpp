#ifndef X04_STACK_ALIGN_HPP
#define X04_STACK_ALIGN_HPP
#include <cstddef>
#include <cstdint>
namespace x04 {
enum class OpKind : unsigned { None, Align, Cleanup, CallRel32, Popfq };
struct ControlOp {
    OpKind kind;
    std::size_t length;
    std::int64_t mask;
    std::int64_t disp;
};
constexpr std::uint64_t kStackAlign = 16u;
constexpr std::uint64_t kEntryRspMod16 = 8u;
bool decode(const std::uint8_t* p, std::size_t n, ControlOp& out) noexcept;
bool decode_sequence(const std::uint8_t* p, std::size_t n, ControlOp* out, std::size_t cap, std::size_t& count, std::size_t& consumed) noexcept;
std::uint64_t apply(const ControlOp& op, std::uint64_t rsp) noexcept;
std::uint64_t entry_rsp_mod16(std::uint64_t rsp) noexcept;
}
#endif
