#include <string>
#include "bytecode_walker.hpp"
#include "json_util.hpp"
#include <algorithm>
#include <cstring>
#include <iomanip>
#include <sstream>
namespace b01 {
namespace {
std::uint16_t read_u16(const std::string& bytes, std::size_t off) noexcept {
    return static_cast<std::uint16_t>(
        static_cast<std::uint16_t>(static_cast<std::uint8_t>(bytes[off])) |
        (static_cast<std::uint16_t>(static_cast<std::uint8_t>(bytes[off + 1u])) << 8u));
}
std::uint32_t read_u32(const std::string& bytes, std::size_t off) noexcept {
    return static_cast<std::uint32_t>(static_cast<std::uint8_t>(bytes[off])) |
           (static_cast<std::uint32_t>(static_cast<std::uint8_t>(bytes[off + 1u])) << 8u) |
           (static_cast<std::uint32_t>(static_cast<std::uint8_t>(bytes[off + 2u])) << 16u) |
           (static_cast<std::uint32_t>(static_cast<std::uint8_t>(bytes[off + 3u])) << 24u);
}
std::string hex_bytes(const std::string& bytes, std::size_t off, std::size_t count) {
    std::ostringstream out;
    out << std::hex << std::setfill('0');
    for (std::size_t i = 0u; i < count; ++i) {
        out << std::setw(2) << static_cast<unsigned int>(static_cast<std::uint8_t>(bytes[off + i]));
    }
    return out.str();
}
std::string hex32(std::uint32_t value) {
    std::ostringstream out;
    out << "0x" << std::hex << std::setfill('0') << std::setw(8) << value;
    return out.str();
}
std::string hex8(unsigned int value) {
    std::ostringstream out;
    out << "0x" << std::hex << std::setfill('0') << std::setw(2) << value;
    return out.str();
}
}
void LengthMap::load_c2a10() noexcept {
    static constexpr std::uint8_t kMap[256u] = {
        0x01,0x01,0x01,0x02,0x01,0x01,0x01,0x01,0x01,0x02,0x02,0x01,0x01,0x02,0x00,0x01,
        0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x00,0x02,0x01,
        0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
        0x01,0x03,0x02,0x01,0x01,0x01,0x01,0x01,0x00,0x00,0x02,0x01,0x01,0x01,0x05,0x01,
        0x01,0x02,0x01,0x02,0x01,0x01,0x01,0x01,0x01,0x02,0x01,0x05,0x01,0x02,0x00,0x01,
        0x01,0x00,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x00,0x01,0x01,
        0x02,0x01,0x01,0x01,0x01,0x02,0x01,0x02,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
        0x02,0x01,0x02,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
        0x01,0x03,0x01,0x01,0x02,0x01,0x01,0x01,0x02,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
        0x01,0x01,0x01,0x01,0x01,0x01,0x03,0x03,0x01,0x02,0x01,0x01,0x01,0x01,0x01,0x02,
        0x01,0x01,0x01,0x01,0x00,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x02,0x01,0x01,0x01,
        0x01,0x01,0x01,0x02,0x01,0x01,0x01,0x03,0x01,0x01,0x01,0x01,0x01,0x01,0x03,0x02,
        0x01,0x01,0x01,0x01,0x02,0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x05,0x01,0x00,0x01,
        0x01,0x02,0x01,0x01,0x02,0x02,0x01,0x01,0x02,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
        0x01,0x01,0x01,0x01,0x01,0x01,0x01,0x02,0x01,0x02,0x01,0x01,0x01,0x01,0x00,0x05,
        0x01,0x01,0x01,0x01,0x01,0x00,0x01,0x01,0x02,0x01,0x01,0x01,0x01,0x01,0x05,0x01,
    };
    for (std::size_t i = 0u; i < 256u; ++i) length_[i] = kMap[i];
    source_ = "r037:kLenC2A10I1";
}
bool LengthMap::load(const std::string& path, std::string* error) {
    std::string document;
    if (!json::read_file(path, document, error)) return false;
    json::Value root;
    if (!json::parse(document, root, error)) return false;
    const json::Value* table = &root;
    if (root.is_object()) {
        table = root.find("lengths");
        if (table == nullptr || !table->is_object()) {
            if (error != nullptr) *error = "length JSON needs a 'lengths' object";
            return false;
        }
    }
    if (!table->is_object() && !table->is_array()) {
        if (error != nullptr) *error = "length table must be object or 256-element array";
        return false;
    }
    length_.fill(0u);
    if (table->is_array()) {
        if (table->array.size() != 256u) {
            if (error != nullptr) *error = "length array must have 256 entries";
            return false;
        }
        for (std::size_t i = 0u; i < 256u; ++i) {
            unsigned int value = 0u;
            if (!json::u32(table->array[i], value, error)) return false;
            if (value > 5u) {
                if (error != nullptr) *error = "length must be 0..5";
                return false;
            }
            length_[i] = static_cast<std::uint8_t>(value);
        }
    } else {
        for (const auto& kv : table->object) {
            std::size_t consumed = 0u;
            unsigned int selector = 0u;
            for (; consumed < kv.first.size(); ++consumed) {
                const char c = kv.first[consumed];
                unsigned int digit = 0u;
                if (c >= '0' && c <= '9') {
                    digit = static_cast<unsigned int>(c - '0');
                } else if (c >= 'a' && c <= 'f') {
                    digit = static_cast<unsigned int>(c - 'a' + 10);
                } else if (c >= 'A' && c <= 'F') {
                    digit = static_cast<unsigned int>(c - 'A' + 10);
                } else {
                    break;
                }
                selector = selector * 16u + digit;
                if (selector >= 256u) break;
            }
            unsigned int value = 0u;
            if (consumed != kv.first.size() || selector >= 256u ||
                !json::u32(kv.second, value, error) || value > 5u) {
                if (error != nullptr) *error = "length key/value out of range";
                return false;
            }
            length_[selector] = static_cast<std::uint8_t>(value);
        }
    }
    source_ = path;
    return true;
}
bool BytecodeWalker::load_image(const std::string& path, std::string* error) {
    image_ = PeImageView{};
    image_.path = path;
    if (!json::read_file(path, image_.bytes, error)) return false;
    const std::string& b = image_.bytes;
    if (b.size() < 0x40u || b[0] != 'M' || b[1] != 'Z') {
        if (error != nullptr) *error = "input is not a DOS/PE image";
        return false;
    }
    const std::uint32_t pe_off = read_u32(b, 0x3cu);
    const std::string pe_signature("PE\0\0", 4u);
    const std::size_t pe = static_cast<std::size_t>(pe_off);
    if (pe > b.size() || b.size() - pe < 24u ||
        b.compare(pe, 4u, pe_signature) != 0) {
        if (error != nullptr) *error = "missing PE signature";
        return false;
    }
    const std::size_t coff = static_cast<std::size_t>(pe_off) + 4u;
    image_.machine = read_u16(b, coff);
    const std::uint16_t section_count = read_u16(b, coff + 2u);
    const std::uint16_t optional_size = read_u16(b, coff + 16u);
    const std::size_t optional = coff + 20u;
    if (optional_size < 2u ||
        optional + std::max<std::size_t>(optional_size, 2u) > b.size()) {
        if (error != nullptr) *error = "truncated optional header";
        return false;
    }
    if (read_u16(b, optional) != 0x10bu) {
        if (error != nullptr) *error = "only PE32 images are supported";
        return false;
    }
    image_.image_base = read_u32(b, optional + 0x1cu);
    image_.size_of_image = read_u32(b, optional + 0x38u);
    image_.size_of_headers = read_u32(b, optional + 0x3cu);
    const std::size_t section_table = optional + optional_size;
    if (section_table + static_cast<std::size_t>(section_count) * 40u > b.size()) {
        if (error != nullptr) *error = "truncated section table";
        return false;
    }
    image_.sections.clear();
    for (std::uint16_t i = 0u; i < section_count; ++i) {
        const std::size_t s = section_table + static_cast<std::size_t>(i) * 40u;
        PeSectionView view;
        const std::size_t nul = b.find('\0', s);
        const std::size_t name_length =
            nul == std::string::npos ? 8u : std::min(static_cast<std::size_t>(8u), nul - s);
        view.name = b.substr(s, name_length);
        if (view.name.empty()) view.name = "<unnamed>";
        view.vs = read_u32(b, s + 8u);
        view.va = read_u32(b, s + 12u);
        view.raw_size = read_u32(b, s + 16u);
        view.raw_ptr = read_u32(b, s + 20u);
        view.characteristics = read_u32(b, s + 36u);
        image_.sections.push_back(std::move(view));
    }
    return true;
}
bool BytecodeWalker::set_table(const OpcodeTableSource& table, std::string* error) {
    if (!table.loaded()) {
        if (error != nullptr) *error = "no opcode table supplied";
        return false;
    }
    table_ = table;
    return true;
}
std::string BytecodeWalker::section_of(std::uint32_t rva) const noexcept {
    for (const PeSectionView& section : image_.sections) {
        if (rva >= section.va && rva - section.va < section.span()) return section.name;
    }
    return "<headers>";
}
bool BytecodeWalker::rva_to_offset(std::uint32_t rva, std::size_t& offset,
                                   std::string* error) const {
    if (rva < image_.size_of_headers && rva < image_.bytes.size()) {
        offset = rva;
        return true;
    }
    for (const PeSectionView& section : image_.sections) {
        if (rva >= section.va && rva - section.va < section.span()) {
            const std::uint64_t raw =
                static_cast<std::uint64_t>(section.raw_ptr) + (rva - section.va);
            if (raw >= image_.bytes.size() || raw >= section.raw_ptr + section.raw_size) {
                if (error != nullptr) {
                    *error = "RVA " + hex32(rva) + " has no backing raw bytes";
                }
                return false;
            }
            offset = static_cast<std::size_t>(raw);
            return true;
        }
    }
    if (error != nullptr) {
        *error = "RVA " + hex32(rva) + " is not mapped by any section";
    }
    return false;
}
bool BytecodeWalker::decode(std::uint32_t head_rva, std::size_t max_insns,
                            std::vector<DecodedInsn>& out, std::string* error) const {
    if (!table_.loaded()) {
        if (error != nullptr) *error = "no opcode table supplied";
        return false;
    }
    out.clear();
    std::uint32_t rva = head_rva;
    for (std::size_t count = 0u; count < max_insns; ++count) {
        std::size_t offset = 0u;
        if (!rva_to_offset(rva, offset, error)) return false;
        const std::uint8_t opcode = static_cast<std::uint8_t>(image_.bytes[offset]);
        if (!lengths_.known(opcode)) {
            if (error != nullptr) {
                *error = "no recovered operand length for opcode " +
                         hex8(opcode) + " at bc RVA " + hex32(rva);
            }
            return false;
        }
        const std::uint8_t length = lengths_.length(opcode);
        if (length < 1u || length > 5u) {
            if (error != nullptr) *error = "invalid decoded length";
            return false;
        }
        std::size_t last_offset = 0u;
        if (!rva_to_offset(rva + length - 1u, last_offset, error)) return false;
        if (last_offset + 1u != offset + length ||
            offset + length > image_.bytes.size()) {
            if (error != nullptr) {
                *error = "instruction at bc RVA " + hex32(rva) +
                         " crosses a section or raw-data boundary";
            }
            return false;
        }
        DecodedInsn insn;
        insn.bc_rva = rva;
        insn.opcode = opcode;
        insn.length = length;
        insn.operand_size = static_cast<std::uint8_t>(length - 1u);
        for (std::uint8_t i = 0u; i < insn.operand_size; ++i) {
            insn.operand[i] = static_cast<std::uint8_t>(image_.bytes[offset + 1u + i]);
        }
        insn.handler_rva = table_.handler_rva(opcode);
        if (insn.handler_rva == 0u) {
            if (error != nullptr) {
                *error = "unresolved handler for opcode " + hex8(opcode) +
                         " (no handler is fabricated)";
            }
            return false;
        }
        insn.section = section_of(rva);
        insn.bytes_hex = hex_bytes(image_.bytes, offset, length);
        out.push_back(std::move(insn));
        rva += length;
    }
    return true;
}
}
