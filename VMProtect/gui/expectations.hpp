#ifndef EXPECTATIONS_HPP
#define EXPECTATIONS_HPP
#include <cstddef>
#include <cstdint>
namespace fexp {
struct MsgRow { const char* key; const char* value[5]; };
struct MsgId { std::uint32_t id; std::uint32_t rva; const char* name; };
struct OptRow { const char* id; const char* name; const char* category; const char* configKey; const char* def; const char* affected; const char* evidence; };
struct MenuExpect { const char* title; const char* const* items; std::size_t count; };
extern const MsgRow payloadMessages[285];
extern const MsgId messageIds[285];
extern const OptRow options[148];
extern const MenuExpect menus[7];
extern const char* const menuTitles[7];
extern const char* const identity[9];
extern const char* const identityEvidence[9];
extern const char* const optionDefaults[6];
extern const char* const optionDefaultEvidence[6];
extern const char* fixturePath;
extern const char* screenshotEvidence;
}
#endif
