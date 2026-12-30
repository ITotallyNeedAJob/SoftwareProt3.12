#ifndef A01_DR_CHECK_STATUS_HPP
#define A01_DR_CHECK_STATUS_HPP
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace a01 {
enum class Status { Observed, Inferred, Unresolved, Absent };
enum class Confirmation { NotConfirmed, Confirmed };
struct EvidenceRow {
    unsigned id;
    Status status;
    Confirmation confirmation;
    const char* source;
    const char* finding;
};
const std::vector<EvidenceRow>& evidence_table();
const char* status_text(Status s);
const char* confirmation_text(Confirmation c);
bool has_confirmed_row();
Confirmation verdict();
bool format_status_report(std::string* out);
bool dr_slot_enabled(std::uint32_t dr7, unsigned slot);
bool dr_execute_config(std::uint32_t address, unsigned slot, std::uint32_t* dr7_out);
std::uint32_t dr_aggregate(const std::array<std::uint32_t, 4>& dr, std::uint32_t dr7);
std::uint32_t dr7_clear_slot_mask(unsigned slot);
struct StartupInputs {
    bool peb_being_debugged;
    bool titan_hide_present;
    bool debug_port_nonzero;
    bool debug_object_handle_success;
    bool debug_object_misaligned_ok;
    bool hidden_thread_query_success;
    bool kernel_debugger_enabled;
    bool kernel_debugger_not_present;
    std::uint32_t dr_aggregate_value;
    bool dbgui_remote_breakin_hooked;
};
struct StartupVerdict {
    bool rejected;
    unsigned rejecting_step;
    const char* reason;
};
StartupVerdict evaluate_startup(const StartupInputs& in);
}
#endif
