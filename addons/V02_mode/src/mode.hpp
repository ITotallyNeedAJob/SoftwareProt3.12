#ifndef V02_MODE_HPP
#define V02_MODE_HPP
#ifndef V02_RECONSTRUCTED_MODE
#define V02_RECONSTRUCTED_MODE 1
#endif
namespace v02 {
constexpr int kMode = V02_RECONSTRUCTED_MODE;
constexpr int kExitOk = 0;
constexpr int kExitError = 2;
constexpr int kExitRefused = 3;
}
#endif
