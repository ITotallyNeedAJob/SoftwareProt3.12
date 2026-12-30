#include "harness.hpp"
#include "mode.hpp"
#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>
#ifndef V02_DRIVER_ON
#define V02_DRIVER_ON ""
#endif
#ifndef V02_DRIVER_OFF
#define V02_DRIVER_OFF ""
#endif
namespace {
int checks = 0;
int failures = 0;
void check(bool ok, const char* label) {
++checks;
if (!ok) { ++failures; std::printf("FAIL: %s\n", label); }
}
std::vector<std::string> lines(const std::string& text) {
std::vector<std::string> out;
std::size_t start = 0u;
while (start < text.size()) {
const std::size_t end = text.find('\n', start);
if (end == std::string::npos) {
out.push_back(text.substr(start));
break;
}
std::string piece = text.substr(start, end - start);
if (!piece.empty() && piece.back() == '\r') piece.pop_back();
out.push_back(piece);
start = end + 1u;
}
return out;
}
}
int main() {
const std::string on = V02_DRIVER_ON;
const std::string off = V02_DRIVER_OFF;
check(!on.empty() && !off.empty(), "both drivers defined");
if (on.empty() || off.empty()) return 1;
std::error_code ec;
const std::filesystem::path dir =
std::filesystem::temp_directory_path() / "v02_status_contract";
std::filesystem::remove_all(dir, ec);
std::filesystem::create_directories(dir, ec);
const std::filesystem::path in = dir / "in.exe";
check(harness::write_all(in, harness::make_pe()), "wrote PE input");
const std::filesystem::path on_out = dir / "on.exe";
const std::filesystem::path on_status = dir / "on.status";
check(harness::run_process(on, {in.string(), on_out.string(),
on_status.string()}) == v02::kExitOk, "ON run exited zero");
const std::vector<std::string> on_lines = lines(harness::read_text(on_status));
check(on_lines.size() == 5u, "ON status has five lines");
if (on_lines.size() == 5u) {
check(on_lines[0] == "state=OK", "ON line one");
check(on_lines[1] == "mode=1", "ON line two");
check(on_lines[2] == "executed=validate,protect", "ON line three");
check(on_lines[3] == "unavailable=virtualize", "ON line four");
check(on_lines[4] == "diagnostic=", "ON line five");
}
const std::filesystem::path off_out = dir / "off.exe";
const std::filesystem::path off_status = dir / "off.status";
check(harness::run_process(off, {in.string(), off_out.string(),
off_status.string()}) == v02::kExitRefused, "OFF run exited refused");
const std::vector<std::string> off_lines = lines(harness::read_text(off_status));
check(off_lines.size() == 5u, "OFF status has five lines");
if (off_lines.size() == 5u) {
check(off_lines[0] == "state=REFUSED", "OFF line one");
check(off_lines[1] == "mode=0", "OFF line two");
check(off_lines[2] == "executed=", "OFF line three");
check(off_lines[3] == "unavailable=protect,virtualize", "OFF line four");
check(off_lines[4]== "diagnostic=reconstructed targets disabled (VMP_BUILD_RECONSTRUCTED_TARGETS=OFF)", "OFF line five");
}
const std::string on_text = harness::read_text(on_status);
const std::string off_text = harness::read_text(off_status);
check(!harness::contains(on_text, "REFUSED"), "ON text has no refusal state");
check(!harness::contains(off_text, "state=OK"), "OFF text has no success state");
check(!harness::contains(on_text, "executed=virtualize"),
"ON never claims virtualize executed");
check(!harness::contains(off_text, "executed=protect"),
"OFF never claims protect executed");
check(!harness::contains(off_text, "transformation available"),
"OFF carries no dishonest transformation claim");
std::filesystem::remove_all(dir, ec);
std::printf("r005 status truth: %d checks, %d failures\n", checks, failures);
return failures == 0 ? 0 : 1;
}
