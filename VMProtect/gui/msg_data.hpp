#ifndef MSG_DATA_HPP
#define MSG_DATA_HPP
#include <cstddef>
namespace fmsg {
struct Row { const char* key; const char* value[5]; };
extern const Row rows[285];
extern const char* const langCodes[5];
extern const char* const langNames[5];
}
#endif
