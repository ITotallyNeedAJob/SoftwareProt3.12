#ifndef FVAL_HARNESS_HPP
#define FVAL_HARNESS_HPP
#include <cstddef>
#include <string>
#include <vector>
namespace fval {
struct Check {
    std::string id;
    std::string category;
    std::string expected;
    std::string actual;
    std::string evidence;
    bool ok = false;
};
struct Report {
    std::vector<Check> checks;
    std::size_t passed() const;
    std::size_t total() const;
    std::vector<Check> mismatches() const;
};
Report run(const std::string& slotDir);
std::string toText(const Report& report);
std::string toJson(const Report& report);
std::string flatten(const std::string& s);
}
#endif
