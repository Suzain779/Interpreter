#include "lexer.h"
#include <cctype>
#include <unordered_map>

std::vector<Token> tokenize(const std::string& s) {
    static const std::unordered_map<std::string, TokenType> keywords = {
        {"rakho", TokenType::Let}, {"likho", TokenType::Print},
        {"agar", TokenType::If}, {"nahito", TokenType::Else},
        {"jabtak", TokenType::While}, {"har", TokenType::For},
        {"bas", TokenType::Break}, {"agla", TokenType::Continue},
        {"sahi", TokenType::True}, {"galat", TokenType::False},
        {"khali", TokenType::Null}, {"aur", TokenType::And},
        {"ya", TokenType::Or}};
    static const std::string singles = "(){};+-*/%";
    static const TokenType singleTypes[] = {
        TokenType::LeftParen, TokenType::RightParen, TokenType::LeftBrace,
        TokenType::RightBrace, TokenType::Semicolon, TokenType::Plus,
        TokenType::Minus, TokenType::Star, TokenType::Slash, TokenType::Percent};

    std::vector<Token> out;
    size_t i = 0;
    int line = 1;
    auto isDigit = [&](size_t p) { return p < s.size() && std::isdigit((unsigned char)s[p]); };
    auto isWord = [&](size_t p) {
        return p < s.size() && (std::isalnum((unsigned char)s[p]) || s[p] == '_');
    };

    while (i < s.size()) {
        char c = s[i];
        size_t start = i;
        if (c == '\n') { line++; i++; }
        else if (std::isspace((unsigned char)c)) { i++; }
        else if (s.compare(i, 2, "//") == 0) {
            while (i < s.size() && s[i] != '\n') i++;
        }
        else if (isDigit(i)) {
            while (isDigit(i)) i++;
            if (i < s.size() && s[i] == '.' && isDigit(i + 1)) {
                i++;
                while (isDigit(i)) i++;
            }
            out.push_back({TokenType::Number, s.substr(start, i - start), line});
        }
        else if (isWord(i)) {
            while (isWord(i)) i++;
            std::string word = s.substr(start, i - start);
            auto k = keywords.find(word);
            out.push_back({k != keywords.end() ? k->second : TokenType::Identifier, word, line});
        }
        else if (c == '"') {
            int startLine = line;
            i++;
            while (i < s.size() && s[i] != '"') {
                if (s[i] == '\n') line++;
                i++;
            }
            if (i >= s.size()) {
                out.push_back({TokenType::Error, "Unterminated string", startLine});
            } else {
                i++;
                out.push_back({TokenType::String, s.substr(start + 1, i - start - 2), startLine});
            }
        }
        else if (c == '!' || c == '=' || c == '<' || c == '>') {
            bool two = i + 1 < s.size() && s[i + 1] == '=';
            TokenType t;
            if (c == '!') t = two ? TokenType::BangEqual : TokenType::Bang;
            else if (c == '=') t = two ? TokenType::EqualEqual : TokenType::Equal;
            else if (c == '<') t = two ? TokenType::LessEqual : TokenType::Less;
            else t = two ? TokenType::GreaterEqual : TokenType::Greater;
            i += two ? 2 : 1;
            out.push_back({t, s.substr(start, i - start), line});
        }
        else {
            size_t p = singles.find(c);
            if (p != std::string::npos) out.push_back({singleTypes[p], std::string(1, c), line});
            else out.push_back({TokenType::Error, std::string("Unexpected character: ") + c, line});
            i++;
        }
    }
    out.push_back({TokenType::End, "", line});
    return out;
}
