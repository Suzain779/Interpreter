#include "parser.h"
#include <initializer_list>
#include <stdexcept>
#include <string>

namespace {

using T = TokenType;

class Parser {
    const std::vector<Token>& tokens;
    size_t pos = 0;
    int loopDepth = 0;  // how many loops we are inside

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

    void expect(T type, const std::string& what) {
        if (!match({type})) throw error("expected " + what);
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
        if (match({T::Identifier})) {
            Token name = previous();
            bool builtin = name.text == "lo" || name.text == "sankhya";
            if (builtin && match({T::LeftParen})) {
                auto call = std::make_unique<Call>();
                call->name = name;
                if (name.text == "sankhya") call->argument = orExpr();
                expect(T::RightParen, "')'");
                return call;
            }
            return std::make_unique<Variable>(name);
        }
        if (match({T::LeftParen})) {
            ExprPtr inner = orExpr();
            if (!match({T::RightParen})) throw error("expected ')'");
            return std::make_unique<Grouping>(std::move(inner));
        }
        throw error("expected a value");
    }

public:
    explicit Parser(const std::vector<Token>& t) : tokens(t) {}

    // The ( ... ) after agar and jabtak
    ExprPtr condition() {
        expect(T::LeftParen, "'('");
        ExprPtr c = orExpr();
        expect(T::RightParen, "')'");
        return c;
    }

    // agar, nahito and jabtak must be followed by { } or another such statement
    StmtPtr block() {
        if (tokens[pos].type != T::LeftBrace) throw error("expected '{'");
        return statement();
    }

    StmtPtr loopBody() {
        loopDepth++;
        StmtPtr body = block();
        loopDepth--;
        return body;
    }

    // name = value   (without the ';')
    StmtPtr assignment() {
        auto s = std::make_unique<AssignStmt>();
        expect(T::Identifier, "a variable name");
        s->name = previous();
        expect(T::Equal, "'='");
        s->value = orExpr();
        return s;
    }

    StmtPtr forStatement() {
        auto s = std::make_unique<ForStmt>();
        s->keyword = previous();
        expect(T::LeftParen, "'('");

        if (!match({T::Semicolon})) {
            if (tokens[pos].type == T::Let) {
                s->init = statement();  // rakho reads its own ';'
            } else {
                s->init = assignment();
                expect(T::Semicolon, "';'");
            }
        }
        if (tokens[pos].type != T::Semicolon) s->condition = orExpr();
        expect(T::Semicolon, "';'");
        if (tokens[pos].type != T::RightParen) s->increment = assignment();
        expect(T::RightParen, "')'");

        s->body = loopBody();
        return s;
    }

    StmtPtr statement() {
        if (match({T::For})) return forStatement();
        if (match({T::Break, T::Continue})) {
            Token word = previous();
            if (loopDepth == 0) {
                pos--;  // so the error shows the right line
                throw error("'" + word.text + "' can only be used inside a loop");
            }
            expect(T::Semicolon, "';'");
            if (word.type == T::Break) return std::make_unique<BreakStmt>();
            return std::make_unique<ContinueStmt>();
        }
        if (match({T::If})) {
            auto s = std::make_unique<IfStmt>();
            s->keyword = previous();
            s->condition = condition();
            s->thenBranch = block();
            if (match({T::Else}))  // "nahito agar" makes a chain
                s->elseBranch = tokens[pos].type == T::If ? statement() : block();
            return s;
        }
        if (match({T::While})) {
            auto s = std::make_unique<WhileStmt>();
            s->keyword = previous();
            s->condition = condition();
            s->body = loopBody();
            return s;
        }
        if (match({T::Print})) {
            auto s = std::make_unique<PrintStmt>();
            s->value = orExpr();
            expect(T::Semicolon, "';'");
            return s;
        }
        if (match({T::Let})) {
            auto s = std::make_unique<VarStmt>();
            expect(T::Identifier, "a variable name");
            s->name = previous();
            if (match({T::Equal})) s->value = orExpr();
            expect(T::Semicolon, "';'");
            return s;
        }
        if (match({T::LeftBrace})) {
            auto s = std::make_unique<BlockStmt>();
            while (tokens[pos].type != T::RightBrace && tokens[pos].type != T::End)
                s->body.push_back(statement());
            expect(T::RightBrace, "'}'");
            return s;
        }
        if (match({T::Identifier})) {
            auto s = std::make_unique<AssignStmt>();
            s->name = previous();
            expect(T::Equal, "'='");
            s->value = orExpr();
            expect(T::Semicolon, "';'");
            return s;
        }
        throw error("expected a statement");
    }

    std::vector<StmtPtr> run() {
        std::vector<StmtPtr> program;
        while (tokens[pos].type != T::End) program.push_back(statement());
        return program;
    }
};

}  // namespace

std::vector<StmtPtr> parse(const std::vector<Token>& tokens) {
    for (const Token& t : tokens) {
        if (t.type == TokenType::Error)
            throw std::runtime_error("[line " + std::to_string(t.line) + "] Error: " + t.text);
    }
    return Parser(tokens).run();
}
