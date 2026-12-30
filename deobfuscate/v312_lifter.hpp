#pragma once
#include "v312_tables.hpp"
#include "v312_walker.hpp"
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>
namespace v312 {
enum class V312SemanticStatus : std::uint8_t { Unknown = 0u, Provisional = 1u, Proven = 2u };
struct V312Semantic {
std::string family;
std::vector<std::string> ops;
std::string confidence;
std::string section;
V312SemanticStatus status = V312SemanticStatus::Unknown;
bool semantic_proven = false;
bool has_evidence = false;
std::string ops_text() const;
};
struct V312LiftStats {
std::size_t instructions = 0u;
std::size_t resolved = 0u;
std::size_t unresolved = 0u;
std::size_t total_loaded = 0u;
std::size_t proven_loaded = 0u;
std::size_t provisional_loaded = 0u;
std::size_t unknown_loaded = 0u;
};
class V312Lifter {
public:
V312Lifter();
bool load_embedded_x01_semantics(std::string* error);
bool load_x01_semantics(const std::string& path, std::string* error);
std::size_t total_loaded() const noexcept { return entries_.size(); }
std::size_t proven_loaded() const noexcept { return proven_; }
std::size_t provisional_loaded() const noexcept { return provisional_; }
std::size_t unknown_loaded() const noexcept { return unknown_; }
const std::string& source() const noexcept { return source_; }
bool lookup(std::uint32_t handler_rva, V312Semantic* out) const;
bool lookup_any(std::uint32_t handler_rva, V312Semantic* out) const;
std::string mnemonic_for(const V312DecodedInsn& insn) const;
bool lift_stream(const std::string& image_label, const V312Table& table,
std::uint32_t head_rva, const std::vector<V312DecodedInsn>& insns,
std::string& c_source, V312LiftStats& stats, std::string* error) const;
private:
bool parse_document(const std::string& document, const std::string& source_label, std::string* error);
std::map<std::uint32_t, V312Semantic> entries_;
std::size_t proven_ = 0u;
std::size_t provisional_ = 0u;
std::size_t unknown_ = 0u;
std::string source_;
};
const std::string& embedded_semantics_document();
const char* embedded_semantics_sha256() noexcept;
std::size_t embedded_semantics_bytes() noexcept;
std::size_t embedded_semantics_source_bytes() noexcept;
const char* embedded_semantics_source_sha256() noexcept;
}
