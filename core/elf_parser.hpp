#ifndef VMPFILE_ELF_PARSER_HPP
#define VMPFILE_ELF_PARSER_HPP
#include "parser_common.hpp"
#include <map>
#include <string>
#include <vector>
namespace vmpfile {
enum ElfSectionType : std::uint32_t {
    kShtNull = 0, kShtProgbits = 1, kShtSymtab = 2, kShtStrtab = 3,
    kShtRela = 4, kShtHash = 5, kShtDynamic = 6, kShtNote = 7,
    kShtNobits = 8, kShtRel = 9, kShtDynsym = 11,
    kShtGnuHash = 0x6ffffff6, kShtGnuVerdef = 0x6ffffffd,
    kShtGnuVerneed = 0x6ffffffe, kShtGnuVersym = 0x6fffffff
};
enum ElfSegmentType : std::uint32_t {
    kPtNull = 0, kPtLoad = 1, kPtDynamic = 2, kPtInterp = 3, kPtNote = 4,
    kPtPhdr = 6, kPtTls = 7, kPtGnuEhFrame = 0x6474e550,
    kPtGnuStack = 0x6474e551, kPtGnuRelro = 0x6474e552
};
struct ElfSection {
    std::string name;
    std::uint32_t name_offset = 0;
    std::uint32_t type = 0;
    std::uint64_t flags = 0;
    std::uint64_t address = 0;
    std::uint64_t offset = 0;
    std::uint64_t size = 0;
    std::uint32_t link = 0;
    std::uint32_t info = 0;
    std::uint64_t address_align = 0;
    std::uint64_t entry_size = 0;
    std::size_t index = 0;
    bool needs_parse = false;
};
struct ElfSegment {
    std::uint32_t type = 0;
    std::uint32_t flags = 0;
    std::uint64_t offset = 0;
    std::uint64_t virtual_address = 0;
    std::uint64_t physical_address = 0;
    std::uint64_t file_size = 0;
    std::uint64_t memory_size = 0;
    std::uint64_t align = 0;
};
struct ElfSymbol {
    std::string name;
    std::uint32_t name_offset = 0;
    std::uint8_t info = 0;
    std::uint8_t other = 0;
    std::uint16_t section_index = 0;
    std::uint64_t value = 0;
    std::uint64_t size = 0;
    std::uint32_t bind() const { return info >> 4; }
    std::uint32_t type() const { return info & 0x0f; }
    std::uint32_t visibility() const { return other & 0x03; }
};
struct ElfDynamic {
    std::int64_t tag = 0;
    std::uint64_t value = 0;
};
struct ElfRelocation {
    std::uint64_t offset = 0;
    std::uint64_t info = 0;
    std::int64_t addend = 0;
    std::uint32_t symbol_index() const {
        return is64bit_ ? static_cast<std::uint32_t>(info >> 32)
                        : static_cast<std::uint32_t>(info >> 8);
    }
    std::uint32_t type() const {
        return is64bit_ ? static_cast<std::uint32_t>(info & 0xffffffffu)
                        : static_cast<std::uint32_t>(info & 0xffu);
    }
    bool is64bit_ = false;
};
struct ElfVerdef {
    std::uint16_t version = 0, flags = 0, index = 0, count = 0;
    std::uint32_t hash = 0, aux_offset = 0, next_offset = 0;
    std::string name;
};
struct ElfVerneed {
    std::uint16_t version = 0, count = 0;
    std::uint32_t file_offset = 0, aux_offset = 0, next_offset = 0;
    std::string file;
    std::vector<std::pair<std::string, std::uint16_t> > aux;
};
class ElfParser {
public:
    explicit ElfParser(View image) : image_(image) {}
    bool parse();
    bool is_64bit() const { return is64_; }
    bool is_little_endian() const { return little_; }
    std::uint16_t elf_type() const { return type_; }
    std::uint16_t machine() const { return machine_; }
    std::uint32_t version() const { return version_; }
    std::uint64_t entry_point() const { return entry_; }
    std::uint64_t program_header_offset() const { return phoff_; }
    std::uint64_t section_header_offset() const { return shoff_; }
    std::uint32_t flags() const { return flags_; }
    std::uint16_t header_size() const { return header_size_; }
    std::uint16_t program_header_entry_size() const { return ph_entry_size_; }
    std::uint16_t program_header_count() const { return ph_count_; }
    std::uint16_t section_header_entry_size() const { return sh_entry_size_; }
    std::uint16_t section_header_count() const { return sh_count_; }
    std::uint16_t section_name_index() const { return shstrndx_; }
    std::uint8_t os_abi() const { return ident_[7]; }
    std::uint8_t abi_version() const { return ident_[8]; }
    const std::vector<ElfSection> &sections() const { return sections_; }
    const std::vector<ElfSegment> &segments() const { return segments_; }
    const ElfSection *section_by_name(const std::string &name) const;
    const ElfSection *section_by_address(std::uint64_t address) const;
    const ElfSection *section_by_offset(std::uint64_t offset) const;
    const ElfSection *section_by_type(std::uint32_t type) const;
    std::uint32_t memory_type(const ElfSection &s) const;
    std::uint32_t prot(const ElfSegment &s) const;
    std::uint64_t address_to_offset(std::uint64_t address) const;
    std::string get_string(std::uint64_t offset, std::size_t max = 4096) const;
    std::string section_string(const ElfSection &table, std::uint32_t offset) const;
    std::vector<ElfSymbol> parse_symbols(const ElfSection &table) const;
    std::vector<ElfSymbol> parse_dynamic_symbols() const;
    std::vector<ElfDynamic> parse_dynamic() const;
    std::vector<ElfRelocation> parse_relocations(const ElfSection &table) const;
    std::vector<ElfVerdef> parse_verdef() const;
    std::vector<ElfVerneed> parse_verneed() const;
    std::vector<std::uint16_t> parse_versym() const;
    static std::vector<std::uint8_t> build_hash_table(const std::vector<ElfSymbol> &symbols,
                                                      bool is64, bool little);
    static std::vector<std::uint8_t> build_gnu_hash_table(const std::vector<ElfSymbol> &symbols,
                                                          bool is64, bool little);
    static std::vector<std::uint8_t> build_versym(const std::vector<std::uint16_t> &versions,
                                                  bool little);
private:
    View image_;
    bool is64_ = false;
    bool little_ = true;
    std::uint8_t ident_[16] = {};
    std::uint16_t type_ = 0, machine_ = 0;
    std::uint32_t version_ = 0;
    std::uint64_t entry_ = 0, phoff_ = 0, shoff_ = 0;
    std::uint32_t flags_ = 0;
    std::uint16_t header_size_ = 0, ph_entry_size_ = 0, ph_count_ = 0;
    std::uint16_t sh_entry_size_ = 0, sh_count_ = 0, shstrndx_ = 0;
    std::vector<ElfSection> sections_;
    std::vector<ElfSegment> segments_;
    const ElfSection *dynamic_strings() const;
};
}
#endif
