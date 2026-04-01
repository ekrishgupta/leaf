#pragma once

#include <string>
#include <vector>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/color.hpp>

namespace Syntax {

enum class TokenType {
    Normal,
    Keyword,
    String,
    Number,
    Comment,
    Type,
    Function,
    Operator,
    Preprocessor
};

struct Token {
    std::string text;
    TokenType type;
};

// Interface for language highlighters
class Highlighter {
public:
    virtual ~Highlighter() = default;
    
    // Parses a single line of text into colored tokens
    virtual std::vector<Token> highlight_line(const std::string& line) = 0;
};

// Highlights a single line into FTXUI elements using the provided highlighter and theme
std::vector<ftxui::Element> render_line(const std::string& line, Highlighter* highlighter);

} // namespace Syntax
