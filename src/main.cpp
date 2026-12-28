#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include "lexer.h"
#include "parser.h"

// Shows the tree with brackets, for testing
std::string show(const Expr* e) {
    if (auto l = dynamic_cast<const Literal*>(e)) return l->value.text;
    if (auto g = dynamic_cast<const Grouping*>(e)) return show(g->inner.get());
    if (auto u = dynamic_cast<const Unary*>(e))
        return "(" + u->op.text + " " + show(u->right.get()) + ")";
    auto b = dynamic_cast<const Binary*>(e);
    return "(" + b->op.text + " " + show(b->left.get()) + " " + show(b->right.get()) + ")";
}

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
        std::cout << show(parse(tokenize(buffer.str())).get()) << "\n";
    } catch (const std::runtime_error& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
    return 0;
}
