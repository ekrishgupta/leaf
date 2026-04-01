#pragma once

#include "highlighter.hpp"

namespace Syntax {

class CppHighlighter : public Highlighter {
public:
    std::vector<Token> highlight_line(const std::string& line) override;
};

// Simple factory mapping extensions to Highlighters
Highlighter* get_highlighter_for_file(const std::string& filename);

} // namespace Syntax
