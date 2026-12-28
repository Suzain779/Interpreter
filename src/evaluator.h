#pragma once
#include <string>
#include <variant>
#include "ast.h"

// khali, number, string, sahi/galat
using Value = std::variant<std::monostate, double, std::string, bool>;

// Throws std::runtime_error if something is wrong
Value evaluate(const Expr* e);
std::string toText(const Value& v);
