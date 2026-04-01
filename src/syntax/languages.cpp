#include "languages.hpp"
#include <regex>

namespace Syntax {

std::vector<Token> CppHighlighter::highlight_line(const std::string& line) {
    if (line.empty()) return {};

    // For Phase 1, we do basic string and comment tokenization manually, 
    // and keyword matching to keep it fast, but for an MVP a simple regex 
    // keyword string search is okay. 
    // In a real editor, this needs to be a proper stateful lexer or Tree-Sitter.
    
    std::vector<Token> tokens;
    
    // Very simplistic tokenization by space / symbols (naive implementation for demo)
    std::regex word_regex("([a-zA-Z_0-9]+|[^a-zA-Z_0-9\\s]+|\\s+)");
    auto words_begin = std::sregex_iterator(line.begin(), line.end(), word_regex);
    auto words_end = std::sregex_iterator();

    for (std::sregex_iterator i = words_begin; i != words_end; ++i) {
        std::match_results<std::string::const_iterator> match = *i;
        std::string token_str = match.str();
        
        TokenType type = TokenType::Normal;
        
        if (token_str == "int" || token_str == "void" || token_str == "char" || token_str == "auto" || token_str == "bool") {
            type = TokenType::Type;
        } else if (token_str == "if" || token_str == "else" || token_str == "for" || token_str == "while" || token_str == "return" || token_str == "class" || token_str == "struct" || token_str == "public" || token_str == "private") {
            type = TokenType::Keyword;
        } else if (token_str.size() >= 2 && token_str.substr(0, 2) == "//") {
            type = TokenType::Comment;
            // The rest of the line should be a comment but our regex split it, 
            // so this naive logic is just for visual flavor in the MVP.
        } else if (!token_str.empty() && token_str[0] == '#') {
            type = TokenType::Preprocessor;
        }
        
        tokens.push_back({token_str, type});
    }

    return tokens;
}

Highlighter* get_highlighter_for_file(const std::string& filename) {
    if (filename.find(".cpp") != std::string::npos || 
        filename.find(".hpp") != std::string::npos ||
        filename.find(".c") != std::string::npos ||
        filename.find(".h") != std::string::npos) {
        static CppHighlighter cpp_hl; // static to keep memory management simple for MVP
        return &cpp_hl;
    }
    return nullptr;
}

} // namespace Syntax
