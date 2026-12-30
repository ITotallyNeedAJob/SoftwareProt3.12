#ifndef VMP311_X64_EXTRA_HPP
#define VMP311_X64_EXTRA_HPP
#include <cstddef>
#include <cstdint>
namespace vmp311 {
namespace x64 {
namespace extra {
enum class Op : std::uint8_t { None = 0u, Swapgs, Sysret, Pushfq, ShadowStore, Ret, TailCall, SlotTable };
enum class Status : std::uint8_t { Ok = 0u, NullPtr, ShortInput, NotMatched, NotRecovered };
struct Evidence {
unsigned id;
const char* file;
std::uint64_t offset;
std::uint32_t rva;
const std::uint8_t* bytes;
std::size_t size;
};
struct Insn {
Op op{Op::None};
std::uint8_t length{0u};
std::uint8_t reg{0u};
std::int64_t disp{0};
std::int32_t rel{0};
};
struct Context {
std::uint64_t gpr[16u]{};
std::uint64_t rip{0ULL};
std::uint64_t rflags{0x2ULL};
std::uint64_t cs{0x33ULL};
std::uint64_t gs_base{0ULL};
std::uint64_t kernel_gs_base{0ULL};
std::uint8_t memory[0x1000u]{};
std::uint64_t memory_base{0ULL};
};
struct Trace {
std::uint64_t old_rsp{0ULL};
std::uint64_t new_rsp{0ULL};
std::uint64_t old_rip{0ULL};
std::uint64_t new_rip{0ULL};
std::uint64_t old_rflags{0ULL};
std::uint64_t store_addr{0ULL};
std::uint64_t store_value{0ULL};
std::uint64_t old_gs{0ULL};
std::uint64_t new_gs{0ULL};
};
extern const std::uint8_t eSwapgsCon[12u];
extern const std::uint8_t eSwapgsGui[12u];
extern const std::uint8_t eSysretCon[12u];
extern const std::uint8_t eSysretGui[12u];
extern const std::uint8_t ePushfqCon[12u];
extern const std::uint8_t eShadowRcx[12u];
extern const std::uint8_t eShadowRdx[12u];
extern const std::uint8_t eShadowR8[12u];
extern const std::uint8_t eShadowR9[12u];
extern const std::uint8_t eRetGui[8u];
extern const std::uint8_t eTailCall[8u];
extern const Evidence kEvidence[];
extern const std::size_t kEvidenceCount;
Status decode(const std::uint8_t* p, std::size_t n, Insn& out) noexcept;
bool apply(const Insn& in, Context& ctx, Trace& trace) noexcept;
const char* op_name(Op op) noexcept;
const char* status_name(Status s) noexcept;
bool slot_table_status(std::uint8_t slot, Status& out) noexcept;
}
}
}
#endif
