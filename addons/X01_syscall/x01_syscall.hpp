#ifndef X01_SYSCALL_HPP
#define X01_SYSCALL_HPP
#include <cstddef>
#include <cstdint>
namespace x01 {
enum class Kind : unsigned { None = 0u, PushImm32, CallRel32, Syscall, MovRdxStack, MovStackImm32, PushStack, Popfq, LeaRsp, MovEsiImm32, Ret, Count };
struct Insn { Kind kind; std::uint32_t offset; std::uint32_t length; std::uint32_t imm; std::int32_t rel; const char* mnemonic; };
struct StubDecode { bool ok; std::uint32_t count; std::uint32_t consumed; std::uint32_t syscall_offset; std::uint32_t popfq_offset; std::uint32_t cleanup_offset; std::uint32_t cleanup_imm; std::uint32_t mov_imm; const char* error; Insn insns[11u]; };
struct ControlOp { Kind kind; std::uint32_t length; std::uint32_t imm; };
struct SyscallSpec { std::uint32_t build; std::uint32_t id; const char* name; };
extern const std::uint8_t kConStub[96u];
extern const std::uint8_t kSelftestStub[8u];
constexpr std::uint32_t kConStubRva = 0x03F57E74u;
constexpr std::uint32_t kConStubFileOffset = 0x01795474u;
constexpr std::uint32_t kConStubSize = 96u;
constexpr std::uint32_t kSyscallOffset = 0x0Au;
constexpr std::uint32_t kPopfqOffset = 0x23u;
constexpr std::uint32_t kCleanupOffset = 0x24u;
constexpr std::uint32_t kDecodedBytes = 0x33u;
bool decode_syscall(const std::uint8_t* p, std::size_t n, ControlOp& out) noexcept;
bool decode_popfq(const std::uint8_t* p, std::size_t n, ControlOp& out) noexcept;
bool decode_cleanup(const std::uint8_t* p, std::size_t n, ControlOp& out) noexcept;
bool decode_ret(const std::uint8_t* p, std::size_t n, ControlOp& out) noexcept;
bool parse_mov_eax_imm32(const std::uint8_t* p, std::size_t n, std::uint32_t& id) noexcept;
StubDecode decode_stub(const std::uint8_t* p, std::size_t n) noexcept;
const char* kind_name(Kind k) noexcept;
std::size_t syscall_table_size() noexcept;
SyscallSpec syscall_spec(std::size_t i) noexcept;
std::uint32_t syscall_id_for_build(std::uint32_t build) noexcept;
}
#endif
