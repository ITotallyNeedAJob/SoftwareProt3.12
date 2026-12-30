#ifndef VMPFILE_MACHO_PARSER_HPP
#define VMPFILE_MACHO_PARSER_HPP
#include "parser_common.hpp"
#include <string>
#include <vector>
namespace vmpfile {
enum MachLoadCommand : std::uint32_t {
    kLcSegment = 0x1, kLcSymtab = 0x2, kLcDysymtab = 0xb,
    kLcLoadDylib = 0xc, kLcIdDylib = 0xd, kLcLoadWeakDylib = 0x80000018u,
    kLcSegment64 = 0x19, kLcUuid = 0x1b, kLcRpath = 0x8000001cu,
    kLcCodeSignature = 0x1d, kLcReexportDylib = 0x8000001fu,
    kLcEncryptionInfo = 0x21, kLcDyldInfo = 0x22,
    kLcDyldInfoOnly = 0x80000022u, kLcVersionMinMacosx = 0x24,
    kLcVersionMinIphoneos = 0x25, kLcFunctionStarts = 0x26,
    kLcMain = 0x80000028u, kLcDataInCode = 0x29, kLcSourceVersion = 0x2a,
    kLcBuildVersion = 0x32, kLcDyldExportsTrie = 0x80000033u,
    kLcDyldChainedFixups = 0x80000034u
};
struct MachSection {
    std::string section_name;
    std::string segment_name;
    std::uint64_t address = 0;
    std::uint64_t size = 0;
    std::uint32_t offset = 0;
    std::uint32_t align = 0;
    std::uint32_t reloc_offset = 0;
    std::uint32_t reloc_count = 0;
    std::uint32_t flags = 0;
    std::uint32_t reserved1 = 0;
    std::uint32_t reserved2 = 0;
    std::uint32_t reserved3 = 0;
    std::uint32_t type() const { return flags & 0xffu; }
};
struct MachSegment {
    std::string name;
    std::uint64_t vm_address = 0;
    std::uint64_t vm_size = 0;
    std::uint64_t file_offset = 0;
    std::uint64_t file_size = 0;
    std::int32_t max_protection = 0;
    std::int32_t init_protection = 0;
    std::uint32_t section_count = 0;
    std::uint32_t flags = 0;
    std::vector<MachSection> sections;
};
struct MachSymbol {
    std::string name;
    std::uint32_t string_index = 0;
    std::uint8_t type = 0;
    std::uint8_t section = 0;
    std::int16_t description = 0;
    std::uint64_t value = 0;
    bool external() const { return (type & 0x01u) != 0; }
    bool undefined() const { return (type & 0x0eu) == 0x02u; }
    bool absolute() const { return (type & 0x0eu) == 0x02u && value != 0; }
    bool section_symbol() const { return (type & 0x0eu) == 0x0eu; }
};
struct MachDylib {
    std::string name;
    std::uint32_t timestamp = 0;
    std::uint32_t current_version = 0;
    std::uint32_t compatibility_version = 0;
};
struct MachRelocation {
    std::int32_t address = 0;
    std::uint32_t symbol_number = 0;
    bool pc_relative = false;
    std::uint32_t length = 0;
    bool external = false;
    std::uint32_t type = 0;
};
struct MachDyldInfo {
    std::uint32_t rebase_offset = 0, rebase_size = 0;
    std::uint32_t bind_offset = 0, bind_size = 0;
    std::uint32_t weak_bind_offset = 0, weak_bind_size = 0;
    std::uint32_t lazy_bind_offset = 0, lazy_bind_size = 0;
    std::uint32_t export_offset = 0, export_size = 0;
};
struct MachRebaseOp {
    std::uint32_t segment_index = 0;
    std::uint64_t segment_offset = 0;
    std::uint32_t type = 0;
};
struct MachBindOp {
    std::uint32_t segment_index = 0;
    std::uint64_t segment_offset = 0;
    std::string symbol_name;
    std::string library_name;
    bool weak = false;
    std::uint32_t type = 0;
    std::int64_t addend = 0;
};
struct MachRuntimeFunction {
    std::uint64_t start = 0;
    std::uint64_t end = 0;
    std::uint64_t unwind = 0;
};
struct MachLoadCommandInfo {
    std::uint32_t command = 0;
    std::uint32_t size = 0;
    std::uint64_t offset = 0;
};
class MachParser {
public:
    explicit MachParser(View image) : image_(image) {}
    bool parse();
    bool parse_fat(std::uint32_t architecture_index = 0);
    bool is_64bit() const { return is64_; }
    bool is_little_endian() const { return little_; }
    bool is_swapped() const { return !little_; }
    std::uint32_t magic() const { return magic_; }
    std::int32_t cpu_type() const { return cpu_type_; }
    std::int32_t cpu_subtype() const { return cpu_subtype_; }
    std::uint32_t file_type() const { return file_type_; }
    std::uint32_t load_command_count() const { return load_command_count_; }
    std::uint32_t load_commands_size() const { return load_commands_size_; }
    std::uint32_t flags() const { return flags_; }
    const std::vector<MachLoadCommandInfo> &commands() const { return commands_; }
    const std::vector<MachSegment> &segments() const { return segments_; }
    const std::vector<MachDylib> &dylibs() const { return dylibs_; }
    const MachDyldInfo *dyld_info() const { return dyld_info_ ? &dyld_info_value_ : nullptr; }
    bool has_entry_point() const { return has_entry_point_; }
    std::uint64_t entry_point() const { return entry_point_; }
    bool has_uuid() const { return has_uuid_; }
    const std::vector<std::uint8_t> &uuid() const { return uuid_; }
    const MachSegment *segment_by_name(const std::string &name) const;
    const MachSection *section_by_name(const std::string &seg,
                                       const std::string &sect) const;
    const MachSection *section_by_address(std::uint64_t address) const;
    std::uint64_t address_to_offset(std::uint64_t address) const;
    std::string get_string(std::uint32_t offset) const;
    std::uint32_t memory_type(const MachSection &s) const;
    std::vector<MachSymbol> parse_symbols() const;
    std::vector<std::uint32_t> parse_indirect_symbols() const;
    std::vector<MachRelocation> parse_relocations(std::uint32_t offset,
                                                 std::uint32_t count) const;
    std::vector<MachRebaseOp> parse_rebase_info() const;
    std::vector<MachBindOp> parse_bind_info(bool lazy) const;
    std::vector<std::pair<std::uint64_t, std::uint32_t> > parse_compact_info() const;
    std::vector<std::uint8_t> read_dwarf_section(const std::string &segment,
                                                 const std::string &section) const;
    std::vector<MachRuntimeFunction> read_borland_info(std::uint64_t address) const;
private:
    View image_;
    View active_;
    bool is64_ = false;
    bool little_ = true;
    std::uint32_t magic_ = 0;
    std::int32_t cpu_type_ = 0, cpu_subtype_ = 0;
    std::uint32_t file_type_ = 0, load_command_count_ = 0, load_commands_size_ = 0;
    std::uint32_t flags_ = 0;
    std::vector<MachLoadCommandInfo> commands_;
    std::vector<MachSegment> segments_;
    std::vector<MachDylib> dylibs_;
    bool dyld_info_ = false;
    MachDyldInfo dyld_info_value_;
    bool has_entry_point_ = false;
    std::uint64_t entry_point_ = 0;
    bool has_uuid_ = false;
    std::vector<std::uint8_t> uuid_;
    std::uint32_t string_offset_ = 0, string_size_ = 0;
    std::uint32_t symbol_offset_ = 0, symbol_count_ = 0;
    std::uint32_t indirect_offset_ = 0, indirect_count_ = 0;
    bool parse_header_and_commands();
    void parse_segment(const MachLoadCommandInfo &cmd);
    void parse_symtab_command(const MachLoadCommandInfo &cmd);
    void parse_dysymtab_command(const MachLoadCommandInfo &cmd);
    void parse_dylib_command(const MachLoadCommandInfo &cmd);
    void parse_dyld_info_command(const MachLoadCommandInfo &cmd);
};
}
#endif
