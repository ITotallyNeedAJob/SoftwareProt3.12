#ifndef S41_EXT_HPP
#define S41_EXT_HPP
#include "license_common.hpp"
#include <optional>
#include <string>
#include <string_view>
#include <vector>
namespace s41 {
struct LicenseEntryExt {
    vmp312::LicenseEntry base;
    std::string comments;
};
struct ConfigExt {
    vmp312::LicenseManagerConfig base;
    std::string activationServer;
    std::string licenseDataFileName;
    std::string hwid;
    std::vector<LicenseEntryExt> entries;
};
std::optional<std::string> attrOf(std::string_view tag, std::string_view name);
ConfigExt parseExt(std::string_view xml);
std::string makeProductParams(const vmp312::ProductInfo& product);
std::optional<vmp312::ProductInfo> parseProductParams(std::string_view text);
}
#endif
