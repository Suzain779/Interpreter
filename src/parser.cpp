#include "parser.h"
#include <initializer_list>
#include <stdexcept>
#include <string>

namespace {

using T = TokenType;

class Parser {
    const std::vector<Token>& tokens;
    size_t pos = 0;

    bool match(std::initializer_list<T> types) {
        for (T t : types) {
            if (tokens[pos].type == t) {
                pos++;
                return true;
            }
        }
        return false;
    }

    Token previous() const { return tokens[pos - 1]; }

    std::runtime_error error(const std::string& message) const {
        return std::runtime_error("[line " + std::to_string(tokens[pos].line) +
                                  "] Error: " + message);
    }

    // One level of left-to-right operators, such as + and -
    ExprPtr binary(ExprPtr (Parser::*next)(), std::initializer_list<T> ops) {
        ExprPtr left = (this->*next)();
        while (match(ops)) {
            Token op = previous();
            ExprPtr right = (this->*next)();
            left = std::make_unique<Binary>(std::move(left), op, std::move(right));
        }
        return left;
    }

    // Weakest operator first, strongest last
    ExprPtr orExpr() { return binary(&Parser::andExpr, {T::Or}); }
    ExprPtr andExpr() { return binary(&Parser::equality, {T::And}); }
    ExprPtr equality() { return binary(&Parser::comparison, {T::EqualEqual, T::BangEqual}); }
    ExprPtr comparison() {
        return binary(&Parser::term, {T::Less, T::LessEqual, T::Greater, T::GreaterEqual});
    }
    ExprPtr term() { return binary(&Parser::factor, {T::Plus, T::Minus}); }
    ExprPtr factor() { return binary(&Parser::unary, {T::Star, T::Slash, T::Percent}); }

    ExprPtr unary() {
        if (match({T::Bang, T::Minus})) {
            Token op = previous();
            return std::make_unique<Unary>(op, unary());
        }
        return primary();
    }

    ExprPtr primary() {
        if (match({T::Number, T::String, T::True, T::False, T::Null}))
            return std::make_unique<Literal>(previous());
        if (match({T::LeftParen})) {
            ExprPtr inner = orExpr();
            if (!match({T::RightParen})) throw error("expected ')'");
            return std::make_unique<Grouping>(std::move(inner));
        }
        throw error("expected a value");
    }

public:
    explicit Parser(const std::vector<Token>& t) : tokens(t) {}

    ExprPtr run() {
        ExprPtr result = orExpr();
        if (tokens[pos].type != T::End) throw error("unexpected '" + tokens[pos].text + "'");
        return result;
    }
};

}  // namespace

ExprPtr parse(const std::vector<Token>& tokens) {
    return Parser(tokens).run();
}
