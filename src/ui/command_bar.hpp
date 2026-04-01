#pragma once

#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>
#include "app.hpp"
#include <string>

namespace UI {
    // renders the command bar input when in Command mode
    ftxui::Element render_command_bar(const std::string& command_content);
}
