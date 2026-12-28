#pragma once
#include <vector>
#include "ast.h"

// Throws std::runtime_error if the code is wrong
ExprPtr parse(const std::vector<Token>& tokens);
