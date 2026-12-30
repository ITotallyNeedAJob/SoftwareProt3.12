#include "compile_core.hpp"
#include <algorithm>
#include <fstream>
#include <iterator>
namespace fgui {
vmp::peprotect::Options optionsFromSettings(const gset::Settings& settings) {
    vmp::peprotect::Options options;
    options.mutation = settings.getBool("mutation");
    options.virtualize = settings.getBool("virtualize");
    options.pack = settings.getBool("pack");
    options.section_names = settings.getBool("section-names");
    options.seed = settings.getU32("seed");
    return options;
}
CompileOutcome compileBytes(const std::vector<std::uint8_t>& input, const vmp::peprotect::Options& options) {
    CompileOutcome result;
    result.inputSize = input.size();
    std::vector<std::uint8_t> image = input;
    std::vector<vmp::peprotect::StageReport> report;
    std::string error;
    if (!vmp::peprotect::protect_pe(image, options, report, &error)) {
        result.error = error.empty() ? std::string("protect_pe failed") : error;
        return result;
    }
    result.output = image;
    result.outputSize = image.size();
    result.transformed = image != input;
    result.ok = true;
    for (const auto& stage : report) {
        std::string line = stage.id;
        line += "|";
        line += stage.symbol;
        line += "|";
        line += stage.available ? "available" : "unavailable";
        line += "|";
        line += stage.ran ? "ran" : "skipped";
        if (!stage.reason.empty()) { line += "|"; line += stage.reason; }
        result.stageLines.push_back(line);
    }
    return result;
}
CompileOutcome compileFile(const std::string& inputPath, const std::string& outputPath, const vmp::peprotect::Options& options) {
    CompileOutcome result;
    if (inputPath.empty()) {
        result.error = "no input file";
        return result;
    }
    std::ifstream source(inputPath, std::ios::binary);
    if (!source) {
        result.error = "cannot open input: " + inputPath;
        return result;
    }
    const std::vector<std::uint8_t> input((std::istreambuf_iterator<char>(source)), std::istreambuf_iterator<char>());
    if (input.empty()) {
        result.error = "empty input file";
        return result;
    }
    result = compileBytes(input, options);
    if (!result.ok) return result;
    std::ofstream target(outputPath, std::ios::binary | std::ios::trunc);
    if (!target) {
        result.ok = false;
        result.error = "cannot create output: " + outputPath;
        return result;
    }
    target.write(reinterpret_cast<const char*>(result.output.data()), static_cast<std::streamsize>(result.output.size()));
    target.flush();
    if (!target) {
        result.ok = false;
        result.error = "cannot write output: " + outputPath;
    }
    return result;
}
std::string deriveOutputPath(const std::string& inputPath) {
    const std::size_t slash = inputPath.find_last_of("\\/");
    const std::string name = slash == std::string::npos ? inputPath : inputPath.substr(slash + 1u);
    const std::size_t dot = name.find_last_of('.');
    const std::string stem = dot == std::string::npos ? name : name.substr(0u, dot);
    const std::string out = stem + ".vmp.exe";
    return slash == std::string::npos ? out : inputPath.substr(0u, slash + 1u) + out;
}
}
