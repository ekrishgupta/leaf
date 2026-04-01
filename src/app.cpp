#include "app.hpp"
#include "ui/status_bar.hpp"
#include "ui/line_numbers.hpp"
#include "ui/command_bar.hpp"
#include "ui/theme.hpp"
#include "io/file_io.hpp"
#include "syntax/languages.hpp"
#include <ftxui/dom/elements.hpp>
#include <ftxui/component/event.hpp>
#include <iostream>

using namespace ftxui;

App::App(std::string filename) : filename(filename), screen(ScreenInteractive::Fullscreen()), mode(Mode::Normal) {
    editor_component = Renderer([&] { return Render(); });
    
    // Attempt to load file
    std::vector<std::string> lines;
    if (IO::read_file(filename, lines)) {
        buffer.set_lines(lines);
    }

    editor_component |= CatchEvent([&](Event event) {
        return HandleEvent(event);
    });
    
    main_component = editor_component;
}

void App::Run() {
    screen.Loop(main_component);
}

Element App::Render() {
    std::vector<Element> elements;
    auto lines = buffer.get_lines();
    size_t cursor_r = buffer.get_cursor_line();
    size_t cursor_c = buffer.get_cursor_col();
    
    Syntax::Highlighter* hl = Syntax::get_highlighter_for_file(filename);
    
    for (size_t i = 0; i < lines.size(); ++i) {
        if (i == cursor_r && mode != Mode::Normal) {
            std::string line = lines[i];
            std::string pre = line.substr(0, cursor_c);
            std::string c = (cursor_c < line.length()) ? line.substr(cursor_c, 1) : " ";
            std::string post = (cursor_c < line.length()) ? line.substr(cursor_c + 1) : "";
            
            elements.push_back(hbox({
                text(pre) | color(Theme::Fg),
                text(c) | inverted,
                text(post) | color(Theme::Fg)
            }));
        } else if (i == cursor_r && mode == Mode::Normal) {
            auto formatted = Syntax::render_line(lines[i], hl);
            elements.push_back(hbox(formatted) | bgcolor(Theme::CurrentLine));
        } else {
            auto formatted = Syntax::render_line(lines[i], hl);
            elements.push_back(hbox(formatted));
        }
    }
    
    // We render the lines and the line numbers side-by-side
    auto editor_content = hbox({
        UI::render_line_numbers(0, lines.size() - 1, cursor_r),
        vbox(elements) | flex
    });

    auto ui_elements = vbox({
        editor_content | flex,
        (mode == Mode::Command) ? UI::render_command_bar(command_buffer) : text("") | ftxui::size(ftxui::HEIGHT, ftxui::EQUAL, 0),
        UI::render_status_bar(mode, filename, cursor_r, cursor_c)
    }) | bgcolor(Theme::Bg);

    return ui_elements;
}

bool App::HandleEvent(Event event) {
    // Global Save: Ctrl+S
    if (event == Event::Special({19})) { // Ctrl+S is usually ASCII 19 (DC3)
        auto lines = buffer.get_lines();
        IO::write_file(filename, lines);
        return true;
    }

    // Global Quit: Ctrl+Q
    if (event == Event::Special({17})) { // Ctrl+Q is usually ASCII 17 (DC1)
        screen.ExitLoopClosure()();
        return true;
    }

    if (event == Event::Character('q') && mode == Mode::Normal) {
        screen.ExitLoopClosure()();
        return true;
        // fallback to normal ctrl-q
    }
    if (event == Event::Escape) {
        mode = Mode::Normal;
        return true;
    }
    
    if (mode == Mode::Normal) {
        if (event == Event::Character('i') || event == Event::Tab) {
            mode = Mode::Insert;
            return true;
        }
        if (event == Event::Character(':')) {
            mode = Mode::Command;
            command_buffer = "";
            return true;
        }
        if (event == Event::Character('G')) {
            mode = Mode::Command;
            command_buffer = "goto ";
            return true;
        }
        if (event == Event::Character('w')) {
            buffer.move_up(); return true;
        }
        if (event == Event::Character('s')) {
            buffer.move_down(); return true;
        }
        if (event == Event::Character('a')) {
            buffer.move_left(); return true;
        }
        if (event == Event::Character('d')) {
            buffer.move_right(); return true;
        }
    } else if (mode == Mode::Insert) {
        if (event == Event::Tab) {
            mode = Mode::Normal;
            return true;
        }
        if (event == Event::Backspace) {
            buffer.backspace(); return true;
        }
        if (event == Event::Return) {
            buffer.insert('\n'); return true;
        }
        if (event.is_character()) {
            buffer.insert(event.character()); return true;
        }
    } else if (mode == Mode::Command) {
        if (event == Event::Backspace) {
            if (!command_buffer.empty()) {
                command_buffer.pop_back();
            } else {
                mode = Mode::Normal;
            }
            return true;
        }
        if (event == Event::Return) {
            if (command_buffer == "w") {
                IO::write_file(filename, buffer.get_lines());
            } else if (command_buffer == "q") {
                screen.ExitLoopClosure()();
            } else if (command_buffer == "wq") {
                IO::write_file(filename, buffer.get_lines());
                screen.ExitLoopClosure()();
            } else if (command_buffer.rfind("goto ", 0) == 0) {
                // simple goto logic (omitted parsing for MVP brevity, can add later)
            }
            mode = Mode::Normal;
            command_buffer = "";
            return true;
        }
        if (event.is_character()) {
            command_buffer += event.character(); return true;
        }
    }
    return false;
}
