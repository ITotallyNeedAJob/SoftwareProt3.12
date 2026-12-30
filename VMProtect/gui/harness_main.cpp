#include "harness.hpp"
#include <fstream>
#include <iostream>
int main(int argc, char** argv) {
    std::string slot = argc > 1 ? argv[1] : ".";
    fval::Report report = fval::run(slot);
    std::string txt = fval::toText(report);
    std::string js = fval::toJson(report);
    std::ofstream((slot + "/measurement.txt").c_str(), std::ios::binary) << txt;
    std::ofstream((slot + "/score.json").c_str(), std::ios::binary) << js;
    std::cout << "SCORE " << report.passed() << "/" << report.total() << "\n";
    std::cout << "MISMATCHES " << report.mismatches().size() << "\n";
    return report.passed() == report.total() ? 0 : 1;
}
