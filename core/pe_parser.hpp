#ifndef VMPFILE_PE_PARSER_HPP
#define VMPFILE_PE_PARSER_HPP
#include "parser_common.hpp"
#include <map>
#include <string>
#include <utility>
#include <vector>
namespace vmpfile {
enum PeDirectory : std::size_t {
    kDirExport = 0, kDirImport = 1, kDirResource = 2, kDirException = 3,
    kDirSecurity = 4, kDirBaseReloc = 5, kDirDebug = 6, kDirArchitecture = 7,
    kDirGlobalPtr = 8, kDirTLS = 9, kDirLoadConfig = 10, kDirBoundImport = 11,
    kDirIAT = 12, kDirDelayImport = 13, kDirCLR = 14, kDirReserved = 15
};
struct PeDataDirectory {
    std::uint32_t rva = 0;
    std::uint32_t size = 0;
};
struct PeSection {
    std::string name;
    std::uint32_t virtual_size = 0;
    std::uint32_t virtual_address = 0;
    std::uint32_t raw_size = 0;
    std::uint32_t raw_offset = 0;
    std::uint32_t reloc_offset = 0;
    std::uint32_t line_offset = 0;
    std::uint16_t reloc_count = 0;
    std::uint16_t line_count = 0;
    std::uint32_t characteristics = 0;
    std::uint64_t hash = 0;
};
struct PeImportFunction {
    std::string name;
    std::uint16_t hint = 0;
    std::uint16_t ordinal = 0;
    std::uint64_t thunk_address = 0;
    bool by_ordinal = false;
};
struct PeImport {
    std::string dll;
    std::uint32_t original_first_thunk = 0;
    std::uint32_t time_date_stamp = 0;
    std::uint32_t forwarder_chain = 0;
    std::uint32_t name_rva = 0;
    std::uint32_t first_thunk = 0;
    std::vector<PeImportFunction> functions;
};
struct PeDelayImport {
    std::string dll;
    std::uint32_t attributes = 0;
    std::uint32_t name_rva = 0;
    std::uint32_t module_handle_rva = 0;
    std::uint32_t iat_rva = 0;
    std::uint32_t int_rva = 0;
    std::uint32_t bound_iat_rva = 0;
    std::uint32_t unload_iat_rva = 0;
    std::uint32_t time_date_stamp = 0;
};
struct PeExportEntry {
    std::string name;
    std::uint32_t rva = 0;
    std::uint32_t ordinal = 0;
    std::uint32_t forwarder_rva = 0;
    std::string forwarder;
};
struct PeExport {
    std::uint32_t characteristics = 0;
    std::uint32_t time_date_stamp = 0;
    std::uint16_t major_version = 0;
    std::uint16_t minor_version = 0;
    std::uint32_t name_rva = 0;
    std::uint32_t ordinal_base = 0;
    std::uint32_t address_table_rva = 0;
    std::uint32_t name_pointer_rva = 0;
    std::uint32_t ordinal_table_rva = 0;
    std::string dll_name;
    std::vector<PeExportEntry> entries;
};
struct PeRelocation {
    std::uint32_t page_rva = 0;
    std::uint32_t block_size = 0;
    std::vector<std::pair<std::uint8_t, std::uint16_t> > entries;
};
struct PeDebugEntry {
    std::uint32_t characteristics = 0;
    std::uint32_t time_date_stamp = 0;
    std::uint16_t major_version = 0;
    std::uint16_t minor_version = 0;
    std::uint32_t type = 0;
    std::uint32_t size_of_data = 0;
    std::uint32_t address_of_raw_data = 0;
    std::uint32_t pointer_to_raw_data = 0;
    std::string pdb_file_name;
};
struct PeLoadConfig {
    std::uint32_t size = 0;
    std::uint32_t time_date_stamp = 0;
    std::uint16_t major_version = 0;
    std::uint16_t minor_version = 0;
    std::uint32_t global_flags_clear = 0;
    std::uint32_t global_flags_set = 0;
    std::uint32_t critical_section_default_timeout = 0;
    std::uint64_t de_commit_free_block_threshold = 0;
    std::uint64_t de_commit_total_free_threshold = 0;
    std::uint64_t lock_prefix_table = 0;
    std::uint64_t maximum_allocation_size = 0;
    std::uint64_t virtual_memory_threshold = 0;
    std::uint64_t process_affinity_mask = 0;
    std::uint32_t process_heap_flags = 0;
    std::uint16_t csd_version = 0;
    std::uint16_t dependent_load_flags = 0;
    std::uint64_t edit_list = 0;
    std::uint64_t security_cookie = 0;
    std::uint64_t se_handler_table = 0;
    std::uint64_t se_handler_count = 0;
    std::uint64_t guard_cf_check_function_pointer = 0;
    std::uint64_t guard_cf_dispatch_function_pointer = 0;
    std::uint64_t guard_cf_function_table = 0;
    std::uint64_t guard_cf_function_count = 0;
    std::uint32_t guard_flags = 0;
    std::uint16_t code_integrity_flags = 0;
    std::uint16_t code_integrity_catalog = 0;
};
struct PeResourceEntry {
    std::uint32_t id = 0;
    bool named = false;
    std::string name;
    std::uint32_t offset_to_data = 0;
    std::vector<PeResourceEntry> children;
    std::uint32_t data_rva = 0;
    std::uint32_t data_size = 0;
    std::uint32_t code_page = 0;
};
struct PeTlsDirectory {
    std::uint64_t start_address_of_raw_data = 0;
    std::uint64_t end_address_of_raw_data = 0;
    std::uint64_t address_of_index = 0;
    std::uint64_t address_of_callbacks = 0;
    std::uint32_t size_of_zero_fill = 0;
    std::uint32_t characteristics = 0;
};
struct PeCoffSymbol {
    std::string name;
    std::uint32_t value = 0;
    std::int16_t section_number = 0;
    std::uint16_t type = 0;
    std::uint8_t storage_class = 0;
    std::uint8_t number_of_aux_symbols = 0;
};
class PeParser {
public:
    explicit PeParser(View image) : image_(image) {}
    bool parse();
    bool is_pe32() const { return magic_ == 0x10b; }
    bool is_pe32plus() const { return magic_ == 0x20b; }
    std::uint16_t machine() const { return machine_; }
    std::uint16_t number_of_sections() const { return number_of_sections_; }
    std::uint32_t time_date_stamp() const { return time_date_stamp_; }
    std::uint32_t pointer_to_symbol_table() const { return symbol_table_offset_; }
    std::uint32_t number_of_symbols() const { return symbol_count_; }
    std::uint16_t size_of_optional_header() const { return optional_size_; }
    std::uint16_t characteristics() const { return characteristics_; }
    std::uint16_t magic() const { return magic_; }
    std::uint32_t address_of_entry_point() const { return entry_point_; }
    std::uint32_t base_of_code() const { return base_of_code_; }
    std::uint32_t base_of_data() const { return base_of_data_; }
    std::uint64_t image_base() const { return image_base_; }
    std::uint32_t section_alignment() const { return section_alignment_; }
    std::uint32_t file_alignment() const { return file_alignment_; }
    std::uint32_t size_of_image() const { return size_of_image_; }
    std::uint32_t size_of_headers() const { return size_of_headers_; }
    std::uint32_t check_sum() const { return check_sum_; }
    std::uint16_t subsystem() const { return subsystem_; }
    std::uint16_t dll_characteristics() const { return dll_characteristics_; }
    std::uint32_t number_of_rva_and_sizes() const { return directory_count_; }
    std::uint32_t pe_offset() const { return pe_offset_; }
    std::uint32_t coff_offset() const { return pe_offset_ + 4; }
    std::uint32_t optional_offset() const { return coff_offset() + 20; }
    const std::vector<PeSection> &sections() const { return sections_; }
    const std::vector<PeDataDirectory> &directories() const { return directories_; }
    PeDataDirectory directory(std::size_t index) const {
        return index < directories_.size() ? directories_[index] : PeDataDirectory();
    }
    const PeSection *section_by_address(std::uint32_t rva) const;
    const PeSection *section_by_offset(std::uint32_t file_offset) const;
    const PeSection *section_by_name(const std::string &name) const;
    std::uint32_t rva_to_offset(std::uint32_t rva) const;
    std::uint64_t rva_to_va(std::uint32_t rva) const { return image_base_ + rva; }
    std::uint32_t va_to_rva(std::uint64_t va) const {
        return va < image_base_ ? 0 : static_cast<std::uint32_t>(va - image_base_);
    }
    std::uint32_t offset_to_rva(std::uint32_t offset) const;
    bool valid_rva(std::uint32_t rva) const;
    std::string read_cstr_rva(std::uint32_t rva, std::size_t max = 4096) const;
    View view_rva(std::uint32_t rva, std::uint32_t size) const;
    std::vector<PeImport> parse_imports() const;
    std::vector<PeDelayImport> parse_delay_imports() const;
    PeExport parse_exports() const;
    std::vector<PeRelocation> parse_relocations() const;
    std::vector<PeDebugEntry> parse_debug_directory() const;
    PeLoadConfig parse_load_config() const;
    std::vector<PeResourceEntry> parse_resources() const;
    PeTlsDirectory parse_tls() const;
    std::vector<PeCoffSymbol> parse_coff_symbols() const;
    std::vector<std::uint32_t> parse_exception_table() const;
    std::vector<std::uint64_t> parse_cfg_table() const;
    static std::uint32_t compute_checksum(View image, std::uint32_t field_offset);
    void write_checksum(std::vector<std::uint8_t> &image) const;
private:
    View image_;
    std::uint32_t pe_offset_ = 0;
    std::uint16_t magic_ = 0;
    std::uint16_t machine_ = 0;
    std::uint16_t number_of_sections_ = 0;
    std::uint32_t time_date_stamp_ = 0;
    std::uint32_t symbol_table_offset_ = 0;
    std::uint32_t symbol_count_ = 0;
    std::uint16_t optional_size_ = 0;
    std::uint16_t characteristics_ = 0;
    std::uint32_t entry_point_ = 0;
    std::uint32_t base_of_code_ = 0;
    std::uint32_t base_of_data_ = 0;
    std::uint64_t image_base_ = 0;
    std::uint32_t section_alignment_ = 0;
    std::uint32_t file_alignment_ = 0;
    std::uint32_t size_of_image_ = 0;
    std::uint32_t size_of_headers_ = 0;
    std::uint32_t check_sum_ = 0;
    std::uint16_t subsystem_ = 0;
    std::uint16_t dll_characteristics_ = 0;
    std::uint32_t directory_count_ = 0;
    std::vector<PeSection> sections_;
    std::vector<PeDataDirectory> directories_;
    static std::uint64_t crc32_bytes(const std::uint8_t *p, std::size_t n);
    PeResourceEntry parse_resource_node(std::uint32_t rva, unsigned depth) const;
};
}
#endif
