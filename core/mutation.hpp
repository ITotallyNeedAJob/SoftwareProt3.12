#pragma once
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <vector>
namespace vmp {
namespace mutation {
struct Evidence {
    const char* id;
    std::uint32_t rva;
    const char* bytes_hex;
    const char* meaning;
    const char* source;
};
extern const Evidence kEvidence[];
extern const std::size_t kEvidenceCount;
class ByteBuffer {
public:
    void u8(std::uint8_t b);
    void raw(std::initializer_list<std::uint8_t> bs);
    void u32le(std::uint32_t v);
    void i32le(std::int32_t v);
    void append(const std::vector<std::uint8_t>& v);
    const std::vector<std::uint8_t>& data() const noexcept { return buf_; }
    std::size_t size() const noexcept { return buf_.size(); }
    void clear() noexcept { buf_.clear(); }
private:
    std::vector<std::uint8_t> buf_;
};
class BuildRng {
public:
    explicit BuildRng(std::uint32_t seed) noexcept;
    std::uint32_t next() noexcept;
    std::uint32_t range(std::uint32_t n) noexcept;
    std::uint8_t byte() noexcept;
    std::uint32_t imm32() noexcept;
    std::uint32_t state() const noexcept { return s_; }
    void reseed(std::uint32_t seed) noexcept;
private:
    std::uint32_t s_;
};
class KeyStream {
public:
    explicit KeyStream(std::uint32_t seed) noexcept;
    std::uint32_t mix(std::uint32_t d) noexcept;
    std::uint8_t mix8(std::uint8_t d8) noexcept;
    std::uint32_t key() const noexcept { return k_; }
    std::uint8_t key8() const noexcept { return static_cast<std::uint8_t>(k_); }
    void reset(std::uint32_t seed) noexcept;
private:
    std::uint32_t k_;
};
std::uint32_t rotl32(std::uint32_t x, unsigned n) noexcept;
std::uint32_t rotr32(std::uint32_t x, unsigned n) noexcept;
std::uint32_t bswap32(std::uint32_t x) noexcept;
std::uint8_t rotl8(std::uint8_t x, unsigned n) noexcept;
std::uint8_t rotr8(std::uint8_t x, unsigned n) noexcept;
std::uint32_t load32le(const std::uint8_t* p) noexcept;
enum class Reg32 : std::uint8_t {
    Eax = 0, Ecx = 1, Edx = 2, Ebx = 3,
    Esp = 4, Ebp = 5, Esi = 6, Edi = 7
};
enum class Shift : std::uint8_t {
    Rol = 0, Ror = 1, Rcl = 2, Rcr = 3,
    Shl = 4, Shr = 5, Sal = 6, Sar = 7
};
std::uint8_t reg_code(Reg32 r) noexcept;
void emit_inc(ByteBuffer& out, Reg32 r);
void emit_dec(ByteBuffer& out, Reg32 r);
void emit_shift_imm(ByteBuffer& out, Reg32 r, Shift s, std::uint8_t count);
void emit_shift_cl(ByteBuffer& out, Reg32 r, Shift s);
void emit_neg(ByteBuffer& out, Reg32 r);
void emit_not(ByteBuffer& out, Reg32 r);
void emit_xor_imm(ByteBuffer& out, Reg32 r, std::uint32_t imm);
void emit_xor_reg(ByteBuffer& out, Reg32 dst, Reg32 src);
void emit_add_imm(ByteBuffer& out, Reg32 r, std::uint32_t imm);
void emit_sub_imm(ByteBuffer& out, Reg32 r, std::uint32_t imm);
void emit_and_imm(ByteBuffer& out, Reg32 r, std::uint32_t imm);
void emit_or_reg(ByteBuffer& out, Reg32 dst, Reg32 src);
void emit_bswap(ByteBuffer& out, Reg32 r);
void emit_xchg(ByteBuffer& out, Reg32 a, Reg32 b);
void emit_mov_imm(ByteBuffer& out, Reg32 r, std::uint32_t imm);
void emit_ret(ByteBuffer& out);
void emit_adc_imm8(ByteBuffer& out, Reg32 r, std::uint8_t imm8);
void emit_sbb_imm(ByteBuffer& out, Reg32 r, std::uint32_t imm);
void emit_setcc(ByteBuffer& out, std::uint8_t cc, Reg32 r);
void emit_btr(ByteBuffer& out, Reg32 dst, Reg32 src);
void emit_int_imm8(ByteBuffer& out, std::uint8_t vector);
void emit_push(ByteBuffer& out, Reg32 r);
void emit_pop(ByteBuffer& out, Reg32 r);
void emit_cwde(ByteBuffer& out);
void emit_cdq(ByteBuffer& out);
void emit_lea(ByteBuffer& out, Reg32 dst, Reg32 base, Reg32 index,
              std::uint8_t scale, std::int32_t disp);
void emit_mem_rol_byte(ByteBuffer& out, Reg32 idx, std::uint32_t neg_disp,
                       std::uint8_t count);
void emit_mem_neg_dword(ByteBuffer& out, Reg32 idx, std::uint32_t neg_disp);
void emit_mem_neg_word(ByteBuffer& out, Reg32 idx, std::uint32_t neg_disp);
void emit_mem_xchg_dword(ByteBuffer& out, Reg32 idx, std::uint32_t neg_disp,
                         Reg32 src);
void emit_mem_sal_word(ByteBuffer& out, Reg32 idx, std::uint32_t neg_disp,
                       std::uint8_t count);
void emit_mem_sub_ax_word(ByteBuffer& out, Reg32 idx, std::uint32_t neg_disp);
void emit_junk_burst(ByteBuffer& out, BuildRng& rng, unsigned count);
struct UnfoldResult {
    bool ok;
    Reg32 reg;
    std::int32_t delta;
    std::uint32_t imm;
};
UnfoldResult unfold_mov_lea(const std::uint8_t* code, std::size_t n) noexcept;
struct LeaExpr {
    bool ok;
    Reg32 dst;
    Reg32 base;
    Reg32 index;
    std::uint8_t scale;
    std::int32_t disp;
};
LeaExpr decode_lea(const std::uint8_t* code, std::size_t n) noexcept;
enum class Predicate : std::uint8_t {
    Zero,
    NonZero,
    CarryClear,
    OverflowClear
};
void emit_opaque_jcc(ByteBuffer& out, Reg32 r, Predicate p, std::int32_t rel32);
struct OpaqueInfo {
    bool ok;
    Predicate pred;
    std::uint8_t cc;
};
OpaqueInfo is_opaque_jcc(const std::uint8_t* code, std::size_t n) noexcept;
void emit_dispatch_stub(ByteBuffer& out, std::uint32_t addend);
void emit_trampoline(ByteBuffer& out, std::int32_t rel32);
void emit_indirect_jmp(ByteBuffer& out, Reg32 r);
struct FlatBlock {
    std::uint32_t id;
    std::vector<std::uint8_t> code;
    std::uint32_t next;
};
std::vector<std::uint8_t> flatten_cfg(const std::vector<FlatBlock>& blocks);
void self_mod_xor_decode(std::uint8_t* data, std::size_t n, std::uint8_t key) noexcept;
bool is_self_mod_write(const std::uint8_t* code, std::size_t n) noexcept;
void emit_self_mod_decoder(ByteBuffer& out, std::uint8_t key,
                           std::uint32_t length, std::uint32_t body_offset);
std::vector<std::uint8_t> mutate_function(const std::vector<std::uint8_t>& body,
                                          std::uint32_t seed);
namespace seed {
constexpr std::uint32_t kRollingKeyVmhit = 0xDC5C812Bu;
constexpr std::uint32_t kRollingKeyVmhitNext = 0x23A3796Au;
constexpr std::uint32_t kRollingKeyW217 = 0x07C48483u;
constexpr std::uint32_t kRollingKeyW217Next = 0xF8C7AB11u;
constexpr std::uint32_t kKeyReset = 0x9C3B50BFu;
constexpr std::uint32_t kContextMagic = 0xBDB14F3Eu;
constexpr std::uint32_t kDispatchAddend = 0x00014A7Eu;
}
}
}
