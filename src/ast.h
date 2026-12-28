#pragma once
#include <memory>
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
