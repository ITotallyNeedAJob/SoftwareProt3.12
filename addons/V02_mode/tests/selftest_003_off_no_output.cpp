#include "harness.hpp"
#include "mode.hpp"
#include <cstdio>
#include <filesystem>
#include <string>
#include <vector>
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
const std::string off = V02_DRIVER_OFF;
check(!off.empty(), "OFF driver target defined");
if (off.empty()) return 1;
std::error_code ec;
const std::filesystem::path dir =
std::filesystem::temp_directory_path() / "v02_off_refusal";
std::filesystem::remove_all(dir, ec);
std::filesystem::create_directories(dir, ec);
const std::filesystem::path in = dir / "in.exe";
check(harness::write_all(in, harness::make_pe()), "wrote PE input");
const std::filesystem::path out1 = dir / "absent.exe";
const std::filesystem::path status1 = dir / "one.status";
const int code1 = harness::run_process(
off, {in.string(), out1.string(), status1.string()});
check(code1 == v02::kExitRefused, "OFF refused valid PE");
check(!std::filesystem::exists(out1, ec), "OFF created no output");
const harness::Status s1 = harness::parse_status(status1);
check(s1.state == "REFUSED", "OFF status REFUSED for valid PE");
check(s1.executed.empty(), "OFF executed list empty");
check(s1.unavailable == "protect,virtualize", "OFF unavailable list exact");
check(harness::contains(s1.diagnostic,
"VMP_BUILD_RECONSTRUCTED_TARGETS=OFF"), "OFF diagnostic is explicit");
const std::vector<std::uint8_t> sentinel(16u, 0x7eu);
const std::filesystem::path out2 = dir / "sentinel.exe";
check(harness::write_all(out2, sentinel), "wrote sentinel output");
const std::filesystem::path status2 = dir / "two.status";
const int code2 = harness::run_process(
off, {in.string(), out2.string(), status2.string()});
check(code2 == v02::kExitRefused, "OFF refused with existing output");
check(harness::read_all(out2) == sentinel, "OFF left existing output untouched");
const std::filesystem::path bad = dir / "text.bin";
const std::vector<std::uint8_t> text(
{'h', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd'});
check(harness::write_all(bad, text), "wrote non-PE input");
const std::filesystem::path out3 = dir / "text_out.exe";
const std::filesystem::path status3 = dir / "three.status";
const int code3 = harness::run_process(
off, {bad.string(), out3.string(), status3.string()});
check(code3 == v02::kExitRefused, "OFF refused non-PE input");
check(!std::filesystem::exists(out3, ec), "OFF created no output for non-PE");
const harness::Status s3 = harness::parse_status(status3);
check(s3.state == "REFUSED", "OFF status REFUSED for non-PE");
check(s3.diagnostic == s1.diagnostic, "OFF diagnostic deterministic");
check(s3.executed.empty(), "OFF executed list empty for non-PE");
std::filesystem::remove_all(dir, ec);
std::printf("r003 off refusal: %d checks, %d failures\n", checks, failures);
return failures == 0 ? 0 : 1;
}
