#pragma once
#include <cstdint>
namespace s09 {
struct Carrier { const char* name; std::uint32_t rva; std::uint32_t cipher; std::uint32_t key; std::uint32_t key_len; std::uint32_t plain_len; const char* sha256; };
inline constexpr std::uint32_t kKeystreamBytes = 0x02d04120u;
inline constexpr std::uint32_t kStreamCount = 5u;
inline constexpr Carrier kCarriers[5] = {{".text", 0x1000u, 0x313ecau, 0x0u, 0xa35d11u, 0xa35e00u, "6a75d44969889183553ba54d0a600f212b199b658c7b4bbd0a61fd8a0c03c626"},
{".rdata", 0xa37000u, 0x71dd1bu, 0xa35d11u, 0x13c9cf8u, 0x13c9e00u, "052c3d931fb47733a2144770baeb438f116fbf1bf08e2f050d179cba1131f340"},
{".data", 0x1e01000u, 0x26a075bu, 0x1dffa09u, 0x2839cu, 0x1a200u, "7ab183a4082228a75edfbc0a73d9600d6913c3717e9e2dffe76c6de6fbf8d050"},
{".qtmetad", 0x1e2a000u, 0x265a993u, 0x1e27da5u, 0x110u, 0x200u, "b99fa4213f3055b83ac23e2c2d5c375718a480c7b78e7d6f5b28ee3fc3d693a2"},
{".S#;", 0x1e2c000u, 0x1807749u, 0x1e27eb5u, 0xedc26bu, 0xedc400u, "ec7766a891299912f5e119bac0ff76e849262db8a7982b90ae656338e51f9901"}};
inline constexpr unsigned char kLzmaProps[5] = {0x5du, 0x00u, 0x00u, 0x80u, 0x00u};
inline constexpr std::uint32_t kSeedBytes = 25u;
inline constexpr std::uint32_t kFixupAddend = 0x003c0000u;
}
