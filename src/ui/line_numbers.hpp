#pragma once

#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include "theme.hpp"

namespace UI {
    // renders the line numbers gutter for the visible lines
    ftxui::Element render_line_numbers(size_t start_line, size_t end_line, size_t current_line);
}
