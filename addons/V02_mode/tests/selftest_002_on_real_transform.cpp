#include "harness.hpp"
#include "mode.hpp"
#include "reconstruct.hpp"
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
}
int main() {
const std::string on = V02_DRIVER_ON;
check(!on.empty(), "ON driver target defined");
if (on.empty()) return 1;
std::error_code ec;
const std::filesystem::path dir =
std::filesystem::temp_directory_path() / "v02_on_transform";
std::filesystem::remove_all(dir, ec);
std::filesystem::create_directories(dir, ec);
const std::vector<std::uint8_t> source = harness::make_pe();
const std::filesystem::path in = dir / "in.exe";
check(harness::write_all(in, source), "wrote PE input");
const std::filesystem::path out1 = dir / "out1.exe";
const std::filesystem::path status1 = dir / "one.status";
check(harness::run_process(on, {in.string(), out1.string(),
status1.string()}) == v02::kExitOk, "first ON run exited zero");
const harness::Status s1 = harness::parse_status(status1);
check(s1.state == "OK", "first run status OK");
check(s1.executed == "validate,protect", "first run executed both stages");
const std::filesystem::path out2 = dir / "out2.exe";
const std::filesystem::path status2 = dir / "two.status";
check(harness::run_process(on, {in.string(), out2.string(),
status2.string()}) == v02::kExitOk, "second ON run exited zero");
const std::vector<std::uint8_t> one = harness::read_all(out1);
const std::vector<std::uint8_t> two = harness::read_all(out2);
check(!one.empty(), "output non-empty");
check(one.size() == source.size() + 0x200u, "output grew by one raw block");
check(one != source, "output bytes differ from input");
check(one == two, "output deterministic across runs");
check(harness::read_all(in) == source, "input file unchanged");
v02::PeInfo before{};
std::string parse_err;
check(v02::parse_pe(source, &before, nullptr), "input parses as PE");
check(before.section_count == 1u, "input has one section");
v02::PeInfo after{};
check(v02::parse_pe(one, &after, &parse_err), "output parses as PE");
check(parse_err.empty(), "output parse diagnostic empty");
check(after.section_count == 2u, "output has two sections");
check(after.header_end == before.header_end + 40u, "header grew by one entry");
const std::size_t added = static_cast<std::size_t>(after.section_off) + 40u;
check(one[added] == '.' && one[added + 1u] == 'v' &&
one[added + 2u] == 'm' && one[added + 3u] == 'p',
"added section carries real name");
check(one[added + 4u] == 0u && one[added + 5u] == 0u,
"added section name terminated");
check(one[added + 36u] == 0x40u && one[added + 39u] == 0x40u,
"added section characteristics set");
const std::size_t raw_at = 0x400u;
check(one[raw_at] == 0xa5u && one[raw_at + 1u] == 0xcau,
"added section raw bytes transformed");
std::filesystem::remove_all(dir, ec);
std::printf("r002 real transform: %d checks, %d failures\n", checks, failures);
return failures == 0 ? 0 : 1;
}
