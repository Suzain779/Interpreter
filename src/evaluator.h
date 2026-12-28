#pragma once
#include <string>
#include <variant>
#include "ast.h"
#include "environment.h"

// Throws std::runtime_error if something is wrong
Value evaluate(const Expr* e, Environment& env);
// What a statement asks the loop around it to do
enum class Signal { Normal, Break, Continue };

Signal execute(const Stmt* s, Environment& env);
std::string toText(const Value& v);
