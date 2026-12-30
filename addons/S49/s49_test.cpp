#include "s49.hpp"
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
namespace {
bool same(const s49::Node& a, const s49::Node& b) {
if (a.name != b.name || a.text != b.text || a.cdata != b.cdata || a.attrs.size() != b.attrs.size() || a.children.size() != b.children.size()) return false;
for (std::size_t i = 0; i < a.attrs.size(); ++i) if (a.attrs[i].name != b.attrs[i].name || a.attrs[i].value != b.attrs[i].value) return false;
for (std::size_t i = 0; i < a.children.size(); ++i) if (!same(a.children[i], b.children[i])) return false;
return true;
}
std::string read_all(const std::filesystem::path& p) {
std::ifstream in(p, std::ios::binary);
std::ostringstream ss;
ss << in.rdbuf();
return ss.str();
}
int coverage(const std::filesystem::path& root) {
std::size_t files = 0, parsed = 0, roundtrip = 0, idempotent = 0, elements = 0, attributes = 0, uncovered = 0;
if (!std::filesystem::exists(root)) { std::printf("MISSING_ROOT\n"); return 1; }
for (std::filesystem::recursive_directory_iterator it(root), end; it != end; ++it) {
if (!it->is_regular_file() || it->path().extension() != ".vmp") continue;
++files;
if (files > 20000u) break;
std::string bytes = read_all(it->path());
s49::ParseResult p = s49::parse_project(bytes);
if (!p.ok) continue;
++parsed;
std::string out = s49::serialize_project(p.root);
s49::ParseResult q = s49::parse_project(out);
if (!q.ok) continue;
++roundtrip;
if (same(p.root, q.root)) ++idempotent;
std::vector<const s49::Node*> stack;
stack.push_back(&p.root);
while (!stack.empty()) {
const s49::Node* n = stack.back();
stack.pop_back();
++elements;
if (!s49::schema_has_element(n->name.c_str())) ++uncovered;
for (const s49::Attr& a : n->attrs) {
++attributes;
if (!s49::schema_has_attribute(n->name.c_str(), a.name.c_str())) ++uncovered;
}
for (const s49::Node& c : n->children) stack.push_back(&c);
}
}
std::printf("files=%zu parsed=%zu roundtrip=%zu idempotent=%zu elements=%zu attributes=%zu uncovered=%zu schema_elements=%zu schema_attributes=%zu\n", files, parsed, roundtrip, idempotent, elements, attributes, uncovered, s49::schema_element_count(), s49::schema_attribute_count());
return parsed > 0 && parsed == roundtrip && roundtrip == idempotent && uncovered == 0 ? 0 : 1;
}
int native_tests() {
std::size_t absent = 0, verified = 0, called = 0;
const char* names[] = {"__call","alignment","baseSegment","baseType","comment","compilationType","compile","declaringType","delete","dump","entryPointToken","fields","files","folder","forwardedName","fullName","implFlags","indexOf","info","link","links","lockToKey","methods","namespace","needCompile","operand","options","parent","preffix","ranges","setCompilationType","setDump","setFolder","setLockToKey","setNamespace","signature","streams","symbols","text","value","xproc"};
for (const char* n : names) {
if (s49::is_named_absent(n)) ++absent;
const s49::NativeFunction* f = s49::native_find(n);
if (f != nullptr && f->funcOff >= 0x1000u) ++verified;
std::string r = s49::script_call_result(n);
if (r.rfind("native:", 0) == 0) ++called;
}
std::printf("native_count=%zu named_absent_pairs=%zu absent_names=%zu verified=%zu called=%zu core=%s setEnvironmentVariable=%s\n", s49::native_count(), s49::named_absent_count(), absent, verified, called, s49::script_call_result("core").c_str(), s49::script_call_result("setEnvironmentVariable").c_str());
return absent == sizeof(names) / sizeof(names[0]) && verified == absent && called == absent && s49::native_count() == 320u && s49::named_absent_count() == 85u ? 0 : 1;
}
int recovered_tests() {
std::size_t ok = 0;
for (std::size_t i = 0; i < s49::kRecoveredFieldCount; ++i) {
const s49::SchemaField& f = s49::kRecoveredFields[i];
if (std::strcmp(f.attribute, "ProjectInfo") == 0 ? s49::schema_has_element(f.element) : (s49::schema_has_element(f.element) && s49::schema_has_attribute(f.element, f.attribute))) ++ok;
}
std::string xml = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<Document Version=\"2\"><Protection InputFileName=\"a.exe\" Options=\"5064\" VMVersion=\"3.11.0\" VMInstances=\"2\" VMCodeSectionName=\".vmp\"><Procedures><Procedure MapAddress=\"F\" Options=\"1\" CompilationType=\"0\" Complexity=\"20\"/></Procedures><Objects><Object Type=\"Segment\" Name=\".text\" ExcludedFromPacking=\"false\" ExcludedFromProtection=\"true\"/></Objects></Protection><LicenseManager Algorithm=\"RSA\" Bits=\"2048\" ActivationServer=\"https://x\"/><DLLBox><DLL Name=\"a\" FileName=\"a.dll\" LoadAtStart=\"true\"/></DLLBox><Script IncludedInCompilation=\"true\"><![CDATA[print(1)]]></Script><ProjectInfo>note</ProjectInfo></Document>\n";
s49::ParseResult p = s49::parse_project(xml);
bool fields = p.ok && s49::attr(*s49::child(p.root, "Protection"), "VMVersion").value_or("") == "3.11.0" && s49::attr(*s49::child(p.root, "Protection"), "VMInstances").value_or("") == "2" && s49::attr(*s49::child(*s49::child(*s49::child(p.root, "Protection"), "Procedures"), "Procedure"), "Complexity").value_or("") == "20" && s49::attr(*s49::child(*s49::child(*s49::child(p.root, "Protection"), "Objects"), "Object"), "ExcludedFromProtection").value_or("") == "true" && s49::attr(*s49::child(p.root, "LicenseManager"), "ActivationServer").value_or("") == "https://x";
std::string out = s49::parse_project(s49::serialize_project(p.root)).ok ? "ok" : "bad";
std::printf("recovered_fields=%zu roundtrip=%s parse=%s\n", ok, out.c_str(), p.ok ? "ok" : "bad");
return ok == s49::kRecoveredFieldCount && p.ok && out == "ok" && fields ? 0 : 1;
}
}
int main(int argc, char** argv) {
if (argc < 2) return 2;
if (std::strcmp(argv[1], "native") == 0) return native_tests();
if (std::strcmp(argv[1], "recovered") == 0) return recovered_tests();
if (std::strcmp(argv[1], "coverage") == 0 && argc >= 3) return coverage(argv[2]);
return 2;
}
