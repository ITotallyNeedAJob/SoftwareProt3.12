#pragma once
#include "handlers/contexts/devirt_context_forwarder.hpp"
#include <cstdint>
namespace w216_h21a8a0 {
inline constexpr std::uint32_t kMovEaxConst   = 0x81269E9Cu;
inline constexpr std::uint32_t kEaxAfterDec   = 0x81269E9Bu;
inline constexpr std::uint32_t kLeaSub1       = 0x1E8FCDF2u;
inline constexpr std::uint32_t kLeaSub2       = 0x24159888u;
inline constexpr std::uint32_t kXAddFold      = 0x024D3D36u;
inline constexpr std::uint32_t kAxXorDi       = 0x8126A3ADu;
inline constexpr std::uint32_t kWorkspaceDi   = 0x00003D36u;
inline constexpr std::uint32_t kFinalSlotM8   = 0x81268CADu;
inline constexpr std::uint32_t kFinalSlotM4   = 0x024DC636u;
struct DecodeTrace {
    std::uint32_t operand;
    std::uint32_t xor_key;
    std::uint32_t negated;
    std::uint32_t add1;
    std::uint32_t rol1;
    std::uint32_t decoded;
    std::uint32_t next_key;
    std::uint32_t ctx_after;
};
DecodeTrace decode_kernel(std::uint32_t operand, std::uint32_t key,
                          std::uint32_t ctx_pointer) noexcept;
inline std::uint32_t tail_key_update(std::uint32_t key,
                                     std::uint32_t eax) noexcept {
    return key ^ (0u - eax);
}
inline std::uint32_t tail_store_address(std::uint32_t edi,
                                        std::uint32_t ecx_folded) noexcept {
    return (edi + ecx_folded - 0x7FFFFFFFu) & 0xFFFFFFFFu;
}
inline constexpr std::uint16_t kTailStoredWord = 0x0020u;
inline constexpr std::uint32_t kTailEcxFold    = 0x7FFFFFFFu;
struct HandlerEffects {
    std::uint32_t operand{0u};
    std::uint32_t decoded{0u};
    std::uint32_t next_key{0u};
    std::uint32_t edi_after{0u};
    std::uint32_t ebp_after{0u};
    std::uint32_t eflags_after{0u};
    std::uint32_t next_handler{0u};
    std::uint32_t workspace[4]{};
    bool ok{false};
};
HandlerEffects handler_impl(devirt::vmctx::FullVmContext& ctx);
}
