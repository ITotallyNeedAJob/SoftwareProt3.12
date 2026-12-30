#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>
namespace s49 {
struct NativeFunction { const char* name; std::uint32_t funcVA; std::uint32_t funcOff; std::uint32_t site; bool namedAbsent; };
extern const NativeFunction kNativeFunctions[];
extern const std::size_t kNativeFunctionCount;
struct SchemaField { const char* element; const char* attribute; std::uint32_t rva; };
extern const SchemaField kRecoveredFields[];
extern const std::size_t kRecoveredFieldCount;
struct Attr { std::string name; std::string value; };
struct Node { std::string name; std::vector<Attr> attrs; std::vector<Node> children; std::string text; bool cdata; Node() : cdata(false) {} };
struct ParseResult { bool ok; Node root; std::string error; ParseResult() : ok(false) {} };
ParseResult parse_project(const std::string& bytes);
std::string serialize_project(const Node& root);
const Node* child(const Node& node, const std::string& name);
std::optional<std::string> attr(const Node& node, const std::string& name);
bool has_attr(const Node& node, const std::string& name);
std::size_t native_count() noexcept;
NativeFunction native_at(std::size_t index) noexcept;
const NativeFunction* native_find(const char* name) noexcept;
std::size_t named_absent_count() noexcept;
bool is_named_absent(const char* name) noexcept;
bool script_call_known(const char* name) noexcept;
std::string script_call_result(const char* name);
bool schema_has_element(const char* name) noexcept;
bool schema_has_attribute(const char* element, const char* name) noexcept;
std::size_t schema_element_count() noexcept;
std::size_t schema_attribute_count() noexcept;
}
