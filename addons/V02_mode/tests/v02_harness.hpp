#ifndef V02_HARNESS_HPP
#define V02_HARNESS_HPP
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#if defined(_WIN32)
#include <windows.h>
#else
#include <sys/wait.h>
#include <unistd.h>
#endif
namespace harness {
struct Status {
int mode;
std::string state;
std::string executed;
std::string unavailable;
std::string diagnostic;
};
inline void put16(std::vector<std::uint8_t>& b, std::size_t o, std::uint16_t v) {
b[o] = static_cast<std::uint8_t>(v & 0xffu);
b[o + 1u] = static_cast<std::uint8_t>((v >> 8u) & 0xffu);
}
inline void put32(std::vector<std::uint8_t>& b, std::size_t o, std::uint32_t v) {
for (std::size_t i = 0u; i < 4u; ++i)
b[o + i] = static_cast<std::uint8_t>((v >> (8u * i)) & 0xffu);
}
inline std::vector<std::uint8_t> make_pe() {
std::vector<std::uint8_t> b(0x400u, 0u);
b[0u] = 'M';
b[1u] = 'Z';
put32(b, 0x3cu, 0x80u);
put32(b, 0x80u, 0x00004550u);
put16(b, 0x84u, 0x014cu);
put16(b, 0x86u, 1u);
put16(b, 0x94u, 96u);
put16(b, 0x96u, 0x0102u);
const std::size_t opt = 0x80u + 24u;
put16(b, opt, 0x010bu);
put32(b, opt + 32u, 0x1000u);
put32(b, opt + 36u, 0x200u);
put32(b, opt + 56u, 0x2000u);
put32(b, opt + 60u, 0x200u);
const std::size_t sec = opt + 96u;
b[sec] = '.';
b[sec + 1u] = 't';
b[sec + 2u] = 'e';
b[sec + 3u] = 'x';
b[sec + 4u] = 't';
put32(b, sec + 8u, 0x100u);
put32(b, sec + 12u, 0x1000u);
put32(b, sec + 16u, 0x200u);
put32(b, sec + 20u, 0x200u);
put32(b, sec + 36u, 0x60000020u);
for (std::size_t i = 0x200u; i < 0x400u; ++i)
b[i] = static_cast<std::uint8_t>(i & 0xffu);
return b;
}
inline bool write_all(const std::filesystem::path& p, const std::vector<std::uint8_t>& b) {
std::ofstream out(p, std::ios::binary | std::ios::trunc);
if (!out) return false;
if (!b.empty())
out.write(reinterpret_cast<const char*>(b.data()),
static_cast<std::streamsize>(b.size()));
out.flush();
return static_cast<bool>(out);
}
inline std::vector<std::uint8_t> read_all(const std::filesystem::path& p) {
std::ifstream in(p, std::ios::binary);
if (!in) return {};
return std::vector<std::uint8_t>(std::istreambuf_iterator<char>(in),
std::istreambuf_iterator<char>());
}
inline std::string read_text(const std::filesystem::path& p) {
std::ifstream in(p, std::ios::binary);
if (!in) return {};
return std::string(std::istreambuf_iterator<char>(in),
std::istreambuf_iterator<char>());
}
inline std::string quote(const std::string& s) {
std::string r = "\"";
for (char c : s) { if (c == '"') r += '\\'; r += c; }
r += '"';
return r;
}
inline int run_process(const std::string& exe, const std::vector<std::string>& args) {
std::string line = quote(exe);
for (const std::string& a : args) line += " " + quote(a);
std::vector<char> cmd(line.begin(), line.end());
cmd.push_back('\0');
#if defined(_WIN32)
STARTUPINFOA si{};
si.cb = sizeof(si);
PROCESS_INFORMATION pi{};
if (!CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, FALSE, 0,
nullptr, nullptr, &si, &pi)) return -1;
WaitForSingleObject(pi.hProcess, INFINITE);
DWORD code = 0;
GetExitCodeProcess(pi.hProcess, &code);
CloseHandle(pi.hThread);
CloseHandle(pi.hProcess);
return static_cast<int>(code);
#else
(void)cmd;
std::vector<char*> av;
av.push_back(const_cast<char*>(exe.c_str()));
for (const std::string& a : args) av.push_back(const_cast<char*>(a.c_str()));
av.push_back(nullptr);
const pid_t pid = fork();
if (pid < 0) return -1;
if (pid == 0) { execvp(exe.c_str(), av.data()); _exit(127); }
int code = 0;
waitpid(pid, &code, 0);
return WIFEXITED(code) ? WEXITSTATUS(code) : -1;
#endif
}
inline Status parse_status(const std::filesystem::path& p) {
Status s{};
s.mode = -1;
std::ifstream in(p);
std::string line;
while (std::getline(in, line)) {
const std::size_t eq = line.find('=');
if (eq == std::string::npos) continue;
const std::string key = line.substr(0u, eq);
const std::string val = line.substr(eq + 1u);
if (key == "state") s.state = val;
else if (key == "mode") s.mode = std::atoi(val.c_str());
else if (key == "executed") s.executed = val;
else if (key == "unavailable") s.unavailable = val;
else if (key == "diagnostic") s.diagnostic = val;
}
return s;
}
inline bool contains(const std::string& hay, const std::string& needle) {
return hay.find(needle) != std::string::npos;
}
}
#endif
