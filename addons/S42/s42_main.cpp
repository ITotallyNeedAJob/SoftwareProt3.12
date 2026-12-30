#include "harness.hpp"
#include "s42_extra.hpp"
#include <cstdio>
#include <fstream>
#include <string>
int main(int argc, char** argv) {
    const std::string slot = argc > 1 ? argv[1] : "s42_slot";
    fval::Report r = fval::run(slot);
    s42::append(r);
    const std::size_t passed = r.passed();
    const std::size_t total = r.total();
    const std::size_t mismatches = r.mismatches().size();
    std::printf("S42 FIDELITY SCORE %zu/%zu MISMATCHES %zu\n", passed, total, mismatches);
    std::ofstream out(slot + "/measurement.txt", std::ios::binary | std::ios::trunc);
    out << fval::toText(r);
    return mismatches == 0 ? 0 : 1;
}
