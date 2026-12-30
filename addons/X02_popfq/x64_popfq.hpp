#ifndef VMP311_X64_POPFQ_HPP
#define VMP311_X64_POPFQ_HPP
#include <array>
#include <cstddef>
#include <cstdint>
namespace vmp311 {
namespace x64 {
constexpr std::size_t kConPopfqEvidenceBytes = 96u;
constexpr std::size_t kGuiPopfqEvidenceBytes = 32u;
constexpr std::size_t kMemoryBytes = 0x1000u;
constexpr std::size_t kRspIndex = 4u;
constexpr std::uint64_t kRflagsWritableMask = 0x257FD5ULL;
constexpr std::uint64_t kRflagsFixedBit = 0x2ULL;
extern const std::uint8_t kConPopfqEvidence[kConPopfqEvidenceBytes];
extern const std::uint8_t kGuiPopfqEvidence[kGuiPopfqEvidenceBytes];
enum class PopfqOp : std::uint8_t { None = 0u, PushRsp, Popfq, LeaRsp };
struct PopfqInsn {
    PopfqOp op{PopfqOp::None};
    std::uint8_t length{0u};
    std::int64_t disp{0};
};
struct PopfqSequence {
    std::array<PopfqInsn, 3u> insn{};
    std::size_t count{0u};
};
struct X64VmContext {
    std::array<std::uint64_t, 16u> gpr{};
    std::uint64_t rip{0ULL};
    std::uint64_t rflags{0x2ULL};
    std::uint64_t memory_base{0ULL};
    std::array<std::uint8_t, kMemoryBytes> memory{};
    bool read64(std::uint64_t address, std::uint64_t& value) const noexcept;
    bool write64(std::uint64_t address, std::uint64_t value) noexcept;
};
struct PopfqTrace {
    std::uint64_t rsp_before{0ULL};
    std::uint64_t source_address{0ULL};
    std::uint64_t flags_raw{0ULL};
    std::uint64_t flags_applied{0ULL};
    std::uint64_t rsp_after_push{0ULL};
    std::uint64_t rsp_after_popfq{0ULL};
    std::uint64_t rsp_after_cleanup{0ULL};
    std::uint64_t rip_delta{0ULL};
};
bool decode_popfq_opcode(const std::uint8_t* p, std::size_t n, PopfqInsn& out) noexcept;
bool decode_popfq_sequence(const std::uint8_t* p, std::size_t n, PopfqSequence& out) noexcept;
bool apply_popfq_sequence(const std::uint8_t* p, std::size_t n, X64VmContext& ctx, PopfqTrace& trace) noexcept;
const char* popfq_op_name(PopfqOp op) noexcept;
}
}
#endif
