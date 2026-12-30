#include "harness.hpp"
#include "mode.hpp"
#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>
#ifndef V02_DRIVER_ON
#define V02_DRIVER_ON ""
#endif
namespace {
int checks = 0;
int failures = 0;
void check(bool ok, const char* label) {
++checks;
if (!ok) { ++failures; std::printf("FAIL: %s\n", label); }
}
struct Case {
const char* name;
std::vector<std::uint8_t> bytes;
};
}
int main() {
const std::string on = V02_DRIVER_ON;
check(!on.empty(), "ON driver target defined");
if (on.empty()) return 1;
std::error_code ec;
const std::filesystem::path dir =
std::filesystem::temp_directory_path() / "v02_fail_closed";
std::filesystem::remove_all(dir, ec);
std::filesystem::create_directories(dir, ec);
const std::vector<std::uint8_t> good = harness::make_pe();
std::vector<Case> cases;
cases.push_back(Case{"text", std::vector<std::uint8_t>(
{'h', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd'})});
cases.push_back(Case{"truncated", std::vector<std::uint8_t>(
good.begin(), good.begin() + 64)});
std::vector<std::uint8_t> bad_sig = good;
bad_sig[0x80u] = 0u;
bad_sig[0x81u] = 0u;
cases.push_back(Case{"bad_signature", bad_sig});
std::vector<std::uint8_t> no_sections = good;
harness::put16(no_sections, 0x86u, 0u);
cases.push_back(Case{"no_sections", no_sections});
for (const Case& c : cases) {
const std::filesystem::path in = dir / (std::string(c.name) + ".bin");
const std::filesystem::path out = dir / (std::string(c.name) + ".out");
const std::filesystem::path status = dir / (std::string(c.name) + ".status");
check(harness::write_all(in, c.bytes), std::string("wrote ").append(c.name).c_str());
const int code = harness::run_process(
on, {in.string(), out.string(), status.string()});
check(code == v02::kExitError, std::string(c.name).append(" exits error").c_str());
check(!std::filesystem::exists(out, ec),
std::string(c.name).append(" wrote no output").c_str());
const harness::Status s = harness::parse_status(status);
check(s.mode == 1, std::string(c.name).append(" mode 1").c_str());
check(s.state == "ERROR", std::string(c.name).append(" state ERROR").c_str());
check(s.executed.empty(), std::string(c.name).append(" executed empty").c_str());
check(s.executed.find("protect") == std::string::npos,
std::string(c.name).append(" no protect claim").c_str());
check(s.unavailable == "protect,virtualize",
std::string(c.name).append(" unavailable truthful").c_str());
check(!s.diagnostic.empty(),
std::string(c.name).append(" diagnostic present").c_str());
}
std::filesystem::remove_all(dir, ec);
std::printf("r004 fail closed: %d checks, %d failures\n", checks, failures);
return failures == 0 ? 0 : 1;
}
