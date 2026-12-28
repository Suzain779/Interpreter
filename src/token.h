#pragma once
#include <string>

enum class TokenType {
    LeftParen, RightParen, LeftBrace, RightBrace, Semicolon,
    Plus, Minus, Star, Slash, Percent,
    Bang, BangEqual, Equal, EqualEqual,
    Less, LessEqual, Greater, GreaterEqual,
    Identifier, Number, String,
    Let, Print, If, Else, While, True, False, And, Or,
    Null, For, Break, Continue,
    Error, End
};

struct Token {
    TokenType type;
    std::string text;
    int line;
};
