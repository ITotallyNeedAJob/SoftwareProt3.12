#ifndef VMP312_STUB_CHAIN_312_HPP
#define VMP312_STUB_CHAIN_312_HPP
#include "vm_312.hpp"
#include <cstddef>
#include <cstdint>
namespace vmp312 {
struct DecodedStub312 {
    StubFamily312 family{StubFamily312::AddR64Imm32};
    StageKind312 stage{StageKind312::Pop};
    Reg312 reg{Reg312::Rax};
    AluOp312 alu{AluOp312::None};
    std::uint8_t disp{0u};
    std::uint8_t stage_len{0u};
    std::uint8_t add_len{0u};
    std::uint8_t jmp_len{0u};
    std::uint8_t total_len{0u};
    std::uint32_t imm_u{0u};
    bool prefix_present{false};
};
std::int32_t imm_signed_312(std::uint32_t imm_u) noexcept;
std::uint64_t sign_extend_delta64_312(std::uint32_t imm_u) noexcept;
std::uint32_t resolve_call_trampoline_rva(std::uint32_t call_end_rva, std::uint32_t imm_u) noexcept;
std::uint64_t resolve_call_trampoline_va(std::uint64_t call_end_va, std::uint32_t imm_u) noexcept;
bool decode_hex_312(const char* hex, std::size_t hex_len, std::uint8_t* out, std::size_t cap, std::size_t& out_len) noexcept;
bool decode_stub_312(const std::uint8_t* bytes, std::size_t size, DecodedStub312& out) noexcept;
bool verify_resolved_312(const ResolvedRecord312& record, DecodedStub312* decoded_out = nullptr) noexcept;
}
#endif
