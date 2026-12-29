#include "evaluator.h"
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {

std::runtime_error error(const Token& at, const std::string& message) {
    return std::runtime_error("[line " + std::to_string(at.line) + "] Error: " + message);
}

double number(const Value& v, const Token& op) {
    if (auto n = std::get_if<double>(&v)) return *n;
    throw error(op, "'" + op.text + "' needs numbers");
}

bool boolean(const Value& v, const Token& op) {
    if (auto b = std::get_if<bool>(&v)) return *b;
    throw error(op, "'" + op.text + "' needs sahi or galat");
}

Value literal(const Token& t) {
    switch (t.type) {
        case TokenType::Number: return std::stod(t.text);
        case TokenType::String: return t.text;
        case TokenType::True:   return true;
        case TokenType::False:  return false;
        default:                return std::monostate{};
    }
}

// lo() reads a line, sankhya(x) turns text into a number
Value call(const Call* c, Environment& env) {
    if (c->name.text == "lo") {
        std::string line;
        if (!std::getline(std::cin, line)) throw error(c->name, "no input to read");
        if (!line.empty() && line.back() == '\r') line.pop_back();  // Windows
        return line;
    }

    Value v = evaluate(c->argument.get(), env);
    if (std::holds_alternative<double>(v)) return v;
    if (auto text = std::get_if<std::string>(&v)) {
        try {
            size_t used = 0;
            double n = std::stod(*text, &used);
            if (used == text->size()) return n;
        } catch (const std::logic_error&) {
            // not a number: report it below
        }
        throw error(c->name, "'" + *text + "' is not a number");
    }
    throw error(c->name, "sankhya needs text or a number");
}

Value binary(const Binary* b, Environment& env) {
    const Token& op = b->op;
    Value left = evaluate(b->left.get(), env);

    // aur / ya skip the right side if the answer is already known
    if (op.type == TokenType::And)
        return boolean(left, op) && boolean(evaluate(b->right.get(), env), op);
    if (op.type == TokenType::Or)
        return boolean(left, op) || boolean(evaluate(b->right.get(), env), op);

    Value right = evaluate(b->right.get(), env);

    if (op.type == TokenType::EqualEqual) return left == right;
    if (op.type == TokenType::BangEqual) return left != right;

    if (op.type == TokenType::Plus) {
        auto a = std::get_if<std::string>(&left);
        auto c = std::get_if<std::string>(&right);
        if (a && c) return *a + *c;
        if (a || c) throw error(op, "cannot add text and a non-text value");
    }

    double x = number(left, op);
    double y = number(right, op);
    if ((op.type == TokenType::Slash || op.type == TokenType::Percent) && y == 0)
        throw error(op, "cannot divide by zero");

    switch (op.type) {
        case TokenType::Plus:         return x + y;
        case TokenType::Minus:        return x - y;
        case TokenType::Star:         return x * y;
        case TokenType::Slash:        return x / y;
        case TokenType::Percent:      return std::fmod(x, y);
        case TokenType::Less:         return x < y;
        case TokenType::LessEqual:    return x <= y;
        case TokenType::Greater:      return x > y;
        case TokenType::GreaterEqual: return x >= y;
        default: throw error(op, "unknown operator");
    }
}

bool isTrue(const Expr* e, const Token& keyword, Environment& env) {
    return boolean(evaluate(e, env), keyword);
}

}  // namespace

Value evaluate(const Expr* e, Environment& env) {
    if (auto v = dynamic_cast<const Variable*>(e)) return env.get(v->name);
    if (auto c = dynamic_cast<const Call*>(e)) return call(c, env);
    if (auto l = dynamic_cast<const Literal*>(e)) return literal(l->value);
    if (auto g = dynamic_cast<const Grouping*>(e)) return evaluate(g->inner.get(), env);
    if (auto u = dynamic_cast<const Unary*>(e)) {
        Value right = evaluate(u->right.get(), env);
        if (u->op.type == TokenType::Bang) return !boolean(right, u->op);
        return -number(right, u->op);
    }
    return binary(static_cast<const Binary*>(e), env);
}

Signal execute(const Stmt* s, Environment& env) {
    if (auto p = dynamic_cast<const PrintStmt*>(s)) {
        std::cout << toText(evaluate(p->value.get(), env)) << std::endl;
    } else if (auto d = dynamic_cast<const VarStmt*>(s)) {
        Value value;  // starts as khali
        if (d->value) value = evaluate(d->value.get(), env);
        env.define(d->name, value);
    } else if (auto a = dynamic_cast<const AssignStmt*>(s)) {
        env.assign(a->name, evaluate(a->value.get(), env));
    } else if (auto block = dynamic_cast<const BlockStmt*>(s)) {
        Environment inner(&env);  // new scope, gone after the block
        for (const auto& child : block->body) {
            Signal signal = execute(child.get(), inner);
            if (signal != Signal::Normal) return signal;  // skip the rest
        }
    } else if (auto i = dynamic_cast<const IfStmt*>(s)) {
        if (isTrue(i->condition.get(), i->keyword, env))
            return execute(i->thenBranch.get(), env);
        if (i->elseBranch)
            return execute(i->elseBranch.get(), env);
    } else if (auto w = dynamic_cast<const WhileStmt*>(s)) {
        while (isTrue(w->condition.get(), w->keyword, env))
            if (execute(w->body.get(), env) == Signal::Break) break;
    } else if (auto f = dynamic_cast<const ForStmt*>(s)) {
        Environment loop(&env);  // holds the loop variable
        if (f->init) execute(f->init.get(), loop);
        while (!f->condition || isTrue(f->condition.get(), f->keyword, loop)) {
            if (execute(f->body.get(), loop) == Signal::Break) break;
            // runs after agla too
            if (f->increment) execute(f->increment.get(), loop);
        }
    } else if (dynamic_cast<const BreakStmt*>(s)) {
        return Signal::Break;
    } else if (dynamic_cast<const ContinueStmt*>(s)) {
        return Signal::Continue;
    }
    return Signal::Normal;
}

std::string toText(const Value& v) {
    if (auto b = std::get_if<bool>(&v)) return *b ? "sahi" : "galat";
    if (auto s = std::get_if<std::string>(&v)) return *s;
    if (auto n = std::get_if<double>(&v)) {
        std::ostringstream out;
        out.precision(15);
        out << *n;
        return out.str();
    }
    return "khali";
}
