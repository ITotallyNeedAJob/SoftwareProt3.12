#include "s49.hpp"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include "native_table.hpp"
#include "binding_table.hpp"
namespace s49 {
const std::size_t kNativeFunctionCount = sizeof(kNativeFunctions) / sizeof(kNativeFunctions[0]);
const SchemaField kRecoveredFields[] = {
{"Document","ProjectInfo",0xCBEAE8u},{"Protection","VMVersion",0xCBEB84u},
{"Protection","VMInstances",0xCBEBA0u},{"Procedure","Complexity",0xCBEC14u},
{"Object","ExcludedFromProtection",0xCBECBCu},{"DLL","LoadAtStart",0xCBECECu},
{"Watermark","Value",0xCBEA84u},{"LicenseManager","ActivationServer",0xCBEF08u}};
const std::size_t kRecoveredFieldCount = sizeof(kRecoveredFields) / sizeof(kRecoveredFields[0]);
namespace {
const char* const kSchemaElements[] = {
"Document","NotDocument","Protection","Folders","Folder","Procedures","Procedure",
"ExtOffset","Messages","Message","Objects","Object","LicenseManager","LicenseData",
"License","Comments","DLLBox","DLL","Script","Watermarks","Watermark","Templates",
"Template","ProjectInfo"};
struct AttrDef { const char* element; const char* name; };
const AttrDef kSchemaAttributes[] = {
{"Document","Version"},{"Protection","InputFileName"},{"Protection","Options"},
{"Protection","CheckKernelDebugger"},{"Protection","Packing"},
{"Protection","CompressionMode"},{"Protection","VMCodeSectionName"},
{"Protection","VMComplexity"},{"Protection","VMExecutorCount"},
{"Protection","VMVersion"},{"Protection","VMInstances"},
{"Protection","LicenseDataFileName"},{"Protection","OutputFileName"},
{"Protection","WaterMarkName"},{"Protection","RunParameters"},
{"Protection","VMOptions"},{"Protection","HWID"},{"Protection","ActivationServer"},
{"Folder","Name"},{"Folder","Parent"},{"Folder","Position"},
{"Procedure","MapAddress"},{"Procedure","Address"},{"Procedure","Architecture"},
{"Procedure","IncludedInCompilation"},{"Procedure","Options"},
{"Procedure","CompilationType"},{"Procedure","Complexity"},{"Procedure","Folder"},
{"Procedure","Index"},{"Procedure","BreakOffset"},
{"Message","Id"},{"Object","Type"},{"Object","Name"},{"Object","Architecture"},
{"Object","ExcludedFromPacking"},{"Object","ExcludedFromMemoryProtection"},
{"Object","ExcludedFromImportProtection"},{"Object","ExcludedFromProtection"},
{"LicenseManager","Algorithm"},{"LicenseManager","Bits"},{"LicenseManager","Modulus"},
{"LicenseManager","PrivateExp"},{"LicenseManager","ProductCode"},
{"LicenseManager","PublicExp"},{"LicenseManager","BlackList"},
{"LicenseManager","LicenseData"},{"LicenseManager","ActivationServer"},
{"License","Date"},{"License","CustomerName"},{"License","CustomerEmail"},
{"License","OrderRef"},{"License","SerialNumber"},{"License","Blocked"},
{"DLL","Name"},{"DLL","FileName"},{"DLL","Options"},{"DLL","Folder"},
{"DLL","LoadAtStart"},{"Script","IncludedInCompilation"},
{"Watermark","Id"},{"Watermark","Name"},{"Watermark","UseCount"},
{"Watermark","Enabled"},{"Watermark","Value"},
{"Template","Name"},{"Template","Default"},{"Template","Options"},
{"Template","VMCodeSectionName"}};
std::string trim_copy(const std::string& s) {
std::size_t a = 0;
std::size_t b = s.size();
while (a < b && static_cast<unsigned char>(s[a]) <= ' ') ++a;
while (b > a && static_cast<unsigned char>(s[b - 1]) <= ' ') --b;
return s.substr(a, b - a);
}
std::string decode(const std::string& in) {
std::string out;
out.reserve(in.size());
for (std::size_t i = 0; i < in.size(); ++i) {
if (in[i] != '&') { out += in[i]; continue; }
std::size_t e = in.find(';', i);
if (e == std::string::npos || e - i > 12) { out += in[i]; continue; }
std::string ent = in.substr(i + 1, e - i - 1);
if (ent == "amp") out += '&';
else if (ent == "lt") out += '<';
else if (ent == "gt") out += '>';
else if (ent == "quot") out += '"';
else if (ent == "apos") out += '\'';
else if (ent.size() > 1 && ent[0] == '#') {
int base = (ent.size() > 2 && (ent[1] == 'x' || ent[1] == 'X')) ? 16 : 10;
std::size_t start = base == 16 ? 2 : 1;
unsigned long v = 0;
bool ok = start < ent.size();
for (std::size_t j = start; j < ent.size() && ok; ++j) {
char c = ent[j];
int d = c >= '0' && c <= '9' ? c - '0' : (c >= 'a' && c <= 'f' ? c - 'a' + 10 : (c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1));
if (d < 0 || d >= base) ok = false;
else v = v * static_cast<unsigned long>(base) + static_cast<unsigned long>(d);
}
if (ok && v <= 0x10FFFFul) {
if (v < 0x80ul) out += static_cast<char>(v);
else if (v < 0x800ul) { out += static_cast<char>(0xC0ul | (v >> 6)); out += static_cast<char>(0x80ul | (v & 0x3Ful)); }
else if (v < 0x10000ul) { out += static_cast<char>(0xE0ul | (v >> 12)); out += static_cast<char>(0x80ul | ((v >> 6) & 0x3Ful)); out += static_cast<char>(0x80ul | (v & 0x3Ful)); }
else { out += static_cast<char>(0xF0ul | (v >> 18)); out += static_cast<char>(0x80ul | ((v >> 12) & 0x3Ful)); out += static_cast<char>(0x80ul | ((v >> 6) & 0x3Ful)); out += static_cast<char>(0x80ul | (v & 0x3Ful)); }
} else out += '&' + ent + ';';
} else out += '&' + ent + ';';
i = e;
}
return out;
}
std::string encode(const std::string& in, bool attribute) {
std::string out;
out.reserve(in.size() * 2u);
for (char c : in) {
switch (c) {
case '&': out += "&amp;"; break;
case '<': out += "&lt;"; break;
case '>': out += "&gt;"; break;
case '"': out += attribute ? "&quot;" : "\""; break;
case '\r': out += attribute ? "&#13;" : "\r"; break;
case '\n': out += attribute ? "&#10;" : "\n"; break;
case '\t': out += attribute ? "&#9;" : "\t"; break;
default: out += c;
}
}
return out;
}
void skipws(const std::string& s, std::size_t& i) { while (i < s.size() && static_cast<unsigned char>(s[i]) <= ' ') ++i; }
bool namechar(char c) { return std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '_' || c == ':' || c == '.' || c == '-'; }
std::string readname(const std::string& s, std::size_t& i) {
std::size_t b = i;
while (i < s.size() && namechar(s[i])) ++i;
return s.substr(b, i - b);
}
void emit(std::string& out, const Node& node, int depth) {
if (depth > 64) return;
out.append(static_cast<std::size_t>(depth) * 2u, ' ');
out += '<'; out += node.name;
for (const Attr& a : node.attrs) { out += ' '; out += a.name; out += "=\""; out += encode(a.value, true); out += '"'; }
if (node.children.empty() && node.text.empty()) { out += "/>\n"; return; }
out += '>';
if (!node.text.empty()) {
if (node.cdata) { out += "<![CDATA["; out += node.text; out += "]]>"; }
else out += encode(node.text, false);
}
if (!node.children.empty()) {
out += '\n';
for (const Node& c : node.children) emit(out, c, depth + 1);
out.append(static_cast<std::size_t>(depth) * 2u, ' ');
}
out += "</"; out += node.name; out += ">\n";
}
bool parse_element(const std::string& s, std::size_t& i, Node& out, std::string& error, int depth, std::size_t& budget) {
if (depth > 64 || budget > 200000u) { error = "limit"; return false; }
if (i >= s.size() || s[i] != '<') { error = "open"; return false; }
++i;
out.name = readname(s, i);
if (out.name.empty()) { error = "open"; return false; }
bool self_closing = false;
while (true) {
skipws(s, i);
if (i >= s.size()) { error = "unterminated"; return false; }
if (s[i] == '>') { ++i; break; }
if (s[i] == '/' && i + 1 < s.size() && s[i + 1] == '>') { i += 2; self_closing = true; break; }
std::string an = readname(s, i);
if (an.empty()) { error = "attribute"; return false; }
skipws(s, i);
if (i >= s.size() || s[i] != '=') { error = "attribute"; return false; }
++i;
skipws(s, i);
if (i >= s.size() || (s[i] != '"' && s[i] != '\'')) { error = "quote"; return false; }
char q = s[i++];
std::size_t b = i;
while (i < s.size() && s[i] != q) ++i;
if (i >= s.size()) { error = "quote"; return false; }
Attr a;
a.name = an;
a.value = trim_copy(decode(s.substr(b, i - b)));
out.attrs.push_back(std::move(a));
++i;
}
++budget;
if (self_closing) return true;
std::size_t text_total = 0;
while (true) {
if (i >= s.size()) { error = "unterminated"; return false; }
if (s.compare(i, 2, "</") == 0) {
std::size_t k = i + 2;
skipws(s, k);
std::string nm = readname(s, k);
skipws(s, k);
if (k >= s.size() || s[k] != '>') { error = "close"; return false; }
if (nm != out.name) { error = "mismatch"; return false; }
i = k + 1;
return true;
}
if (s.compare(i, 2, "<?") == 0) { std::size_t e = s.find("?>", i + 2); if (e == std::string::npos) { error = "declaration"; return false; } i = e + 2; continue; }
if (s.compare(i, 4, "<!--") == 0) { std::size_t e = s.find("-->", i + 4); if (e == std::string::npos) { error = "comment"; return false; } i = e + 3; continue; }
if (s.compare(i, 9, "<![CDATA[") == 0) {
std::size_t e = s.find("]]>", i + 9);
if (e == std::string::npos) { error = "CDATA"; return false; }
out.cdata = true;
out.text += s.substr(i + 9, e - i - 9);
text_total += e - i - 9;
i = e + 3;
continue;
}
if (s.compare(i, 2, "<!") == 0) { std::size_t e = s.find('>', i + 2); if (e == std::string::npos) { error = "directive"; return false; } i = e + 1; continue; }
if (s[i] == '<') {
Node c;
if (!parse_element(s, i, c, error, depth + 1, budget)) return false;
out.children.push_back(std::move(c));
continue;
}
std::size_t b = i;
while (i < s.size() && s[i] != '<') ++i;
std::string t = decode(s.substr(b, i - b));
text_total += t.size();
if (text_total > 4194304u) { error = "limit"; return false; }
if (t.find_first_not_of(" \t\r\n") != std::string::npos) out.text += t;
}
}
}
ParseResult parse_project(const std::string& bytes) {
ParseResult result;
std::string s = bytes;
if (s.size() >= 3u && static_cast<unsigned char>(s[0]) == 0xEFu && static_cast<unsigned char>(s[1]) == 0xBBu && static_cast<unsigned char>(s[2]) == 0xBFu) s.erase(0, 3);
std::size_t i = 0;
while (i < s.size()) {
if (static_cast<unsigned char>(s[i]) <= ' ') { ++i; continue; }
if (s.compare(i, 2, "<?") == 0) { std::size_t e = s.find("?>", i + 2); if (e == std::string::npos) { result.error = "declaration"; return result; } i = e + 2; continue; }
if (s.compare(i, 4, "<!--") == 0) { std::size_t e = s.find("-->", i + 4); if (e == std::string::npos) { result.error = "comment"; return result; } i = e + 3; continue; }
break;
}
std::size_t budget = 0;
Node root;
if (!parse_element(s, i, root, result.error, 0, budget)) return result;
std::size_t tail = i;
while (tail < s.size()) {
if (s[tail] == '<') {
if (s.compare(tail, 2, "<?") == 0) { std::size_t e = s.find("?>", tail + 2); if (e == std::string::npos) { result.error = "declaration"; return result; } tail = e + 2; continue; }
if (s.compare(tail, 4, "<!--") == 0) { std::size_t e = s.find("-->", tail + 4); if (e == std::string::npos) { result.error = "comment"; return result; } tail = e + 3; continue; }
if (static_cast<unsigned char>(s[tail]) <= ' ') { ++tail; continue; }
result.error = "trailing";
return result;
}
if (static_cast<unsigned char>(s[tail]) > ' ') { result.error = "trailing"; return result; }
++tail;
}
result.ok = true;
result.root = std::move(root);
return result;
}
std::string serialize_project(const Node& root) {
std::string out = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
emit(out, root, 0);
return out;
}
const Node* child(const Node& node, const std::string& name) {
for (const Node& c : node.children) if (c.name == name) return &c;
return nullptr;
}
std::optional<std::string> attr(const Node& node, const std::string& name) {
for (const Attr& a : node.attrs) if (a.name == name) return a.value;
return std::nullopt;
}
bool has_attr(const Node& node, const std::string& name) { return attr(node, name).has_value(); }
std::size_t native_count() noexcept { return kNativeFunctionCount; }
NativeFunction native_at(std::size_t index) noexcept { return kNativeFunctions[index < kNativeFunctionCount ? index : 0]; }
const NativeFunction* native_find(const char* name) noexcept {
if (name == nullptr) return nullptr;
for (std::size_t i = 0; i < kNativeFunctionCount; ++i) if (std::strcmp(kNativeFunctions[i].name, name) == 0) return &kNativeFunctions[i];
return nullptr;
}
std::size_t named_absent_count() noexcept {
std::size_t n = 0;
for (std::size_t i = 0; i < kNativeFunctionCount; ++i) if (kNativeFunctions[i].namedAbsent) ++n;
return n;
}
bool is_named_absent(const char* name) noexcept {
const NativeFunction* f = native_find(name);
return f != nullptr && f->namedAbsent;
}
bool script_call_known(const char* name) noexcept {
if (name == nullptr) return false;
if (native_find(name) != nullptr) return true;
for (const char* const* p = kShippedBindings; *p != nullptr; ++p) if (std::strcmp(*p, name) == 0) return true;
return false;
}
std::string script_call_result(const char* name) {
const NativeFunction* f = native_find(name);
if (f != nullptr) {
std::string out = "native:";
char buf[16];
std::snprintf(buf, sizeof(buf), "%06X", static_cast<unsigned>(f->funcOff));
out += buf;
out += ":";
out += name;
return out;
}
if (script_call_known(name)) return std::string("binding:") + name;
return std::string("unknown:");
}
bool schema_has_element(const char* name) noexcept {
if (name == nullptr) return false;
for (const char* const* p = kSchemaElements; *p != nullptr; ++p) if (std::strcmp(*p, name) == 0) return true;
return false;
}
bool schema_has_attribute(const char* element, const char* name) noexcept {
if (element == nullptr || name == nullptr) return false;
for (const AttrDef& d : kSchemaAttributes) if (std::strcmp(d.element, element) == 0 && std::strcmp(d.name, name) == 0) return true;
return false;
}
std::size_t schema_element_count() noexcept { return sizeof(kSchemaElements) / sizeof(kSchemaElements[0]); }
std::size_t schema_attribute_count() noexcept { return sizeof(kSchemaAttributes) / sizeof(kSchemaAttributes[0]); }
}
