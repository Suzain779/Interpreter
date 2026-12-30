#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include "evaluator.h"
#include "lexer.h"
#include "parser.h"

// Runs a piece of code. Returns false if there was an error.
bool run(const std::string& code, Environment& env) {
    try {
        for (const auto& statement : parse(tokenize(code)))
            execute(statement.get(), env);
        return true;
    } catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return false;
    }
}

// How many { are still waiting for a }
int openBraces(const std::string& code) {
    int count = 0;
    for (const Token& t : tokenize(code)) {
        if (t.type == TokenType::LeftBrace) count++;
        if (t.type == TokenType::RightBrace) count--;
    }
    return count;
}

void repl() {
    Environment globals;  // variables stay between lines
    std::string code, line;
    std::cout << "Type 'bahar' to exit." << std::endl;

    while (true) {
        std::cout << (code.empty() ? "> " : "... ") << std::flush;
        if (!std::getline(std::cin, line)) break;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "bahar") break;

        code += line + "\n";
        if (openBraces(code) > 0) continue;  // block not finished yet
        run(code, globals);
        code.clear();
    }
}

int main(int argc, char** argv) {
    if (argc == 1) {
        repl();
        return 0;
    }
    if (argc != 2) {
        std::cerr << "Usage: interpreter [file]\n";
        return 1;
    }
    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << "Cannot open " << argv[1] << "\n";
        return 1;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();

    Environment globals;
    return run(buffer.str(), globals) ? 0 : 1;
}
