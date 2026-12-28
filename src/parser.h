#pragma once
#include <vector>
#include "ast.h"

// Throws std::runtime_error if the code is wrong
std::vector<StmtPtr> parse(const std::vector<Token>& tokens);
