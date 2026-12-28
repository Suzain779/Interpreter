#pragma once
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <variant>
#include "token.h"

// khali, number, string, sahi/galat
using Value = std::variant<std::monostate, double, std::string, bool>;

// Stores the variables of one scope
class Environment {
    std::unordered_map<std::string, Value> values;
    Environment* parent;  // the outer scope

    // Looks here first, then in outer scopes
    Value& find(const Token& name) {
        auto it = values.find(name.text);
        if (it != values.end()) return it->second;
        if (parent) return parent->find(name);
        throw std::runtime_error("[line " + std::to_string(name.line) +
                                 "] Error: undeclared variable '" + name.text + "'");
    }

public:
    explicit Environment(Environment* outer = nullptr) : parent(outer) {}

    void define(const Token& name, const Value& v) {
        if (!values.emplace(name.text, v).second)
            throw std::runtime_error("[line " + std::to_string(name.line) +
                                     "] Error: '" + name.text + "' already declared");
    }
    void assign(const Token& name, const Value& v) { find(name) = v; }
    Value get(const Token& name) { return find(name); }
};
