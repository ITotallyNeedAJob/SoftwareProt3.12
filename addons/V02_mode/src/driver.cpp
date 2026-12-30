#include "mode.hpp"
#include "reconstruct.hpp"
#include <cstdio>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
int main(int argc, char** argv) {
if (argc != 4) {
std::fprintf(stderr, "usage: <input> <output> <status>\n");
return v02::kExitError;
}
const std::string in_path = argv[1];
const std::string out_path = argv[2];
const std::string status_path = argv[3];
std::vector<std::uint8_t> image;
v02::Status status{};
if (v02::kMode == 1) {
std::ifstream in(in_path, std::ios::binary);
if (!in) {
status.exit_code = v02::kExitError;
status.mode = 1;
status.state = "ERROR";
status.executed = "";
status.unavailable = "protect,virtualize";
status.diagnostic = "input read failed";
} else {
image.assign(std::istreambuf_iterator<char>(in),
std::istreambuf_iterator<char>());
status = v02::execute(v02::kMode, image, out_path, true, nullptr);
}
} else {
status = v02::execute(v02::kMode, image, out_path, false, nullptr);
}
if (!v02::write_status(status_path, status)) return v02::kExitError;
return status.exit_code;
}
