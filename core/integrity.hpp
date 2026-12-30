#ifndef VMP312_INTEGRITY_HPP
#define VMP312_INTEGRITY_HPP
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp312 {
namespace integrity {
constexpr std::uint32_t kRuntimeBase      = 0x007C0000u;
constexpr std::uint32_t kOriginalBase     = 0x00400000u;
constexpr std::uint32_t kImageSize        = 0x05848000u;
constexpr std::uint32_t kLoadDelta        = 0x003C0000u;
constexpr std::uint32_t kDispatchRva      = 0x044B7A77u;
constexpr std::uint32_t kGuardPageRva     = 0x044B7000u;
constexpr std::uint32_t kMarkerTableRva   = 0xCC2D00u;
constexpr std::uint32_t kIdTableRva       = 0xCC2AC0u;
constexpr std::uint32_t kCrcSlicingRva    = 0x3307B0u;
constexpr std::uint32_t kCrcSlicingEnd    = 0x330A46u;
constexpr std::uint32_t kCrcWrapperRva    = 0x330A50u;
constexpr std::uint32_t kCrcTab0Rva       = 0xB24508u;
constexpr std::uint32_t kCrcTab1Rva       = 0xB24908u;
constexpr std::uint32_t kCrcTab2Rva       = 0xB24D08u;
constexpr std::uint32_t kCrcTab3Rva       = 0xB25108u;
constexpr std::uint32_t kCrcBytewiseRva   = 0x76AE90u;
constexpr std::uint32_t kCrcBytewiseTabRva= 0x1E089A0u;
constexpr std::uint32_t kCrcDupTableBase  = 0x1E5A000u;
constexpr std::uint32_t kStrFileCorruptedRva = 0xCBF784u;
constexpr std::uint32_t kStrModifiedRva      = 0xCC08D0u;
constexpr std::uint32_t kStrReloadRva        = 0xCC0900u;
constexpr std::uint32_t kStrBadTimestampRva  = 0xCBFEE8u;
constexpr std::uint32_t kStrExcludedMemProt  = 0xCBEC88u;
constexpr std::uint32_t kStrMemoryProtection = 0xCBFF58u;
constexpr std::uint32_t kStrUltraLockByKey   = 0xCC2CE8u;
constexpr std::uint32_t kStrLockToSerialNo   = 0xCBFE58u;
constexpr std::uint32_t kNtGlobalFlagCodeRva = 0x98FAADu;
constexpr std::uint32_t kPageGuard         = 0x100u;
constexpr std::uint32_t kProtectGuardRw    = 0x104u;
constexpr std::uint32_t kProtectReadWrite  = 0x004u;
constexpr std::uint32_t kProtectWriteCopy  = 0x008u;
constexpr std::uint32_t kProtectExecuteRead= 0x020u;
constexpr std::uint32_t kProtectRwx        = 0x040u;
constexpr std::uint32_t kMemPrivate        = 0x20000u;
constexpr std::uint32_t kMemImage          = 0x1000000u;
struct ProtectionBand {
    std::uint32_t va_start;
    std::uint32_t va_end;
    std::uint32_t protect;
    const char*   description;
};
struct GuardRegion {
    std::uint32_t base;
    std::uint32_t size;
    std::uint32_t protect;
    std::uint32_t type;
    bool          full_read;
};
extern const std::uint8_t kEvIdTable[];          extern const std::size_t kEvIdTableLen;
extern const std::uint8_t kEvMarkerTable[];      extern const std::size_t kEvMarkerTableLen;
extern const std::uint8_t kEvCrcSlicingHead[];   extern const std::size_t kEvCrcSlicingHeadLen;
extern const std::uint8_t kEvCrcSlicingTail[];   extern const std::size_t kEvCrcSlicingTailLen;
extern const std::uint8_t kEvCrcWrapper[];       extern const std::size_t kEvCrcWrapperLen;
extern const std::uint8_t kEvCrcTab0[];          extern const std::size_t kEvCrcTab0Len;
extern const std::uint8_t kEvCrcBytewise[];      extern const std::size_t kEvCrcBytewiseLen;
extern const std::uint8_t kEvCrcDupTable[];      extern const std::size_t kEvCrcDupTableLen;
extern const std::uint8_t kEvNtGlobalFlag[];     extern const std::size_t kEvNtGlobalFlagLen;
extern const std::uint8_t kEvStrFileCorrupted[]; extern const std::size_t kEvStrFileCorruptedLen;
extern const std::uint8_t kEvDispatch[];         extern const std::size_t kEvDispatchLen;
extern const std::uint32_t kCrcWrapperCallSites[]; extern const std::size_t kCrcWrapperCallSitesLen;
extern const std::uint32_t kCrcBytewiseCallSites[]; extern const std::size_t kCrcBytewiseCallSitesLen;
struct Conclusion {
    const char* id;
    const char* statement;
    const char* confidence;
};
const std::vector<Conclusion>& analysis_conclusions();
struct DecisionStep {
    unsigned    order;
    const char* name;
    const char* evidence;
    const char* outcome;
};
struct MarkerRecord {
    std::uint32_t id;
    std::uint32_t target_rva;
    std::string   name;
    bool          present;
};
struct CrcPrimitive {
    std::uint32_t rva;
    const char*   kind;
    std::size_t   table_count;
    bool          bytes_match;
    bool          tables_are_standard_crc32;
};
struct PebField {
    const char* name;
    std::uint8_t offset;
    const char* note;
};
struct DrCheck {
    unsigned    slot;
    std::uint32_t dr7_local_bit;
    std::uint32_t dr7_global_bit;
    std::uint32_t dr7_rw_mask;
    std::uint32_t dr7_len_mask;
};
struct IntegrityReport {
    std::vector<MarkerRecord>  markers;
    std::vector<CrcPrimitive>  crc_primitives;
    bool          native_image_crc_absent;
    std::vector<std::string>   ui_strings;
    std::vector<PebField>      peb_fields;
    std::vector<DrCheck>       dr_checks;
    std::vector<GuardRegion>   guard_regions;
    std::vector<ProtectionBand> bands;
    bool          all_checks_passed;
};
bool image_read(const std::uint8_t* image, std::size_t image_size,
                std::uint32_t rva, void* dst, std::size_t n);
bool image_eq(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, const std::uint8_t* expected, std::size_t n);
bool read_u32(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, std::uint32_t* out);
std::uint32_t crc32_generate_entry(std::uint32_t index);
std::array<std::uint32_t, 256> crc32_generate_table();
std::uint32_t crc32_bytewise(const std::uint8_t* data, std::size_t len,
                             std::uint32_t seed);
std::uint32_t crc32_slicing_by_4(const std::uint8_t* data, std::size_t len,
                                 const std::array<std::uint32_t, 256>& t0,
                                 const std::array<std::uint32_t, 256>& t1,
                                 const std::array<std::uint32_t, 256>& t2,
                                 const std::array<std::uint32_t, 256>& t3,
                                 std::uint32_t seed);
bool check_sdk_marker_table(const std::uint8_t* image, std::size_t image_size,
                            std::vector<MarkerRecord>* out, std::string* err);
bool check_crc_primitives(const std::uint8_t* image, std::size_t image_size,
                          std::vector<CrcPrimitive>* out, std::string* err);
bool check_crc_call_sites(const std::uint8_t* image, std::size_t image_size,
                          std::string* err);
bool check_duplicate_crc_tables(const std::uint8_t* image, std::size_t image_size,
                                std::string* err);
const std::vector<DecisionStep>& startup_decision_tree();
bool check_native_image_crc_absent(const std::vector<std::uint32_t>& base_ref_rvas,
                                   bool* absent, std::string* err);
bool check_ui_strings(const std::uint8_t* image, std::size_t image_size,
                      std::vector<std::string>* out, std::string* err);
bool check_peb_anti_debug_fields(const std::uint8_t* image, std::size_t image_size,
                                 std::vector<PebField>* out, std::string* err);
bool check_debug_register_model(std::vector<DrCheck>* out, std::string* err);
std::uint32_t dr_aggregate(const std::array<std::uint32_t, 4>& dr,
                           std::uint32_t dr7);
bool dr_slot_enabled(std::uint32_t dr7, unsigned slot);
bool dr_execute_config(std::uint32_t dr0_addr, unsigned slot,
                       std::uint32_t* dr7_out);
std::uint32_t guard_page_for(std::uint32_t rva);
bool check_guard_page_model(std::uint32_t* protect_out, std::string* err);
const std::vector<GuardRegion>& gui_guard_regions();
const std::vector<GuardRegion>& con_guard_regions();
const std::vector<ProtectionBand>& protection_bands();
const char* protect_name(std::uint32_t protect);
bool run_integrity(const std::uint8_t* image, std::size_t image_size,
                   const std::vector<std::uint32_t>& base_ref_rvas,
                   IntegrityReport* out, std::string* err);
}
}
#endif
