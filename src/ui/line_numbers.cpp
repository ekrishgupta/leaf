#include "line_numbers.hpp"

using namespace ftxui;

namespace UI {

Element render_line_numbers(size_t start_line, size_t end_line, size_t current_line) {
    std::vector<Element> num_elements;
    
    // Width padding calculation
    size_t w = std::to_string(end_line + 1).length();
    if (w < 3) w = 3; // minimum width
    
    for (size_t i = start_line; i <= end_line; ++i) {
        std::string num_str = std::to_string(i + 1);
        std::string pad(w - num_str.length(), ' ');
        
        auto el = text(" " + pad + num_str + " ");
        
        if (i == current_line) {
            el = el | color(Theme::Accent) | bold;
        } else {
            el = el | color(Theme::Gutter);
        }
        num_elements.push_back(el);
    }
    
    return vbox(num_elements) | bgcolor(Theme::Bg);
}

} // namespace UI
