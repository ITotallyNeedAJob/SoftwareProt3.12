#ifndef X08_IRETQ_GATE_HPP
#define X08_IRETQ_GATE_HPP
#include <array>
#include <cstddef>
#include <cstdint>
namespace x08 {
enum class GateOp : std::uint8_t { Iretq, AddBlAl, Cld, XorDlImm8, PopRcx, AdcRcxImm32, JmpRcx, DecR11b, RorR8dImm8 };
struct GateInsn { GateOp op; std::uint8_t length; std::uint32_t imm; std::uint64_t address; };
enum class DecodeStatus : std::uint8_t { Ok, NullPtr, ShortInput, NotIretq, TruncatedInsn };
struct GateDecode { DecodeStatus status; std::uint64_t address; std::array<GateInsn, 9u> insns; std::size_t count; };
struct IretqFrame { std::uint64_t rip; std::uint64_t cs; std::uint64_t rflags; std::uint64_t rsp; std::uint64_t ss; };
enum class FrameStatus : std::uint8_t { Ok, NullPtr, ShortFrame };
struct CpuState { std::uint64_t rip; std::uint16_t cs; std::uint64_t rflags; std::uint64_t rsp; std::uint16_t ss; std::uint8_t cpl; };
enum class ExecStatus : std::uint8_t { Ok, BadCsReserved, BadSsReserved, BadCsRpl, VmFlagSet };
struct ExecResult { ExecStatus status; CpuState state; };
struct TailResult { bool ok; std::uint64_t rcx; std::uint64_t target; std::uint8_t carry; };
extern const std::uint8_t kGateBytes[25u];
extern const std::uint64_t kGateFileOffset;
extern const std::size_t kFrameBytes;
DecodeStatus decode_iretq_gate(const std::uint8_t* p, std::size_t n, std::uint64_t address, GateDecode& out) noexcept;
FrameStatus load_frame(const std::uint8_t* p, std::size_t n, IretqFrame& out) noexcept;
ExecResult execute_iretq(const IretqFrame& frame, std::uint64_t old_rsp, std::uint16_t old_ss, std::uint8_t cpl) noexcept;
TailResult execute_tail(const GateDecode& gate, std::uint64_t popped, std::uint8_t carry_in) noexcept;
const char* decode_status_name(DecodeStatus s) noexcept;
const char* exec_status_name(ExecStatus s) noexcept;
const char* gate_op_name(GateOp op) noexcept;
}
#endif
