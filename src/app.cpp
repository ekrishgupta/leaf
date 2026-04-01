#include "app.hpp"
#include "ui/status_bar.hpp"
#include "ui/theme.hpp"
#include <ftxui/dom/elements.hpp>
#include <iostream>

using namespace ftxui;

App::App(std::string filename) : filename(filename), screen(ScreenInteractive::Fullscreen()), mode(Mode::Normal) {
    editor_component = Renderer([&] { return Render(); });
    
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
    
    for (size_t i = 0; i < lines.size(); ++i) {
        if (i == cursor_r) {
            std::string line = lines[i];
            std::string pre = line.substr(0, cursor_c);
            std::string c = (cursor_c < line.length()) ? line.substr(cursor_c, 1) : " ";
            std::string post = (cursor_c < line.length()) ? line.substr(cursor_c + 1) : "";
            
            elements.push_back(hbox({
                text(pre) | color(Theme::Fg),
                text(c) | inverted,
                text(post) | color(Theme::Fg)
            }));
        } else {
            elements.push_back(text(lines[i]) | color(Theme::Fg));
        }
    }
    
    return vbox({
        vbox(elements) | flex,
        UI::render_status_bar(mode, filename, cursor_r, cursor_c)
    }) | bgcolor(Theme::Bg);
}

bool App::HandleEvent(Event event) {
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
    }
    return false;
}
