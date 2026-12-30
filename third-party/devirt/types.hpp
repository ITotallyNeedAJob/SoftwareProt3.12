#pragma once
#include <cstdint>
#include "devirt/vm_context_full.hpp"
namespace devirt {
struct X86Context : vmctx::FullVmContext {};
enum class HostInputClass : std::uint8_t {
    NativeExe = 0,
    ManagedExe = 1,
    DriverSys = 2,
    BundlePath = 3,
};
inline constexpr std::uint8_t kHostInputClassCount = 4u;
struct HostImport {
    const char* module;
    const char* symbol;
    std::uint32_t originalFirstThunk;
    std::uint32_t firstThunk;
    std::uint32_t apiCount;
    std::uint16_t ordinal{0};
};
}
