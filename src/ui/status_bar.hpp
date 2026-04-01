#pragma once

#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include "app.hpp"
#include "theme.hpp"

namespace UI {
    ftxui::Element render_status_bar(Mode mode, const std::string& filename, size_t row, size_t col);
}
