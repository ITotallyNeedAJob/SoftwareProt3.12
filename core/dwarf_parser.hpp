#ifndef VMPFILE_DWARF_PARSER_HPP
#define VMPFILE_DWARF_PARSER_HPP
#include "parser_common.hpp"
#include <functional>
#include <string>
#include <vector>
namespace vmpfile {
enum DwarfEncoding : std::uint8_t {
    kEhPeAbsptr = 0x00, kEhPeOmit = 0xff,
    kEhPeUleb128 = 0x01, kEhPeUdata2 = 0x02, kEhPeUdata4 = 0x03,
    kEhPeUdata8 = 0x04, kEhPeSleb128 = 0x09, kEhPeSdata2 = 0x0a,
    kEhPeSdata4 = 0x0b, kEhPeSdata8 = 0x0c, kEhPeSigned = 0x08,
    kEhPePcrel = 0x10, kEhPeTextrel = 0x20, kEhPeDatarel = 0x30,
    kEhPeFuncrel = 0x40, kEhPeAligned = 0x50, kEhPeIndirect = 0x80
};
enum DwarfCfa : std::uint8_t {
    kCfaNop = 0x0, kCfaSetLoc = 0x1, kCfaAdvanceLoc1 = 0x2,
    kCfaAdvanceLoc2 = 0x3, kCfaAdvanceLoc4 = 0x4,
    kCfaOffsetExtended = 0x5, kCfaRestoreExtended = 0x6,
    kCfaUndefined = 0x7, kCfaSameValue = 0x8, kCfaRegister = 0x9,
    kCfaRememberState = 0xa, kCfaRestoreState = 0xb,
    kCfaDefCfa = 0xc, kCfaDefCfaRegister = 0xd,
    kCfaDefCfaOffset = 0xe, kCfaDefCfaExpression = 0xf,
    kCfaExpression = 0x10, kCfaOffsetExtendedSf = 0x11,
    kCfaDefCfaSf = 0x12, kCfaDefCfaOffsetSf = 0x13,
    kCfaValOffset = 0x14, kCfaValOffsetSf = 0x15,
    kCfaValExpression = 0x16,
    kCfaAdvanceLoc = 0x40, kCfaOffset = 0x80, kCfaRestore = 0xc0,
    kCfaGnuArgsSize = 0x2e, kCfaGnuNegativeOffsetExtended = 0x2f
};
enum CompactMode : std::uint32_t {
    kUnwindX8664ModeMask = 0x0f000000,
    kUnwindX8664RbpFrame = 0x01000000,
    kUnwindX8664StackImmd = 0x02000000,
    kUnwindX8664StackInd = 0x03000000,
    kUnwindX8664Dwarf = 0x04000000,
    kUnwindX86ModeMask = 0x0f000000,
    kUnwindX86EbpFrame = 0x01000000,
    kUnwindX86StackImmd = 0x02000000,
    kUnwindX86StackInd = 0x03000000,
    kUnwindX86Dwarf = 0x04000000
};
enum X64Reg : std::uint32_t {
    kX64Rax = 0, kX64Rdx = 1, kX64Rcx = 2, kX64Rbx = 3,
    kX64Rsi = 4, kX64Rdi = 5, kX64Rbp = 6, kX64Rsp = 7,
    kX64R12 = 12, kX64R13 = 13, kX64R14 = 14, kX64R15 = 15,
    kX64RetAddr = 16
};
enum X86Reg : std::uint32_t {
    kX86Eax = 0, kX86Edx = 1, kX86Ecx = 2, kX86Ebx = 3,
    kX86Esi = 4, kX86Edi = 5, kX86Ebp = 6, kX86Esp = 7,
    kX86RetAddr = 8
};
class EncodedData : public std::vector<std::uint8_t> {
public:
    explicit EncodedData(std::uint64_t address = 0, unsigned pointer_size = 4)
        : address_(address), pointer_size_(pointer_size) {}
    void read(void *buf, std::size_t count, std::size_t *pos) const;
    std::uint8_t read_byte(std::size_t *pos) const;
    std::uint16_t read_word(std::size_t *pos) const;
    std::uint32_t read_dword(std::size_t *pos) const;
    std::uint64_t read_qword(std::size_t *pos) const;
    std::uint64_t read_uleb128(std::size_t *pos) const;
    std::int64_t read_sleb128(std::size_t *pos) const;
    std::string read_string(std::size_t *pos) const;
    std::uint32_t read_unsigned(std::size_t *pos) const;
    std::uint64_t read_encoding(std::uint8_t encoding, std::size_t *pos) const;
    void write_uleb128(std::uint64_t value);
    void write_sleb128(std::int64_t value);
    void write_string(const std::string &str);
    void write_byte(std::uint8_t value);
    void write_word(std::uint16_t value);
    void write_dword(std::uint32_t value);
    void write_qword(std::uint64_t value);
    void write(const void *buf, std::size_t count);
    void write_encoding(std::uint8_t encoding, std::uint64_t value);
    std::size_t encoding_size(std::uint8_t encoding) const;
    std::uint64_t address() const { return address_; }
    unsigned pointer_size() const { return pointer_size_; }
    void set_address(std::uint64_t a) { address_ = a; }
private:
    std::uint64_t address_;
    unsigned pointer_size_;
};
struct CommonInformationEntry {
    std::uint8_t version = 0;
    std::string augmentation;
    std::uint64_t code_alignment_factor = 0;
    std::uint64_t data_alignment_factor = 0;
    std::uint8_t return_address_register = 0;
    std::uint8_t fde_encoding = kEhPeAbsptr;
    std::uint8_t lsda_encoding = kEhPeOmit;
    std::uint8_t personality_encoding = kEhPeOmit;
    std::uint64_t personality_routine = 0;
    std::vector<std::uint8_t> initial_instructions;
    void rebase(std::uint64_t delta_base) {
        if (personality_routine) personality_routine += delta_base;
    }
};
struct FrameDescriptionEntry {
    std::uint64_t initial_location = 0;
    std::uint64_t address_range = 0;
    std::vector<std::uint8_t> instructions;
    const CommonInformationEntry *cie = nullptr;
};
struct EhFrame {
    std::vector<CommonInformationEntry> cies;
    std::vector<std::size_t> cie_offsets;
    std::vector<FrameDescriptionEntry> fdes;
};
EhFrame parse_eh_frame(View section, std::uint64_t section_address,
                       unsigned pointer_size, bool little, bool debug_frame = false);
EhFrame clone_eh_frame(const EhFrame &src);
void rebase_eh_frame(EhFrame &frame, std::uint64_t delta_base);
class DwarfParser {
public:
    enum RegisterSavedWhere {
        kRegisterUnused, kRegisterInCfa, kRegisterOffsetFromCfa,
        kRegisterInRegister, kRegisterAtExpression, kRegisterIsExpression
    };
    static const std::size_t kMaxRegisterNumber = 120;
    struct RegisterLocation {
        RegisterSavedWhere location = kRegisterUnused;
        std::int64_t value = 0;
    };
    struct PrologInfo {
        std::uint32_t cfa_register = 0;
        std::int32_t cfa_register_offset = 0;
        std::int64_t cfa_expression = 0;
        std::uint32_t sp_extra_arg_size = 0;
        std::uint32_t code_offset_at_stack_decrement = 0;
        std::uint8_t register_saved_twice_in_cie = 0;
        bool registers_in_other_registers = false;
        bool register_saved_more_than_once = false;
        bool cfa_offset_was_negative = false;
        bool same_value_used = false;
        RegisterLocation saved_registers[kMaxRegisterNumber];
    };
    static std::uint32_t create_compact_encoding(
        const CommonInformationEntry &cie,
        const std::vector<std::uint8_t> &fde_instructions,
        std::uint64_t start, unsigned pointer_size, bool little,
        const std::function<bool(std::uint64_t, std::uint32_t &)> &code_reader);
    static bool parse_instructions(const std::vector<std::uint8_t> &instructions,
                                   const CommonInformationEntry &cie,
                                   PrologInfo &info,
                                   std::size_t *end_pos = nullptr);
private:
    static std::uint32_t get_rbp_encoded_register(std::uint32_t reg,
        std::int32_t delta, bool &failure);
    static std::uint32_t get_ebp_encoded_register(std::uint32_t reg,
        std::int32_t delta, bool &failure);
    static std::uint32_t create_x64(const CommonInformationEntry &cie,
        std::uint64_t start, PrologInfo &p, unsigned pointer_size, bool little,
        const std::function<bool(std::uint64_t, std::uint32_t &)> &code_reader);
    static std::uint32_t create_x32(const CommonInformationEntry &cie,
        std::uint64_t start, PrologInfo &p, unsigned pointer_size, bool little,
        const std::function<bool(std::uint64_t, std::uint32_t &)> &code_reader);
};
}
#endif
