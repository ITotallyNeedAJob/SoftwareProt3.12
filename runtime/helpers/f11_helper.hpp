#pragma once
#include "devirt/vm_context_full.hpp"
#include "devirt/types.hpp"
#include <cstdint>
namespace devirt {
namespace native {
void vm_f11_helper(devirt::vmctx::FullVmContext& ctx);
std::uint32_t vm_f11_helper(devirt::X86Context& ctx,
                            std::uint32_t popped_dword,
                            std::uint32_t entry_eflags);
}
}
namespace w222 {
namespace f11 {
inline constexpr std::uint32_t kEntry        = 0x0559B717u;
inline constexpr std::uint32_t kTakenBlock   = 0x0554BD82u;
inline constexpr std::uint32_t kJmpFall      = 0x0559B734u;
inline constexpr std::uint32_t kJmpTaken     = 0x0554BDEDu;
inline constexpr std::uint32_t kLeaBias      = 0x52B29033u;
inline constexpr std::uint32_t kEdiBias      = 0x000000E0u;
inline constexpr std::uint32_t kJmpBias      = 0x000F49F5u;
inline constexpr std::uint32_t kAndDisp      = 0x68DC0000u;
inline constexpr std::uint32_t kXorImm       = 0x9B07D9B9u;
inline constexpr std::uint32_t kLea2Disp     = 0x64243E2Au;
inline constexpr std::uint32_t kEdxImm       = 0xF62FCDBFu;
bool jl_taken_from_entry_cl(std::uint8_t entry_cl) noexcept;
struct Outcome {
    std::uint32_t tail_target{0u};
    bool          taken{false};
    bool          stack_read_ok{true};
};
Outcome run(devirt::vmctx::FullVmContext& ctx);
}
}
