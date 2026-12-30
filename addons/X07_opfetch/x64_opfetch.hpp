#ifndef X64_OPFETCH_HPP
#define X64_OPFETCH_HPP
#include <cstddef>
#include <cstdint>
namespace x64opfetch {
enum class Reg : std::uint8_t { Rax=0u, Rcx=1u, Rdx=2u, Rbx=3u, Rsp=4u, Rbp=5u, Rsi=6u, Rdi=7u, R8=8u, R9=9u, R10=10u, R11=11u, R12=12u, R13=13u, R14=14u, R15=15u, None=255u };
struct FetchDecode {
bool ok{false};
Reg bytecode_base{Reg::None};
std::uint8_t bytecode_width{0u};
Reg selector_src{Reg::None};
Reg selector_dst{Reg::None};
bool selector_signed{false};
std::uint8_t table_scale{0u};
Reg table_index{Reg::None};
std::int32_t table_disp32{0};
std::int32_t jump_rel32{0};
std::int16_t window_lo{0};
std::int16_t window_hi{0};
std::uint16_t window_bytes{0u};
std::size_t length{0u};
};
bool decode(const std::uint8_t* p, std::size_t n, FetchDecode& out) noexcept;
std::uint32_t table_offset(const FetchDecode& d, std::uint8_t selector) noexcept;
bool selector_in_bounds(const FetchDecode& d, std::uint8_t selector) noexcept;
const char* reg_name(Reg r) noexcept;
}
#endif
