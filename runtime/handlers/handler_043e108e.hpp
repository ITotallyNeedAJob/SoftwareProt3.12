#pragma once
#include "handlers/contexts/handler_043e108e_context.hpp"
#include <cstdint>
namespace w209 {
namespace h3e108e {
inline constexpr std::uint32_t kEntryRva   = 0x043E108Eu;
inline constexpr std::uint32_t kHelperRva  = 0x041F1FADu;
inline constexpr std::uint32_t kTailRva    = 0x042D46E6u;
inline constexpr std::uint32_t kFoldImm     = 0x3C964092u;
inline constexpr std::uint32_t kFoldSub     = 0x3AE4864Du;
inline constexpr std::uint32_t kFoldedEdx   = kFoldImm - kFoldSub;
inline constexpr std::uint32_t kFetchBias  = 0x1B1BA49u;
inline constexpr std::uint32_t kFetchStep  = 4u;
inline constexpr std::uint32_t kReturnOffset = 0x1Au;
inline constexpr std::uint32_t kHelperRawBias = 0x1B1BA45u;
inline constexpr std::uint32_t kEaxLeaBias    = 0x5D5523D5u;
inline constexpr std::uint32_t kTailBias      = 0xFFEF363Eu;
inline constexpr std::uint32_t kXorKeyInvariant = 0xFE840F00u;
inline constexpr std::uint32_t kDecodedInvariant = 0xFFE1F702u;
inline constexpr std::uint32_t kObservedEax      = 0xA2AAD82Bu;
inline constexpr std::uint32_t kObservedEflags   = 0x213u;
bool execute(devirt::vmctx::FullVmContext& ctx);
}
}
