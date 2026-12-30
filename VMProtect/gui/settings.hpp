#ifndef GSET_SETTINGS_HPP
#define GSET_SETTINGS_HPP
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>
#include "project_config.hpp"
namespace gset {
struct Descriptor {
    std::string key;
    std::string label;
    std::string category;
    std::string def;
    std::string kind;
};
const std::vector<Descriptor>& descriptors();
const Descriptor* descriptor(const std::string& key);
const std::vector<std::string>& cliKeys();
const char* configFileName();
const char* cliFileName();
class Settings {
public:
    Settings();
    void reset();
    bool load(const std::string& path, std::string& error);
    bool save(const std::string& path, std::string& error) const;
    bool saveCli(const std::string& path, std::string& error) const;
    std::string get(const std::string& key) const;
    bool getBool(const std::string& key) const;
    std::uint32_t getU32(const std::string& key) const;
    int getInt(const std::string& key) const;
    void set(const std::string& key, const std::string& value);
    void setBool(const std::string& key, bool value);
    void setU32(const std::string& key, std::uint32_t value);
    void setInt(const std::string& key, int value);
    std::size_t size() const noexcept { return values_.size(); }
    bool changed() const noexcept { return changed_; }
    void clearChanged() noexcept { changed_ = false; }
    std::uint32_t protectionMask() const;
    std::uint32_t profileMask(const std::string& profile) const;
    std::string profile() const;
    void setProfile(const std::string& profile);
    bool isDark() const;
    void setDark(bool value);
    std::string themeName() const;
    bool setThemeName(const std::string& name);
    void applyTo(vmpcfg::Project& project) const;
    std::vector<std::string> stageFlags() const;
    std::vector<std::string> recentFiles() const;
    void addRecentFile(const std::string& path);
private:
    std::map<std::string, std::string> values_;
    bool changed_ = false;
};
std::string protectionProfileName(std::uint32_t mask);
}
#endif
