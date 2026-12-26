// Reuse the CLI's parser and JSON format without a process or stdout buffering.
#define main analyzerMain
#include "../main.cpp"
#undef main
#include <emscripten/bind.h>

std::string analyzeHand(std::string handText, std::string visibleText, bool lookahead) {
    std::vector<std::string> args = {"mahjong", "--patterns", "demo_patterns.txt",
                                     "--json", "--all", "--hand", handText};
    if (std::count(handText.begin(), handText.end(), ' ') == 12) args.push_back("--draws");
    if (!visibleText.empty()) {
        args.push_back("--visible");
        args.push_back(visibleText);
    }
    if (lookahead) args.push_back("--lookahead");
    std::vector<char*> argv;
    for (auto& arg : args) argv.push_back(arg.data());
    argv.push_back(nullptr);
    std::ostringstream output, errors;
    auto* out = std::cout.rdbuf(output.rdbuf());
    auto* err = std::cerr.rdbuf(errors.rdbuf());
    const int status = analyzerMain(static_cast<int>(args.size()), argv.data());
    std::cout.rdbuf(out);
    std::cerr.rdbuf(err);
    return status ? errors.str() : output.str();
}

EMSCRIPTEN_BINDINGS(mahjong) {
    emscripten::function("analyze", &analyzeHand);
}
