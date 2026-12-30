#ifndef WIN32_GUI_HPP
#define WIN32_GUI_HPP
#include <string>
namespace fgui {
int run(int argc, char** argv);
std::wstring uToW(const std::string& s);
std::string wToU(const std::wstring& w);
}
#endif
