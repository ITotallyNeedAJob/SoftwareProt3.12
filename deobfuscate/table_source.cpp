#include <string>
#include "table_source.hpp"
#include "json_util.hpp"
#include <iomanip>
#include <set>
#include <sstream>
#include <utility>
namespace b01 {
namespace {
bool parse_integer(const json::Value& value, std::uint32_t& out, std::string* error) {
    unsigned int raw = 0u;
    if (!json::u32(value, raw, error)) return false;
    out = static_cast<std::uint32_t>(raw);
    return true;
}
std::string hex8(unsigned int value) {
    std::ostringstream out;
    out << "0x" << std::hex << std::setfill('0') << std::setw(2) << value;
    return out.str();
}
}
bool OpcodeTableSource::commit(const std::string& format, std::string* error) {
    std::set<std::uint32_t> targets;
    for (std::size_t i = 0u; i < kSelectorCount; ++i) {
        if (!seen_[i]) {
            if (error != nullptr) {
                *error = "table is missing selector " +
                         hex8(static_cast<unsigned int>(i)) + " (no table is fabricated)";
            }
            return false;
        }
        if (handlers_[i] == 0u) {
            if (error != nullptr) {
                *error = "table selector " + hex8(static_cast<unsigned int>(i)) + " has NULL handler";
            }
            return false;
        }
        if (!targets.insert(handlers_[i]).second) {
            if (error != nullptr) {
                *error = "table has duplicate handler RVA for selector " +
                          hex8(static_cast<unsigned int>(i));
            }
            return false;
        }
    }
    format_ = format;
    loaded_ = true;
    return true;
}
bool OpcodeTableSource::parse_canonical(const std::string& document, std::string* error) {
    json::Value root;
    if (!json::parse(document, root, error)) return false;
    if (!root.is_object()) {
        if (error != nullptr) *error = "table root must be a JSON object";
        return false;
    }
    const json::Value* base = root.find("base_rva");
    if (base == nullptr || !parse_integer(*base, base_rva_, error)) {
        if (error != nullptr && (base == nullptr)) *error = "table has no base_rva";
        return false;
    }
    const json::Value* entries = root.find("entries");
    if (entries == nullptr || !entries->is_array()) {
        if (error != nullptr) *error = "table has no entries array";
        return false;
    }
    if (entries->array.size() != kSelectorCount) {
        if (error != nullptr) {
            *error = "table entries count is " + std::to_string(entries->array.size()) +
                     ", expected 256";
        }
        return false;
    }
    handlers_.fill(0u);
    seen_.fill(false);
    for (const json::Value& entry : entries->array) {
        if (!entry.is_object()) {
            if (error != nullptr) *error = "table entry is not an object";
            return false;
        }
        const json::Value* selector = entry.find("selector");
        const json::Value* handler = entry.find("handler_rva");
        if (selector == nullptr || handler == nullptr) {
            if (error != nullptr) *error = "table entry lacks selector or handler_rva";
            return false;
        }
        std::uint32_t sel = 0u;
        std::uint32_t rva = 0u;
        if (!parse_integer(*selector, sel, error) ||
            !parse_integer(*handler, rva, error)) {
            return false;
        }
        if (sel >= kSelectorCount) {
            if (error != nullptr) *error = "table selector out of range: " + std::to_string(sel);
            return false;
        }
        if (seen_[sel]) {
            if (error != nullptr) *error = "table duplicate selector: " + std::to_string(sel);
            return false;
        }
        handlers_[sel] = rva;
        seen_[sel] = true;
    }
    return commit("canonical", error);
}
bool OpcodeTableSource::parse_legacy(const std::string& document, std::string* error) {
    json::Value root;
    if (!json::parse(document, root, error)) return false;
    if (!root.is_array()) {
        if (error != nullptr) *error = "table root is neither object nor RVA array";
        return false;
    }
    if (root.array.size() != kSelectorCount) {
        if (error != nullptr) {
            *error = "legacy table count is " + std::to_string(root.array.size()) +
                     ", expected 256";
        }
        return false;
    }
    const json::Value* base = root.find("base_rva");
    if (base != nullptr && !parse_integer(*base, base_rva_, error)) return false;
    handlers_.fill(0u);
    seen_.fill(false);
    for (std::size_t i = 0u; i < kSelectorCount; ++i) {
        std::uint32_t rva = 0u;
        if (!parse_integer(root.array[i], rva, error)) return false;
        handlers_[i] = rva;
        seen_[i] = true;
    }
    return commit("legacy-canonical", error);
}
bool OpcodeTableSource::load_table(const std::string& path, std::string* error) {
    loaded_ = false;
    path_.clear();
    format_.clear();
    handlers_.fill(0u);
    seen_.fill(false);
    base_rva_ = 0u;
    std::string document;
    if (!json::read_file(path, document, error)) return false;
    json::Value probe;
    if (!json::parse(document, probe, error)) return false;
    const bool ok = probe.is_object() ? parse_canonical(document, error)
                                      : parse_legacy(document, error);
    if (ok) path_ = path;
    return ok;
}
}
