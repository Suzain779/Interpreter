#include <fstream>
#include <iostream>
#include <sstream>
#include "lexer.h"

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

    bool failed = false;
    for (const Token& t : tokenize(buffer.str())) {
        if (t.type == TokenType::Error) failed = true;
        std::cout << "line " << t.line << "  type " << static_cast<int>(t.type)
                  << "  " << t.text << "\n";
    }
    return failed ? 1 : 0;
}
