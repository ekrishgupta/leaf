#include "highlighter.hpp"
#include "../ui/theme.hpp"

using namespace ftxui;

namespace Syntax {

ftxui::Color get_color_for_token(TokenType type) {
    switch (type) {
        case TokenType::Keyword:      return Theme::Accent;
        case TokenType::String:       return Theme::Success;
        case TokenType::Number:       return Theme::Warning;
        case TokenType::Comment:      return Theme::Gutter;
        case TokenType::Type:         return Theme::Secondary;
        case TokenType::Function:     return Theme::Secondary;
        case TokenType::Operator:     return Theme::Fg;
        case TokenType::Preprocessor: return Theme::Error;
        default:                      return Theme::Fg;
    }
}

std::vector<ftxui::Element> render_line(const std::string& line, Highlighter* highlighter) {
    std::vector<ftxui::Element> elements;
    
    if (!highlighter) {
        // Fallback to plain text
        elements.push_back(text(line) | color(Theme::Fg));
        return elements;
    }

    std::vector<Token> tokens = highlighter->highlight_line(line);
    for (const auto& token : tokens) {
        elements.push_back(text(token.text) | color(get_color_for_token(token.type)));
    }
    
    return elements;
}

} // namespace Syntax
