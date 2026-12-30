#pragma once
#include "pe_protect.hpp"
#include "settings.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
namespace fgui {
struct CompileOutcome {
    bool ok = false;
    bool transformed = false;
    std::string error;
    std::vector<std::string> stageLines;
    std::vector<std::uint8_t> output;
    std::size_t inputSize = 0u;
    std::size_t outputSize = 0u;
};
vmp::peprotect::Options optionsFromSettings(const gset::Settings& settings);
CompileOutcome compileBytes(const std::vector<std::uint8_t>& input, const vmp::peprotect::Options& options);
CompileOutcome compileFile(const std::string& inputPath, const std::string& outputPath, const vmp::peprotect::Options& options);
std::string deriveOutputPath(const std::string& inputPath);
}
