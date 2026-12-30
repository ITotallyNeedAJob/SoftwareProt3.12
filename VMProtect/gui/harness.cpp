#include "harness.hpp"
#include "ui_model.hpp"
#include "gui_app.hpp"
#include "project_config.hpp"
#include "license_common.hpp"
#include "msg_data.hpp"
#include "expectations.hpp"
#include "fixtures/gui_fixture.hpp"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>
namespace fval {
namespace {
std::string val(const char* p) { return p ? std::string(p) : std::string(); }
bool eq(const char* a, const char* b) { return val(a) == val(b); }
std::string hex(std::uint32_t v) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "0x%X", v);
    return buf;
}
void add(Report& r, const std::string& id, const std::string& cat, const std::string& exp, const std::string& act, const std::string& ev, bool ok) {
    Check c;
    c.id = id;
    c.category = cat;
    c.expected = exp;
    c.actual = act;
    c.evidence = ev;
    c.ok = ok;
    r.checks.push_back(c);
}
void addStr(Report& r, const std::string& id, const std::string& cat, const char* exp, const char* act, const std::string& ev) {
    add(r, id, cat, val(exp), val(act), ev, eq(exp, act));
}
}
std::size_t Report::passed() const {
    return (std::size_t)std::count_if(checks.begin(), checks.end(), [](const Check& c) { return c.ok; });
}
std::size_t Report::total() const { return checks.size(); }
std::vector<Check> Report::mismatches() const {
    std::vector<Check> out;
    for (const auto& c : checks) if (!c.ok) out.push_back(c);
    return out;
}
std::string flatten(const std::string& s) {
    std::string out;
    for (char c : s) out += (c == '\n' || c == '\r' || c == '|') ? ' ' : c;
    return out;
}
Report run(const std::string& slotDir) {
    Report r;
    const std::string slot = slotDir.empty()
        ? (std::filesystem::temp_directory_path() / "vmp_fidelity_slot").string()
        : slotDir;
    std::error_code slot_ec;
    std::filesystem::create_directories(slot, slot_ec);
    std::ofstream marker(slot + "/fidelity_slot.txt", std::ios::binary | std::ios::trunc);
    marker << "slot=" << slot << "\n";
    marker.flush();
    const auto& mt = r019gui::MessageTable::instance();
    std::string idExp[9] = {
        r019gui::AppInfo::product(), r019gui::AppInfo::version(), r019gui::AppInfo::build(),
        r019gui::AppInfo::copyright(), r019gui::AppInfo::homePage(), fmodel::windowClass(),
        fmodel::windowTitle(), "Styles", std::to_string(sizeof(fmsg::rows) / sizeof(fmsg::rows[0]))
    };
    for (int i = 0; i < 9; ++i) {
        char id[32];
        std::snprintf(id, sizeof(id), "ID-%03d", i);
        add(r, id, "identity", fexp::identity[i], idExp[i], fexp::identityEvidence[i], fexp::identity[i] == idExp[i]);
    }
    for (std::size_t i = 0; i < 285; ++i) {
        char id[48];
        for (int l = 0; l < 5; ++l) {
            std::snprintf(id, sizeof(id), "MSG-APP-VAL-%03d-%s", (int)i, fmsg::langCodes[l]);
            addStr(r, id, "message-value-app", fexp::payloadMessages[i].value[l], fmsg::rows[i].value[l], std::string("captured r023 lng_parsed.json value vs independently shipped msg_data.cpp rows[") + std::to_string(i) + "].value[" + std::to_string(l) + "]");
        }
    }
    for (std::size_t i = 0; i < 285; ++i) {
        const auto& e = mt.at(i);
        char id[48];
        std::snprintf(id, sizeof(id), "IDMAP-ID-%03d", (int)i);
        add(r, id, "message-id", std::to_string(fexp::messageIds[i].id), std::to_string(e.id), "r019 msgtab.tsv index vs gui_app.cpp MessageTable", e.id == fexp::messageIds[i].id);
        std::snprintf(id, sizeof(id), "IDMAP-TXT-%03d", (int)i);
        addStr(r, id, "message-id-text", fexp::messageIds[i].name, e.text.c_str(), "r019 msgtab.tsv string vs gui_app.cpp MessageTable::text");
        std::snprintf(id, sizeof(id), "IDMAP-RVA-%03d", (int)i);
        add(r, id, "message-id-rva", hex(fexp::messageIds[i].rva), hex(e.rva), "r019 msgtab.tsv rva vs gui_app.cpp MessageEntry.rva", e.rva == fexp::messageIds[i].rva);
    }
    auto menus = fmodel::menus();
    for (std::size_t i = 0; i < 5 && i < menus.size(); ++i) {
        char id[48];
        std::snprintf(id, sizeof(id), "MENU-%03d", (int)i);
        add(r, id, "menu-title", fexp::menus[i].title, menus[i].title, "captured menu bar + r019gui MenuBar + requested Options/About", fexp::menus[i].title == menus[i].title);
        for (std::size_t j = 0; j < menus[i].items.size(); ++j) {
            std::snprintf(id, sizeof(id), "MENUITEM-%03d-%02d", (int)i, (int)j);
            std::string exp = j < fexp::menus[i].count ? fexp::menus[i].items[j] : "";
            add(r, id, "menu-item", exp, menus[i].items[j], "screenshot labels + r019gui MenuBar recovered actions", exp == menus[i].items[j]);
        }
    }
    std::string defExp[6] = {hex(vmpcfg::defaults::options), vmpcfg::defaults::vmCodeSectionName, vmpcfg::defaults::xmlDeclaration, std::to_string(vmpcfg::defaults::compressionMode), std::to_string(vmpcfg::defaults::vmExecutorCount), std::to_string(vmpcfg::defaults::vmComplexity)};
    for (int i = 0; i < 6; ++i) {
        char id[32];
        std::snprintf(id, sizeof(id), "DEF-%03d", i);
        add(r, id, "option-default", fexp::optionDefaults[i], defExp[i], fexp::optionDefaultEvidence[i], fexp::optionDefaults[i] == defExp[i]);
    }
    std::uint32_t bits[9] = {vmpcfg::cpCryptValues, vmpcfg::cpRunnerCRC, vmpcfg::cpEncryptRegs, vmpcfg::cpPack, vmpcfg::cpImportProtection, vmpcfg::cpMemoryProtection, vmpcfg::cpResourceProtection, vmpcfg::cpStripDebugInfo, vmpcfg::cpCheckDebugger};
    for (int i = 0; i < 9; ++i) {
        char id[32];
        std::snprintf(id, sizeof(id), "PNAME-%03d", i);
        std::string name = val(vmpcfg::project_option_name(bits[i]));
        add(r, id, "option-bit-name", "nonempty", name, "vmpcfg project_option_name bit " + hex(bits[i]), !name.empty());
    }
    int cts[5] = {vmpcfg::ctVirtualization, vmpcfg::ctMutation, vmpcfg::ctUltra, vmpcfg::ctVirtualizationLockByKey, vmpcfg::ctUltraLockByKey};
    for (int i = 0; i < 5; ++i) {
        char id[32];
        std::snprintf(id, sizeof(id), "CTYPE-%03d", i);
        std::string name = val(vmpcfg::compilation_type_name(cts[i]));
        add(r, id, "compilation-type", "nonempty", name, "vmpcfg compilation_type_name type " + std::to_string(cts[i]), !name.empty());
    }
    const std::string fixture_dir = slot + "/fixture";
    std::error_code fixture_ec;
    std::filesystem::create_directories(fixture_dir, fixture_ec);
    const std::string fixture_path = fixture_dir + "/" + fexp::fixturePath;
    if (!std::filesystem::exists(fixture_path, fixture_ec)) fixtures::gui::materialize_heavy(fixture_path);
    vmpcfg::ParseResult pr = vmpcfg::parse_file(fixture_path);
    add(r, "XML-000", "xml", "parse ok", pr.ok ? "parse ok" : pr.errorCode, "captured heavy.vmp bytes in the selected slot", pr.ok);
    if (pr.ok) {
        const std::string xml = vmpcfg::serialize_xml(pr.project);
        std::ifstream head(fixture_path, std::ios::binary);
        char head_bytes[160]{};
        head.read(head_bytes, sizeof(head_bytes));
        const std::string head_text(head_bytes, static_cast<std::size_t>(head.gcount()));
        const std::string root_expected = head_text.find("<Document") != std::string::npos ? "<Document" : "<V1";
        const std::string root_actual = xml.find("<Document") != std::string::npos ? "<Document" : "<V1";
        add(r, "XML-001", "xml", root_expected, root_actual, "captured heavy.vmp first bytes vs shipped serializer root tag", root_expected == root_actual);
        add(r, "XML-002", "xml", "Project1.exe", pr.project.protection.inputFileName, "heavy.vmp Protection.InputFileName", pr.project.protection.inputFileName == "Project1.exe");
        add(r, "XML-003", "xml", "128", std::to_string(pr.project.protection.procedures.size()), "embedded project observed 128 Procedure elements (report cites 131 protection entries incl. 3 non-procedure nodes)", pr.project.protection.procedures.size() == 128);
        add(r, "XML-004", "xml", "<?xml version=\"1.0\" encoding=\"UTF-8\"?>", xml.substr(0, 38), "vmpcfg canonical serializer", xml.rfind("<?xml version=\"1.0\" encoding=\"UTF-8\"?>", 0) == 0);
        add(r, "XML-005", "xml", "<Document", xml.find("<Document") != std::string::npos ? "<Document" : "missing", "vmpcfg canonical serializer", xml.find("<Document") != std::string::npos);
        vmpcfg::ParseResult pr2 = vmpcfg::parse_xml(xml);
        add(r, "XML-006", "xml", "parse ok", pr2.ok ? "parse ok" : pr2.errorCode, "round-trip parse of serialized heavy.vmp", pr2.ok);
        if (pr2.ok) {
            add(r, "XML-007", "xml", pr.project.protection.inputFileName, pr2.project.protection.inputFileName, "round-trip Protection.InputFileName", pr.project.protection.inputFileName == pr2.project.protection.inputFileName);
            add(r, "XML-008", "xml", std::to_string(pr.project.protection.procedures.size()), std::to_string(pr2.project.protection.procedures.size()), "round-trip Procedures count", pr.project.protection.procedures.size() == pr2.project.protection.procedures.size());
            add(r, "XML-009", "xml", hex(pr.project.protection.options), hex(pr2.project.protection.options), "round-trip Protection.Options", pr.project.protection.options == pr2.project.protection.options);
            add(r, "XML-010", "xml", pr.project.protection.vmCodeSectionName, pr2.project.protection.vmCodeSectionName, "round-trip VMCodeSectionName", pr.project.protection.vmCodeSectionName == pr2.project.protection.vmCodeSectionName);
        }
    }
    add(r, "LIC-000", "license", "ALL_RIGHT", vmp312::errorName(vmp312::Error::AllRight), "r010 license_manager.cpp errorName", std::string(vmp312::errorName(vmp312::Error::AllRight)) == "ALL_RIGHT");
    std::uint32_t date = vmp312::makeDate(2026, 11, 24);
    vmp312::Date ud = vmp312::unpackDate(date);
    add(r, "LIC-001", "license", "2026-11-24", std::to_string(ud.year) + "-" + std::to_string((int)ud.month) + "-" + std::to_string((int)ud.day), "r010 makeDate/unpackDate", ud.year == 2026 && ud.month == 11 && ud.day == 24);
    std::vector<std::uint8_t> src{1, 2, 3, 4, 5};
    std::string b64 = vmp312::base64Encode(src, false);
    auto dec = vmp312::base64Decode(b64);
    add(r, "LIC-002", "license", "AQIDBAU=", b64, "r010 base64Encode", b64 == "AQIDBAU=");
    add(r, "LIC-003", "license", "5", std::to_string(dec.size()), "r010 base64Decode round trip", dec == src);
    auto hw = vmp312::decodeHwid("AQIDBA==");
    add(r, "LIC-004", "license", "4", std::to_string(hw ? hw->size() : 0), "r010 decodeHwid", hw && hw->size() == 4);
    auto flags = vmp312::decodeStateFlags(vmp312::SERIAL_STATE_FLAG_CORRUPTED);
    add(r, "LIC-005", "license", "nonempty", flags.empty() ? "" : flags[0], "r010 decodeStateFlags", !flags.empty());
    add(r, "LIC-006", "license", "40", std::to_string(vmp312::sha1Hex(src).size()), "r010 sha1Hex", vmp312::sha1Hex(src).size() == 40);
    add(r, "LIC-007", "license", "4", std::to_string(vmp312::serialChecksum(src).size()), "r010 serialChecksum", vmp312::serialChecksum(src).size() == 4);
    add(r, "LIC-008", "license", "nonempty", val(vmp312::activationStatusName(vmp312::ActivationStatus::Ok)), "r010 activationStatusName", !val(vmp312::activationStatusName(vmp312::ActivationStatus::Ok)).empty());
    return r;
}
std::string toText(const Report& report) {
    std::ostringstream out;
    out << "VMProtect 3.12 GUI behavioral fidelity measurement\n";
    out << "passed=" << report.passed() << " total=" << report.total() << " ratio=" << (report.total() ? (double)report.passed() / (double)report.total() : 0.0) << "\n";
    for (const auto& c : report.checks) {
        out << (c.ok ? "PASS" : "FAIL") << "|" << flatten(c.id) << "|" << flatten(c.category) << "|" << flatten(c.expected) << "|" << flatten(c.actual) << "|" << flatten(c.evidence) << "\n";
    }
    return out.str();
}
std::string toJson(const Report& report) {
    std::ostringstream out;
    out << "{\"passed\":" << report.passed() << ",\"total\":" << report.total() << ",\"ratio\":" << (report.total() ? (double)report.passed() / (double)report.total() : 0.0) << ",\"mismatches\":[";
    auto mm = report.mismatches();
    for (std::size_t i = 0; i < mm.size(); ++i) {
        if (i) out << ',';
        out << "{\"id\":\"" << flatten(mm[i].id) << "\",\"category\":\"" << flatten(mm[i].category) << "\",\"expected\":\"" << flatten(mm[i].expected) << "\",\"actual\":\"" << flatten(mm[i].actual) << "\",\"evidence\":\"" << flatten(mm[i].evidence) << "\"}";
    }
    out << "]}";
    return out.str();
}
}
