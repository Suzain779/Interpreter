#pragma once
#include <string>
#include <variant>
#include "ast.h"
#include "environment.h"

// Throws std::runtime_error if something is wrong
Value evaluate(const Expr* e, Environment& env);
void execute(const Stmt* s, Environment& env);
std::string toText(const Value& v);
