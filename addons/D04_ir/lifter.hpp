#pragma once
#include "bytecode_walker.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>
namespace b01 {
struct FullVmContext {
    std::array<std::uint32_t, 128u> R{};
    std::array<std::uint32_t, 512u> ds{};
    int dsp = 512;
    std::uint32_t bc_ip = 0u;
    std::uint32_t eflags = 0x202u;
    void push(std::uint32_t value) noexcept {
        if (dsp > 0) ds[static_cast<std::size_t>(--dsp)] = value;
    }
    std::uint32_t pop() noexcept {
        if (dsp < 512) return ds[static_cast<std::size_t>(dsp++)];
        return 0u;
    }
    bool valid() const noexcept { return dsp >= 0 && dsp <= 512; }
};
struct KernelRef {
    const char* id = nullptr;
    const char* family = nullptr;
    const char* name = nullptr;
    std::uint32_t evidence_rva = 0u;
};
struct SemanticEntry {
    std::string mnemonic;
    std::string handler_class;
    std::string source;
};
struct LiftStats {
    std::size_t instruction_count = 0u;
    std::vector<std::uint8_t> opcodes;
    std::vector<std::uint32_t> handler_rvas;
    std::vector<std::string> mnemonics;
    int final_dsp = 0;
    std::uint32_t final_bc_ip = 0u;
    std::size_t unresolved = 0u;
};
class Lifter {
public:
    bool load_semantics(const std::string& path, std::string* error);
    bool lift(const std::string& image_path, const OpcodeTableSource& table,
              std::uint32_t head_rva, const std::vector<DecodedInsn>& insns,
              std::string& c_source, LiftStats& stats, std::string* error) const;
    const std::string& semantics_source() const noexcept { return semantics_source_; }
    static KernelRef kernel_for_class(const std::string& handler_class) noexcept;
    std::string mnemonic_for(const DecodedInsn& insn) const;
private:
    SemanticEntry lookup(const DecodedInsn& insn) const;
    static std::string statement(const std::string& mnemonic,
                                 const DecodedInsn& insn,
                                 FullVmContext& ctx) noexcept;
    static std::string escape_comment(const std::string& text) noexcept;
    std::unordered_map<std::string, SemanticEntry> by_opcode_;
    std::unordered_map<std::uint32_t, SemanticEntry> by_handler_;
    std::string semantics_source_;
    bool semantics_loaded_ = false;
};
}
