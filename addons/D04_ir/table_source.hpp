#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
namespace b01 {
class OpcodeTableSource {
public:
    static constexpr std::size_t kSelectorCount = 256u;
    bool load_table(const std::string& path, std::string* error = nullptr);
    bool loaded() const noexcept { return loaded_; }
    std::uint32_t base_rva() const noexcept { return base_rva_; }
    std::size_t size() const noexcept { return kSelectorCount; }
    std::uint32_t handler_rva(std::uint8_t selector) const noexcept {
        return handlers_[selector];
    }
    const std::string& source_path() const noexcept { return path_; }
    const std::string& format() const noexcept { return format_; }
private:
    bool parse_canonical(const std::string& document, std::string* error);
    bool parse_legacy(const std::string& document, std::string* error);
    bool commit(const std::string& format, std::string* error);
    std::array<std::uint32_t, kSelectorCount> handlers_{};
    std::array<bool, kSelectorCount> seen_{};
    std::uint32_t base_rva_ = 0u;
    std::string path_;
    std::string format_;
    bool loaded_ = false;
};
}
