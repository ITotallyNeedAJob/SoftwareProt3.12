#ifndef FMODEL_UI_MODEL_HPP
#define FMODEL_UI_MODEL_HPP
#include <string>
#include <vector>
namespace fmodel {
struct Menu {
    std::string title;
    std::vector<std::string> items;
};
struct Opt {
    std::string id;
    std::string name;
    std::string def;
    std::string evidence;
};
std::vector<Menu> menus();
std::vector<Opt> options();
std::string windowClass();
std::string windowTitle();
std::string welcomeTitle();
std::string recentTitle();
std::string quickTitle();
std::string quickOpen();
std::string quickExamples();
std::string quickHelp();
std::string functionsTitle();
std::string licensesTitle();
std::string filesTitle();
std::string scriptTitle();
std::string optionsTitle();
std::string logTitle();
std::string addFunctionTitle();
std::string message(int id, int lang);
}
#endif
