#pragma once
#include "devirt/vm_context_full.hpp"
#include <cstdint>
namespace devirt {
namespace native {
using X86Context = devirt::vmctx::FullVmContext;
void vm_f10_addr_helper(X86Context& ctx);
}
}
namespace w221 {
namespace f10 {
inline constexpr std::uint32_t kEntry          = 0x056126D7u;
inline constexpr std::uint32_t kJmpTail        = 0x0561272Fu;
inline constexpr std::uint32_t kReturnSite     = 0x044C5748u;
inline constexpr std::uint32_t kAfterStores    = 0x044C5759u;
inline constexpr std::uint32_t kSeedEax        = 0x7FBB853Au;
inline constexpr std::uint32_t kEaxRolFold     = 0x53A7FBB9u;
inline constexpr std::uint32_t kXorImm         = 0x4128E1A1u;
inline constexpr std::uint32_t kEcxAtTail      = 0xABBEFBB9u;
inline constexpr std::uint32_t kEaxAtTail      = 0xFFFFD613u;
inline constexpr std::uint32_t kEdxAtTail      = 0x81BB853Au;
inline constexpr std::uint32_t kCtx16Disp      = 0x84FEE6AAu;
inline constexpr std::uint32_t kCtx32Disp      = 0x84FEE6A6u;
std::uint32_t mutate_c7(std::uint32_t ecx_in) noexcept;
struct Outcome {
    std::uint32_t tail_target{0u};
    std::uint32_t final_eip{0u};
    std::uint32_t ctx16_addr{0u};
    std::uint32_t ctx32_addr{0u};
    std::uint16_t ctx16_value{0u};
    std::uint32_t ctx32_value{0u};
    bool stack_write_ok{true};
    bool edi_read_ok{true};
    bool xmm_read_ok{true};
    bool store16_ok{true};
    bool store32_ok{true};
};
Outcome run(devirt::vmctx::FullVmContext& ctx);
}
}
