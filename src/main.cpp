#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include "evaluator.h"
#include "lexer.h"
#include "parser.h"

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: interpreter <file>\n";
        return 1;
    }
    std::ifstream file(argv[1]);
    if (!file) {
        std::cerr << "Cannot open " << argv[1] << "\n";
        return 1;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();

    try {
        Environment globals;
        for (const auto& statement : parse(tokenize(buffer.str())))
            execute(statement.get(), globals);
    } catch (const std::runtime_error& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
    return 0;
}
