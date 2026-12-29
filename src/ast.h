#pragma once
#include <memory>
#include <vector>
#include "token.h"

// Every expression in the tree is an Expr
struct Expr {
    virtual ~Expr() = default;
};
using ExprPtr = std::unique_ptr<Expr>;

// A single value: 5, "hello", sahi, galat, khali
struct Literal : Expr {
    Token value;
    explicit Literal(Token v) : value(v) {}
};

// One operator, one operand: -x, !x
struct Unary : Expr {
    Token op;
    ExprPtr right;
    Unary(Token o, ExprPtr r) : op(o), right(std::move(r)) {}
};

// Two operands: a + b, a < b, a aur b
struct Binary : Expr {
    ExprPtr left;
    Token op;
    ExprPtr right;
    Binary(ExprPtr l, Token o, ExprPtr r)
        : left(std::move(l)), op(o), right(std::move(r)) {}
};

// Brackets: (a + b)
struct Grouping : Expr {
    ExprPtr inner;
    explicit Grouping(ExprPtr e) : inner(std::move(e)) {}
};

// A variable's name used inside an expression
struct Variable : Expr {
    Token name;
    explicit Variable(Token n) : name(n) {}
};

// Statements: each one is an instruction
struct Stmt {
    virtual ~Stmt() = default;
};
using StmtPtr = std::unique_ptr<Stmt>;

struct PrintStmt : Stmt {      // likho value;
    ExprPtr value;
};
struct VarStmt : Stmt {        // rakho name = value;
    Token name;
    ExprPtr value;             // empty means khali
};
struct AssignStmt : Stmt {     // name = value;
    Token name;
    ExprPtr value;
};
struct BlockStmt : Stmt {      // { ... }
    std::vector<StmtPtr> body;
};

struct IfStmt : Stmt {         // agar (...) ... nahito ...
    Token keyword;
    ExprPtr condition;
    StmtPtr thenBranch;
    StmtPtr elseBranch;        // empty if there is no nahito
};
struct WhileStmt : Stmt {      // jabtak (...) ...
    Token keyword;
    ExprPtr condition;
    StmtPtr body;
};

struct ForStmt : Stmt {        // har (init; condition; increment) { ... }
    Token keyword;
    StmtPtr init;              // any of these three may be empty
    ExprPtr condition;
    StmtPtr increment;
    StmtPtr body;
};
struct BreakStmt : Stmt {};    // bas;
struct ContinueStmt : Stmt {}; // agla;

// Built-in functions: lo() and sankhya(x)
struct Call : Expr {
    Token name;
    ExprPtr argument;          // empty for lo()
};
