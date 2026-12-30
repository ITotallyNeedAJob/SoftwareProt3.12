#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>
namespace {
int hexv(char c) noexcept {
if (c >= '0' && c <= '9') return c - '0';
if (c >= 'a' && c <= 'f') return c - 'a' + 10;
if (c >= 'A' && c <= 'F') return c - 'A' + 10;
return -1;
}
struct J {
enum class K : std::uint8_t { Null, Bool, Num, Str, Arr, Obj };
K k{K::Null};
bool b{false};
unsigned long long n{0ULL};
std::string s;
std::vector<J> a;
std::vector<std::pair<std::string, J>> o;
const J* f(const std::string& key) const noexcept {
for (const auto& e : o) if (e.first == key) return &e.second;
return nullptr;
}
};
class JP {
public:
JP(const std::string& text, std::string* err) : d_(text), e_(err) {}
bool parse(J& out) {
ws();
if (!value(out)) return false;
ws();
return pos_ == d_.size();
}
private:
const std::string& d_;
std::size_t pos_{0u};
std::string* e_;
bool fail(const char* m) { if (e_ != nullptr) *e_ = m; return false; }
void ws() noexcept {
while (pos_ < d_.size()) {
const char c = d_[pos_];
if (c == ' ' || c == '\n' || c == '\r' || c == '\t') ++pos_;
else break;
}
}
static int hd(char c) noexcept {
if (c >= '0' && c <= '9') return c - '0';
if (c >= 'a' && c <= 'f') return c - 'a' + 10;
if (c >= 'A' && c <= 'F') return c - 'A' + 10;
return -1;
}
bool lit(const char* t) noexcept {
const std::size_t n = std::strlen(t);
if (d_.size() - pos_ < n) return false;
if (d_.compare(pos_, n, t) != 0) return false;
pos_ += n;
return true;
}
bool str(std::string& out) {
if (pos_ >= d_.size() || d_[pos_] != '"') return fail("expected string");
++pos_;
out.clear();
while (pos_ < d_.size()) {
const unsigned char c = static_cast<unsigned char>(d_[pos_++]);
if (c == '"') return true;
if (c != '\\') { out.push_back(static_cast<char>(c)); continue; }
if (pos_ >= d_.size()) return fail("truncated escape");
const char x = d_[pos_++];
switch (x) {
case '"': out.push_back('"'); break;
case '\\': out.push_back('\\'); break;
case '/': out.push_back('/'); break;
case 'b': out.push_back('\b'); break;
case 'f': out.push_back('\f'); break;
case 'n': out.push_back('\n'); break;
case 'r': out.push_back('\r'); break;
case 't': out.push_back('\t'); break;
case 'u': {
if (d_.size() - pos_ < 4u) return fail("truncated unicode escape");
unsigned int cp = 0u;
for (int i = 0; i < 4; ++i) {
const int v = hd(d_[pos_ + static_cast<std::size_t>(i)]);
if (v < 0) return fail("bad unicode escape");
cp = cp * 16u + static_cast<unsigned int>(v);
}
pos_ += 4u;
if (cp < 0x80u) out.push_back(static_cast<char>(cp));
else if (cp < 0x800u) {
out.push_back(static_cast<char>(0xC0u | (cp >> 6u)));
out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
} else {
out.push_back(static_cast<char>(0xE0u | (cp >> 12u)));
out.push_back(static_cast<char>(0x80u | ((cp >> 6u) & 0x3Fu)));
out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
}
break;
}
default: return fail("bad escape");
}
}
return fail("unterminated string");
}
bool num(J& out) {
const std::size_t start = pos_;
while (pos_ < d_.size()) {
const char c = d_[pos_];
if ((c >= '0' && c <= '9') || c == '-' || c == '+' || c == '.' || c == 'e' || c == 'E') ++pos_;
else break;
}
if (pos_ == start) return fail("expected number");
const std::string t = d_.substr(start, pos_ - start);
if (t.find_first_of(".eE") != std::string::npos) return fail("integer required");
out.k = J::K::Num;
out.n = std::strtoull(t.c_str(), nullptr, 10);
return true;
}
bool value(J& out) {
ws();
if (pos_ >= d_.size()) return fail("unexpected end");
const char c = d_[pos_];
if (c == '{') {
++pos_;
out = J{};
out.k = J::K::Obj;
ws();
if (pos_ < d_.size() && d_[pos_] == '}') { ++pos_; return true; }
while (true) {
ws();
std::string key;
if (!str(key)) return false;
ws();
if (pos_ >= d_.size() || d_[pos_] != ':') return fail("expected colon");
++pos_;
J item;
if (!value(item)) return false;
out.o.emplace_back(std::move(key), std::move(item));
ws();
if (pos_ >= d_.size()) return fail("unterminated object");
if (d_[pos_] == '}') { ++pos_; return true; }
if (d_[pos_] != ',') return fail("expected comma");
++pos_;
}
}
if (c == '[') {
++pos_;
out = J{};
out.k = J::K::Arr;
ws();
if (pos_ < d_.size() && d_[pos_] == ']') { ++pos_; return true; }
while (true) {
J item;
if (!value(item)) return false;
out.a.push_back(std::move(item));
ws();
if (pos_ >= d_.size()) return fail("unterminated array");
if (d_[pos_] == ']') { ++pos_; return true; }
if (d_[pos_] != ',') return fail("expected comma");
++pos_;
}
}
if (c == '"') { out = J{}; out.k = J::K::Str; return str(out.s); }
if (c == 't') { if (!lit("true")) return fail("bad literal"); out = J{}; out.k = J::K::Bool; out.b = true; return true; }
if (c == 'f') { if (!lit("false")) return fail("bad literal"); out = J{}; out.k = J::K::Bool; return true; }
if (c == 'n') { if (!lit("null")) return fail("bad literal"); out = J{}; return true; }
return num(out);
}
};
bool rd(const std::string& p, std::string& d, std::string* e) {
std::ifstream s(p, std::ios::binary);
if (!s) { if (e != nullptr) *e = "cannot open input"; return false; }
s.seekg(0, std::ios::end);
const std::streamoff n = s.tellg();
if (n < 0 || n > 268435456) { if (e != nullptr) *e = "bad input size"; return false; }
s.seekg(0, std::ios::beg);
d.resize(static_cast<std::size_t>(n));
if (n > 0 && !s.read(&d[0], n)) { if (e != nullptr) *e = "short read"; return false; }
return true;
}
bool doc(const std::string& p, J& out, std::string* e) {
std::string t;
if (!rd(p, t, e)) return false;
JP parser(t, e);
return parser.parse(out);
}
bool u32(const J* v, std::uint32_t& out) {
if (v == nullptr || v->k != J::K::Num || v->n > 0xffffffffULL) return false;
out = static_cast<std::uint32_t>(v->n);
return true;
}
bool hx(const std::string& s, std::uint32_t& out) {
std::size_t i = 0u;
if (s.size() > 2u && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) i = 2u;
if (i >= s.size() || s.size() - i > 8u) return false;
std::uint32_t v = 0u;
for (; i < s.size(); ++i) {
const int d = hexv(s[i]);
if (d < 0) return false;
v = v * 16u + static_cast<std::uint32_t>(d);
}
out = v;
return true;
}
struct F { std::uint32_t bc{0u}; std::uint32_t h{0u}; std::uint8_t len{0u}; std::uint8_t op{0u}; std::string bytes; };
bool load_fetches(const std::string& p, std::vector<F>& out, std::string* e) {
out.clear();
J root;
if (!doc(p, root, e)) return false;
const J* fa = root.f("fetches");
if (fa == nullptr || fa->k != J::K::Arr || fa->a.empty() || fa->a.size() > 4000000u) { if (e != nullptr) *e = "bad fetch array"; return false; }
out.reserve(fa->a.size());
for (const J& item : fa->a) {
F f;
std::uint32_t len = 0u;
std::uint32_t op = 0u;
if (!u32(item.f("bc_rva"), f.bc) || !u32(item.f("handler_rva"), f.h)) { if (e != nullptr) *e = "bad fetch address"; return false; }
if (!u32(item.f("ln"), len) || len < 1u || len > 5u) { if (e != nullptr) *e = "bad fetch length"; return false; }
if (!u32(item.f("opcode"), op) || op > 255u) { if (e != nullptr) *e = "bad fetch opcode"; return false; }
const J* bs = item.f("bytes");
if (bs == nullptr || bs->k != J::K::Str) { if (e != nullptr) *e = "bad fetch bytes"; return false; }
f.len = static_cast<std::uint8_t>(len);
f.op = static_cast<std::uint8_t>(op);
f.bytes = bs->s;
out.push_back(std::move(f));
}
return true;
}
std::string upper(std::string s) {
std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>((c >= 'a' && c <= 'z') ? c - 32 : c); });
return s;
}
bool has(const std::string& s, const char* t) { return s.find(t) != std::string::npos; }
std::string ctrl_kind(const std::string& m) {
const std::string u = upper(m);
if (u == "VM_JMP" || u == "JMP" || u == "BRANCH_JMP") return "jmp";
if (u == "VM_EXIT" || u == "EXIT" || u == "VM_RET_TO_NATIVE") return "exit";
if (u == "VM_CALL") return "call";
if (u == "VM_RET" || u == "RET") return "ret";
if (has(u, "BRANCH") || has(u, "JCC") || has(u, "CONDJMP")) return "branch";
if (has(u, "EXCEPT") || has(u, "UNWIND") || has(u, "THROW")) return "except";
return "";
}
bool load_sem(const std::string& p, std::map<std::uint8_t, std::string>& mn, std::map<std::uint8_t, std::string>& kind, std::string* e) {
mn.clear();
kind.clear();
J root;
if (!doc(p, root, e)) return false;
const J* ops = root.f("opcodes");
if (ops == nullptr || ops->k != J::K::Obj) { if (e != nullptr) *e = "bad semantics"; return false; }
for (const auto& kv : ops->o) {
std::uint32_t op = 0u;
if (!hx(kv.first, op) || op > 255u) continue;
const J* m = kv.second.f("mnemonic");
if (m == nullptr || m->k != J::K::Str) continue;
const std::uint8_t o = static_cast<std::uint8_t>(op);
mn[o] = m->s;
const std::string k = ctrl_kind(m->s);
if (!k.empty()) kind[o] = k;
}
if (kind.empty()) { if (e != nullptr) *e = "no control handlers"; return false; }
return true;
}
std::string kind_of(std::uint8_t op, const std::map<std::uint8_t, std::string>& kind) {
const auto it = kind.find(op);
return it == kind.end() ? std::string() : it->second;
}
bool terminal(const std::string& k) {
return k == "jmp" || k == "exit" || k == "call" || k == "ret" || k == "branch" || k == "except";
}
struct Res {
std::size_t blocks{0u};
std::size_t edges{0u};
std::size_t loops{0u};
std::size_t unresolved{0u};
std::size_t visited{0u};
bool capped{false};
};
std::vector<std::pair<std::size_t, std::size_t>> slices_of(const std::vector<F>& f, const std::map<std::uint8_t, std::string>& kind) {
std::vector<std::pair<std::size_t, std::size_t>> s;
for (std::size_t i = 0u; i < f.size(); ++i) {
bool start = i == 0u;
if (i > 0u) {
const std::string k = kind_of(f[i - 1u].op, kind);
if (terminal(k) || f[i].bc != f[i - 1u].bc + f[i - 1u].len) start = true;
}
if (start) s.emplace_back(i, i + 1u);
else s.back().second = i + 1u;
}
return s;
}
Res baseline(const std::vector<F>& f, const std::map<std::uint8_t, std::string>& kind, std::size_t cap) {
Res r;
const auto s = slices_of(f, kind);
std::map<std::uint32_t, std::size_t> head;
for (const auto& slice : s) {
const std::size_t n = slice.second - slice.first;
const auto it = head.find(f[slice.first].bc);
if (it == head.end()) head[f[slice.first].bc] = n;
else if (n > it->second) it->second = n;
}
r.blocks = head.size();
std::set<std::pair<std::uint32_t, std::uint32_t>> ue;
for (std::size_t i = 0u; i + 1u < s.size(); ++i) {
const std::string k = kind_of(f[s[i].second - 1u].op, kind);
if (k == "jmp" || k == "exit") ue.emplace(f[s[i].first].bc, f[s[i + 1u].first].bc);
else ++r.unresolved;
}
r.edges = ue.size();
std::map<std::uint32_t, std::vector<std::uint32_t>> adj;
for (const auto& e : ue) adj[e.first].push_back(e.second);
std::set<std::uint32_t> seen{f.front().bc};
std::deque<std::uint32_t> q{f.front().bc};
while (!q.empty()) {
const std::uint32_t n = q.front();
q.pop_front();
if (seen.size() > cap) { r.capped = true; r.visited = seen.size(); return r; }
const auto it = adj.find(n);
if (it == adj.end()) continue;
for (const std::uint32_t to : it->second) if (seen.insert(to).second) q.push_back(to);
}
r.visited = seen.size();
std::map<std::uint32_t, int> color;
std::vector<std::pair<std::uint32_t, std::size_t>> st;
std::set<std::pair<std::uint32_t, std::uint32_t>> back;
color[f.front().bc] = 1;
st.emplace_back(f.front().bc, 0u);
while (!st.empty()) {
const std::uint32_t n = st.back().first;
const std::size_t idx = st.back().second;
const auto it = adj.find(n);
if (it == adj.end() || idx >= it->second.size()) { color[n] = 2; st.pop_back(); continue; }
++st.back().second;
const std::uint32_t to = it->second[idx];
if (color[to] == 1) back.emplace(n, to);
else if (color[to] == 0) { color[to] = 1; st.emplace_back(to, 0u); }
}
r.loops = back.size();
return r;
}
std::uint8_t ub(char c) {
const int v = hexv(c);
return v < 0 ? 0u : static_cast<std::uint8_t>(v);
}
std::uint8_t byte_at(const F& f, std::size_t i) {
if (2u * i + 1u >= f.bytes.size()) return 0u;
return static_cast<std::uint8_t>((ub(f.bytes[2u * i]) << 4) | ub(f.bytes[2u * i + 1u]));
}
std::uint32_t imm(const F& f, std::size_t n) {
std::uint32_t v = 0u;
for (std::size_t i = 0u; i < n; ++i) v |= static_cast<std::uint32_t>(byte_at(f, 1u + i)) << (8u * static_cast<unsigned>(i));
return v;
}
std::uint8_t idx(const F& f) { return byte_at(f, 1u); }
struct Ext {
Res r;
std::size_t computed{0u};
std::size_t observed{0u};
std::size_t calls{0u};
std::size_t rets{0u};
std::size_t exceptions{0u};
std::size_t jmp_exec{0u};
std::size_t exits{0u};
std::size_t heads{0u};
std::vector<std::pair<std::uint32_t, std::uint32_t>> unique;
std::vector<std::pair<std::uint32_t, std::uint32_t>> back;
};
Ext extended(const std::vector<F>& f, const std::map<std::uint8_t, std::string>& mn, const std::map<std::uint8_t, std::string>& kind, std::size_t cap) {
Ext x;
const auto s = slices_of(f, kind);
x.r.blocks = s.size();
std::vector<std::optional<std::uint32_t>> stack;
std::array<std::optional<std::uint32_t>, 256u> regs{};
std::vector<std::uint32_t> calls;
std::set<std::uint32_t> hs;
std::set<std::pair<std::uint32_t, std::uint32_t>> unique;
std::vector<std::pair<std::uint32_t, std::uint32_t>> dyn;
auto pop = [&stack]() -> std::optional<std::uint32_t> {
if (stack.empty()) return std::nullopt;
const auto v = stack.back();
stack.pop_back();
return v;
};
for (std::size_t i = 0u; i < f.size(); ++i) {
const F& ins = f[i];
const std::string m = upper(mn.count(ins.op) ? mn.at(ins.op) : std::string());
hs.insert(ins.bc);
if (m == "PUSH_IMM32") stack.push_back(imm(ins, 4u));
else if (m == "PUSH_IMM16") stack.push_back(imm(ins, 2u));
else if (m == "PUSH_IMM8") stack.push_back(imm(ins, 1u));
else if (m == "PUSH_REG") stack.push_back(regs[idx(ins)]);
else if (m == "POP_REG") regs[idx(ins)] = pop();
else if (m == "VM_ADD" || m == "VM_SUB") {
const auto b = pop();
const auto a = pop();
if (a.has_value() && b.has_value()) stack.push_back(m == "VM_ADD" ? static_cast<std::uint32_t>(*a + *b) : static_cast<std::uint32_t>(*a - *b));
else stack.push_back(std::nullopt);
} else if (m == "VM_NOT") {
const auto a = pop();
stack.push_back(a.has_value() ? std::optional<std::uint32_t>(static_cast<std::uint32_t>(~*a)) : std::nullopt);
} else if (m == "VM_JMP") {
++x.jmp_exec;
const auto t = pop();
if (i + 1u < f.size()) {
const std::uint32_t to = f[i + 1u].bc;
if (t.has_value() && *t == to) ++x.computed;
else { ++x.observed; ++x.r.unresolved; }
} else ++x.r.unresolved;
} else if (m == "VM_EXIT") {
++x.exits;
} else if (m == "VM_CALL") {
const auto t = pop();
if (i + 1u < f.size()) calls.push_back(f[i + 1u].bc);
if (t.has_value()) ++x.computed;
else ++x.r.unresolved;
} else if (m == "VM_RET") {
if (!calls.empty()) { calls.pop_back(); ++x.rets; }
else ++x.r.unresolved;
} else if (has(m, "BRANCH") || has(m, "JCC")) {
const auto t = pop();
if (t.has_value()) ++x.computed;
else ++x.r.unresolved;
} else if (has(m, "EXCEPT") || has(m, "UNWIND") || has(m, "THROW")) {
++x.r.unresolved;
} else if (!m.empty()) {
stack.clear();
regs.fill(std::nullopt);
}
}
for (const auto& slice : s) {
const std::string k = kind_of(f[slice.second - 1u].op, kind);
if (k == "except") { ++x.exceptions; continue; }
if (!terminal(k) || slice.second >= f.size()) continue;
const std::uint32_t from = f[slice.first].bc;
const std::uint32_t to = f[slice.second].bc;
dyn.emplace_back(from, to);
unique.emplace(from, to);
if (k == "call") ++x.calls;
}
x.heads = hs.size();
x.r.edges = dyn.size();
std::set<std::uint32_t> seen{dyn.empty() ? f.front().bc : dyn.front().first};
std::deque<std::uint32_t> q;
q.push_back(*seen.begin());
while (!q.empty()) {
const std::uint32_t n = q.front();
q.pop_front();
if (seen.size() > cap) { x.r.capped = true; x.r.visited = seen.size(); return x; }
for (const auto& e : dyn) if (e.first == n && seen.insert(e.second).second) q.push_back(e.second);
}
x.r.visited = seen.size();
std::map<std::uint32_t, std::vector<std::uint32_t>> adj;
for (const auto& e : unique) adj[e.first].push_back(e.second);
std::map<std::uint32_t, int> color;
std::vector<std::pair<std::uint32_t, std::size_t>> st;
std::set<std::pair<std::uint32_t, std::uint32_t>> back;
const std::uint32_t entry = f.front().bc;
color[entry] = 1;
st.emplace_back(entry, 0u);
while (!st.empty()) {
const std::uint32_t n = st.back().first;
const std::size_t idx = st.back().second;
const auto it = adj.find(n);
if (it == adj.end() || idx >= it->second.size()) { color[n] = 2; st.pop_back(); continue; }
++st.back().second;
const std::uint32_t to = it->second[idx];
if (color[to] == 1) back.emplace(n, to);
else if (color[to] == 0) { color[to] = 1; st.emplace_back(to, 0u); }
}
x.r.loops = back.size();
x.unique.assign(unique.begin(), unique.end());
x.back.assign(back.begin(), back.end());
return x;
}
}
int main(int argc, char** argv) {
if (argc < 4) { std::cerr << "usage: cfgx <trace.json> <semantics.json> <max-blocks>\n"; return 2; }
std::size_t cap = 0u;
try { cap = static_cast<std::size_t>(std::stoull(argv[3])); } catch (...) { return 2; }
std::string err;
std::vector<F> f;
if (!load_fetches(argv[1], f, &err)) { std::cerr << err << "\n"; return 1; }
std::map<std::uint8_t, std::string> mn;
std::map<std::uint8_t, std::string> kind;
if (!load_sem(argv[2], mn, kind, &err)) { std::cerr << err << "\n"; return 1; }
const Res b = baseline(f, kind, cap);
const Ext x = extended(f, mn, kind, cap);
std::cout << "fetches " << f.size() << " distinct_heads " << x.heads << "\n";
std::cout << "baseline blocks " << b.blocks << " edges " << b.edges << " loops " << b.loops << " unresolved " << b.unresolved << " visited " << b.visited << " capped " << (b.capped ? 1 : 0) << "\n";
std::cout << "extended blocks " << x.r.blocks << " edges " << x.r.edges << " loops " << x.r.loops << " unresolved " << x.r.unresolved << " visited " << x.r.visited << " capped " << (x.r.capped ? 1 : 0) << "\n";
std::cout << "jump_exec " << x.jmp_exec << " computed " << x.computed << " observed " << x.observed << " call_edges " << x.calls << " ret_edges " << x.rets << " exception_edges " << x.exceptions << " exits " << x.exits << "\n";
char buf[32];
for (const auto& e : x.unique) {
std::snprintf(buf, sizeof(buf), "0x%08x", e.first);
const std::string a(buf);
std::snprintf(buf, sizeof(buf), "0x%08x", e.second);
std::cout << "edge " << a << " -> " << buf << "\n";
}
for (const auto& e : x.back) {
std::snprintf(buf, sizeof(buf), "0x%08x", e.first);
const std::string a(buf);
std::snprintf(buf, sizeof(buf), "0x%08x", e.second);
std::cout << "back " << a << " -> " << buf << "\n";
}
return 0;
}
