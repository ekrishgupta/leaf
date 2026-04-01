#include "command_bar.hpp"
#include "theme.hpp"

using namespace ftxui;

namespace UI {

Element render_command_bar(const std::string& command_content) {
    return hbox({
        text(":") | color(Theme::Accent) | bold,
        text(command_content) | color(Theme::Fg),
        text(" ") | inverted // basic cursor
    }) | bgcolor(Theme::CurrentLine);
}

} // namespace UI
