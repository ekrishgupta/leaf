#include "status_bar.hpp"

using namespace ftxui;

namespace UI {

Element render_status_bar(Mode mode, const std::string& filename, size_t row, size_t col) {
    Color mode_bg;
    std::string mode_str;

    switch (mode) {
        case Mode::Normal:
            mode_bg = Theme::Accent;
            mode_str = " NORMAL ";
            break;
        case Mode::Insert:
            mode_bg = Theme::Success;
            mode_str = " INSERT ";
            break;
        case Mode::Command:
            mode_bg = Theme::Warning;
            mode_str = " COMMAND ";
            break;
    }

    auto mode_pill = text(mode_str) | bgcolor(mode_bg) | color(Theme::Bg) | bold;
    auto file_pill = text(" " + filename + " ") | bgcolor(Theme::Gutter) | color(Theme::Fg);
    auto pos_pill = text(" Ln " + std::to_string(row + 1) + ", Col " + std::to_string(col + 1) + " ") 
                    | bgcolor(Theme::Gutter) | color(Theme::Fg);

    return hbox({
        mode_pill,
        text(" "),
        file_pill,
        filler(),
        pos_pill
    }) | bgcolor(Theme::CurrentLine);
}

} // namespace UI
