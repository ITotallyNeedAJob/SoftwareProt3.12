#include <string>
#pragma once
#include "handlers/contexts/devirt_context_forwarder.hpp"
#include <cstdint>
namespace w211 {
struct F14Result {
    std::uint32_t decoded;
    std::uint32_t key_loaded;
    std::uint32_t key_updated;
    std::uint32_t store_address;
    std::uint32_t dispatch_target;
    std::uint32_t ebx_updated;
    std::uint32_t eflags_final;
    bool          ok;
};
F14Result handler_f14_decode(devirt::vmctx::FullVmContext& ctx);
bool seed_from_w1c_capture(devirt::vmctx::FullVmContext& ctx,
                           std::uint32_t capture_index,
                           const std::string& capture_dir,
                           std::string* error = nullptr);
namespace constants {
    extern const std::uint32_t kDumpBase;
    extern const std::uint32_t kCaptureBase;
    extern const std::uint32_t kEbxMaskImmDump;
    extern const std::uint32_t kEbxMaskImmExec;
    extern const std::uint32_t kEax1;
    extern const std::uint32_t kEax2;
    extern const std::uint32_t kEdxNot;
    extern const std::uint32_t kEcXConst;
    extern const std::uint32_t kXorMask;
    extern const std::uint32_t kOperandOffset;
    extern const std::uint32_t kEbpAdvance;
    extern const std::uint32_t kEdiAdvance;
    extern const std::uint32_t kStoreDelta;
    extern const std::uint32_t kTailCf;
}
}
