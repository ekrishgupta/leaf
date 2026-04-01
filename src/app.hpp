#pragma once

#include "editor/buffer.hpp"
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>

enum class Mode {
    Normal,
    Insert,
    Command
};

class App {
public:
    App();
    void Run();

private:
    ftxui::ScreenInteractive screen;
    Buffer buffer;
    Mode mode;
    
    // UI components
    ftxui::Component editor_component;
    ftxui::Component main_component;
    
    ftxui::Element Render();
    bool HandleEvent(ftxui::Event event);
};
