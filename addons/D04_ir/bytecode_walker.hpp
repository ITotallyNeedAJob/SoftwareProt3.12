#pragma once
#include "table_source.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace b01 {
struct PeSectionView {
    std::string name;
    std::uint32_t va = 0u;
    std::uint32_t vs = 0u;
    std::uint32_t raw_size = 0u;
    std::uint32_t raw_ptr = 0u;
    std::uint32_t characteristics = 0u;
    bool executable() const noexcept { return (characteristics & 0x20000000u) != 0u; }
    std::uint32_t span() const noexcept {
        return vs > raw_size ? vs : raw_size;
    }
};
struct PeImageView {
    std::string path;
    std::string bytes;
    std::uint16_t machine = 0u;
    std::uint32_t image_base = 0u;
    std::uint32_t size_of_image = 0u;
    std::uint32_t size_of_headers = 0u;
    std::vector<PeSectionView> sections;
};
struct DecodedInsn {
    std::uint32_t bc_rva = 0u;
    std::uint8_t opcode = 0u;
    std::uint8_t length = 0u;
    std::uint8_t operand_size = 0u;
    std::array<std::uint8_t, 4> operand{};
    std::uint32_t handler_rva = 0u;
    std::string section;
    std::string bytes_hex;
};
class LengthMap {
public:
    bool load(const std::string& path, std::string* error);
    void load_c2a10() noexcept;
    bool known(std::uint8_t opcode) const noexcept { return length_[opcode] != 0u; }
    std::uint8_t length(std::uint8_t opcode) const noexcept { return length_[opcode]; }
    const std::string& source() const noexcept { return source_; }
private:
    std::array<std::uint8_t, 256u> length_{};
    std::string source_;
};
class BytecodeWalker {
public:
    bool load_image(const std::string& path, std::string* error);
    bool set_table(const OpcodeTableSource& table, std::string* error);
    void set_lengths(const LengthMap& lengths) noexcept { lengths_ = lengths; }
    const PeImageView& image() const noexcept { return image_; }
    const OpcodeTableSource& table() const noexcept { return table_; }
    const LengthMap& lengths() const noexcept { return lengths_; }
    bool decode(std::uint32_t head_rva, std::size_t max_insns,
                std::vector<DecodedInsn>& out, std::string* error) const;
    std::string section_of(std::uint32_t rva) const noexcept;
private:
    bool rva_to_offset(std::uint32_t rva, std::size_t& offset,
                       std::string* error) const;
    PeImageView image_;
    OpcodeTableSource table_;
    LengthMap lengths_;
};
}
