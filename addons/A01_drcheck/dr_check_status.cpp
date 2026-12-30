#include "dr_check_status.hpp"
#include <algorithm>
#include <cstring>
namespace a01 {
namespace {
const std::vector<EvidenceRow>& table() {
    static const std::vector<EvidenceRow> t = {
        {1u, Status::Inferred, Confirmation::NotConfirmed, "A12-09", "3.10.1 published DR aggregate; legacy retention inferred"},
        {2u, Status::Unresolved, Confirmation::NotConfirmed, "A12-UNRESOLVED-2", "legacy retention of the 3.10.1 check not measured"},
        {3u, Status::Absent, Confirmation::NotConfirmed, "IMG", "no DR-read instruction bytes attributable to the check"},
        {4u, Status::Absent, Confirmation::NotConfirmed, "IMG", "no GetThreadContext or context API literal"},
        {5u, Status::Absent, Confirmation::NotConfirmed, "R012", "evidence inventory contains no DR byte sites"},
        {6u, Status::Observed, Confirmation::NotConfirmed, "CAP26", "minidump DR0-DR7 preserved as harness configuration state"},
        {7u, Status::Observed, Confirmation::NotConfirmed, "W1C", "716-byte contexts carry armed DR0 execute slots"},
        {8u, Status::Observed, Confirmation::NotConfirmed, "FULLMEM", "hardware breakpoint logs carry armed DR state"},
        {9u, Status::Unresolved, Confirmation::NotConfirmed, "EVIDENCE-046", "no native legacy DR aggregate byte sequence located"},
        {10u, Status::Observed, Confirmation::NotConfirmed, "A04-D08", "negative whole-image API scan recorded"},
        {11u, Status::Absent, Confirmation::NotConfirmed, "A22", "DR0-DR7 run abandoned before deployment"},
        {12u, Status::Inferred, Confirmation::NotConfirmed, "STARTUP-15", "DR aggregate rejection rule modelled, not byte-confirmed"}
    };
    return t;
}
std::string id_text(unsigned id) {
    char buf[16];
    std::memset(buf, 0, sizeof(buf));
    const char* digits = "0123456789";
    unsigned v = id;
    char tmp[8];
    std::memset(tmp, 0, sizeof(tmp));
    unsigned n = 0u;
    do {
        tmp[n++] = digits[v % 10u];
        v /= 10u;
    } while (v != 0u && n < 8u);
    buf[0] = 'A';
    buf[1] = '0';
    buf[2] = '1';
    buf[3] = '-';
    for (unsigned i = 0u; i < n; ++i) buf[4u + i] = tmp[n - 1u - i];
    return std::string(buf);
}
}
const std::vector<EvidenceRow>& evidence_table() {
    return table();
}
const char* status_text(Status s) {
    switch (s) {
        case Status::Observed: return "OBSERVED";
        case Status::Inferred: return "INFERRED";
        case Status::Unresolved: return "UNRESOLVED";
        case Status::Absent: return "ABSENT";
    }
    return "UNKNOWN";
}
const char* confirmation_text(Confirmation c) {
    switch (c) {
        case Confirmation::NotConfirmed: return "NOT_CONFIRMED";
        case Confirmation::Confirmed: return "CONFIRMED";
    }
    return "UNKNOWN";
}
bool has_confirmed_row() {
    for (const EvidenceRow& r : table()) {
        if (r.confirmation == Confirmation::Confirmed) return true;
    }
    return false;
}
Confirmation verdict() {
    return has_confirmed_row() ? Confirmation::Confirmed : Confirmation::NotConfirmed;
}
bool format_status_report(std::string* out) {
    if (out == nullptr) return false;
    std::string s;
    s += "A01 DR CHECK STATUS\n";
    for (const EvidenceRow& r : table()) {
        s += id_text(r.id);
        s += "|";
        s += status_text(r.status);
        s += "|";
        s += confirmation_text(r.confirmation);
        s += "\n";
    }
    s += "VERDICT|";
    s += confirmation_text(verdict());
    s += "\n";
    *out = s;
    return true;
}
bool dr_slot_enabled(std::uint32_t dr7, unsigned slot) {
    if (slot >= 4u) return false;
    const std::uint32_t bit = 1u << (2u * slot);
    return (dr7 & (bit | (bit << 1u))) != 0u;
}
bool dr_execute_config(std::uint32_t address, unsigned slot, std::uint32_t* dr7_out) {
    if (address == 0u || slot >= 4u || dr7_out == nullptr) return false;
    *dr7_out = 1u << (2u * slot);
    return true;
}
std::uint32_t dr_aggregate(const std::array<std::uint32_t, 4>& dr, std::uint32_t dr7) {
    std::uint32_t aggregate = 0u;
    for (unsigned i = 0u; i < 4u; ++i) {
        if (dr_slot_enabled(dr7, i)) aggregate |= dr[i];
    }
    return aggregate;
}
std::uint32_t dr7_clear_slot_mask(unsigned slot) {
    if (slot >= 4u) return 0u;
    return 3u << (2u * slot);
}
StartupVerdict evaluate_startup(const StartupInputs& in) {
    StartupVerdict v{};
    v.rejected = false;
    v.rejecting_step = 0u;
    v.reason = "continues to original entry";
    if (in.peb_being_debugged) {
        v.rejected = true; v.rejecting_step = 1u; v.reason = "PEB.BeingDebugged"; return v;
    }
    if (in.debug_port_nonzero) {
        v.rejected = true; v.rejecting_step = 4u; v.reason = "ProcessDebugPort != 0"; return v;
    }
    if (in.debug_object_handle_success) {
        v.rejected = true; v.rejecting_step = 5u; v.reason = "ProcessDebugObjectHandle success/0"; return v;
    }
    if (in.debug_object_misaligned_ok) {
        v.rejected = true; v.rejecting_step = 6u; v.reason = "debug-object query not misaligned"; return v;
    }
    if (in.hidden_thread_query_success) {
        v.rejected = true; v.rejecting_step = 9u; v.reason = "hidden query says not hidden"; return v;
    }
    if (in.kernel_debugger_enabled && !in.kernel_debugger_not_present) {
        v.rejected = true; v.rejecting_step = 10u; v.reason = "kernel debugger enabled"; return v;
    }
    if (in.dr_aggregate_value != 0u) {
        v.rejected = true; v.rejecting_step = 15u; v.reason = "DR aggregate != 0"; return v;
    }
    if (in.dbgui_remote_breakin_hooked) {
        v.rejected = true; v.rejecting_step = 16u; v.reason = "DbgUiRemoteBreakin hooked"; return v;
    }
    return v;
}
}
