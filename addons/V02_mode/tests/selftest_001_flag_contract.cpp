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
}
int main() {
const std::string on = V02_DRIVER_ON;
const std::string off = V02_DRIVER_OFF;
check(!on.empty(), "ON driver target defined");
check(!off.empty(), "OFF driver target defined");
if (on.empty() || off.empty()) return 1;
std::error_code ec;
const std::filesystem::path dir =
std::filesystem::temp_directory_path() / "v02_flag_contract";
std::filesystem::remove_all(dir, ec);
std::filesystem::create_directories(dir, ec);
const std::filesystem::path in = dir / "in.exe";
check(harness::write_all(in, harness::make_pe()), "wrote valid PE fixture");
const std::filesystem::path on_out = dir / "on.exe";
const std::filesystem::path on_status = dir / "on.status";
const int on_code = harness::run_process(
on, {in.string(), on_out.string(), on_status.string()});
check(on_code == v02::kExitOk, "ON driver exits zero");
const harness::Status on_s = harness::parse_status(on_status);
check(on_s.mode == 1, "ON status reports mode 1");
check(on_s.state == "OK", "ON status state OK");
check(on_s.executed == "validate,protect", "ON executed stages truthful");
check(on_s.unavailable == "virtualize", "ON unavailable stage truthful");
check(on_s.diagnostic.empty(), "ON diagnostic empty");
check(on_s.executed.find("virtualize") == std::string::npos,
"ON does not claim virtualize ran");
check(std::filesystem::exists(on_out, ec), "ON wrote output");
const std::filesystem::path off_out = dir / "off.exe";
const std::filesystem::path off_status = dir / "off.status";
const int off_code = harness::run_process(
off, {in.string(), off_out.string(), off_status.string()});
check(off_code == v02::kExitRefused, "OFF driver exits refused code");
const harness::Status off_s = harness::parse_status(off_status);
check(off_s.mode == 0, "OFF status reports mode 0");
check(off_s.state == "REFUSED", "OFF status state REFUSED");
check(off_s.executed.empty(), "OFF claims no executed stage");
check(harness::contains(off_s.unavailable, "protect"),
"OFF marks protect unavailable");
check(harness::contains(off_s.unavailable, "virtualize"),
"OFF marks virtualize unavailable");
check(harness::contains(off_s.diagnostic,
"VMP_BUILD_RECONSTRUCTED_TARGETS=OFF"),
"OFF diagnostic names disabled option");
check(!std::filesystem::exists(off_out, ec), "OFF wrote no output");
check(off_s.state != "OK", "OFF does not report success");
std::filesystem::remove_all(dir, ec);
std::printf("r001 flag contract: %d checks, %d failures\n", checks, failures);
return failures == 0 ? 0 : 1;
}
