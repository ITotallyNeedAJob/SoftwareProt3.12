#ifndef VMP311_X03_CLEANUP_HPP
#define VMP311_X03_CLEANUP_HPP
#include <cstddef>
#include <cstdint>
namespace vmp311 {
namespace x03 {
enum class CleanupKind : std::uint8_t {
None = 0u,
LeaRspImm8 = 1u,
LeaRspImm32 = 2u,
LeaRbpImm8 = 3u,
LeaRbpImm32 = 4u,
AddRspImm8 = 5u,
AddRspImm32 = 6u,
PopGpr = 7u,
Popfq = 8u
};
enum class RspEffect : std::uint8_t {
None = 0u,
AddImm = 1u,
SetFromRbp = 2u,
Pop = 3u,
PopFlags = 4u
};
struct CleanupOp {
CleanupKind kind{CleanupKind::None};
RspEffect effect{RspEffect::None};
std::uint8_t length{0u};
std::int64_t delta{0};
std::uint8_t reg{0u};
bool extended{false};
};
struct X64Context {
std::uint64_t rsp{0ULL};
std::uint64_t rbp{0ULL};
std::uint64_t rflags{0ULL};
std::uint64_t pop_source{0ULL};
};
bool decode_cleanup(const std::uint8_t* p, std::size_t n, CleanupOp& out) noexcept;
bool apply_cleanup(const CleanupOp& op, X64Context& ctx) noexcept;
const char* cleanup_name(CleanupKind kind) noexcept;
struct CleanupEvidence {
unsigned id;
const char* file;
std::uint64_t offset;
std::uint32_t rva;
const std::uint8_t* bytes;
std::size_t size;
};
extern const CleanupEvidence kCleanupEvidence[];
extern const std::size_t kCleanupEvidenceCount;
}
}
#endif
