#ifndef VMP312_S48_INVENTORY_HPP
#define VMP312_S48_INVENTORY_HPP
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace vmp312 {
namespace s48 {
enum class Verdict { Confirmed, Absent, Unresolved, Behavioral };
enum class Action { Forward, HandleContinue, SpoofReturn };
struct Row {
    const char* id;
    const char* family;
    std::uint32_t rva;
    const std::uint8_t* bytes;
    std::size_t len;
    Verdict verdict;
    const char* reason;
};
struct Negative {
    const char* id;
    const char* needle;
    std::size_t len;
};
struct Result {
    const char* id;
    const char* family;
    Verdict verdict;
    bool present;
};
struct HeapOffsets {
    std::uint8_t being_debugged;
    std::uint8_t nt_global_flag;
    std::uint8_t process_heap;
    std::uint8_t heap_flags;
    std::uint8_t heap_force_flags;
    std::uint8_t nt_global_flag64;
    std::uint8_t process_heap64;
};
const std::vector<Row>& rows();
const std::vector<Negative>& negatives();
std::size_t row_count();
const Row* find_row(const char* id);
bool image_eq(const std::uint8_t* image, std::size_t image_size,
              std::uint32_t rva, const std::uint8_t* expected, std::size_t len);
std::size_t scan_count(const std::uint8_t* image, std::size_t image_size,
                       const std::uint8_t* needle, std::size_t len);
bool verify_all(const std::uint8_t* image, std::size_t image_size,
                std::vector<Result>* out, std::string* err);
bool dr_slot_enabled(std::uint32_t dr7, unsigned slot);
std::uint32_t dr_aggregate(const std::array<std::uint32_t, 4>& dr, std::uint32_t dr7);
std::uint32_t dr7_clear_slot_mask(unsigned slot);
bool wow64_layout(std::uint32_t* eip, std::uint32_t* esp, std::uint32_t* size);
bool verify_dr_model();
bool heap_offsets(HeapOffsets* out);
bool verify_heap_offsets();
Action exception_action(std::uint32_t code);
bool verify_exception_policy();
std::size_t timing_source_count();
bool verify_timing_sources();
struct RedPill {
    const char* id;
    std::uint32_t rva;
    unsigned kind;
    bool executed;
};
std::size_t redpill_count();
const RedPill* redpill_at(std::size_t index);
bool verify_redpill_model();
std::size_t startup_step_count();
bool verify_startup_tree();
std::uint32_t crc32_entry(std::uint32_t index);
bool verify_crc_tables(const std::uint8_t* image, std::size_t image_size);
bool verify_id_table(const std::uint8_t* image, std::size_t image_size);
bool verify_integrity(const std::uint8_t* image, std::size_t image_size);
}
}
#endif
