#include "console_app.hpp"
#include <iostream>
#include <string>
#include <vector>
int main(int argc, char** argv) {
    std::vector<std::string> args;
    for (int i = 0; i < argc; ++i) args.emplace_back(argv[i]);
    vmp::con::StreamSink sink(std::cout);
    vmp::con::ConsoleApplication app(args, sink);
    return app.run();
}
