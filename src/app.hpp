#pragma once

#include "editor/buffer.hpp"
#include "input/modes.hpp"
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>

class App {
public:
    App(std::string filename = "New File");
    void Run();

private:
    std::string filename;
    std::string command_buffer; // holds typed commands
    ftxui::ScreenInteractive screen;
    Buffer buffer;
    Mode mode;
    
    // UI components
    ftxui::Component editor_component;
    ftxui::Component main_component;
    
    ftxui::Element Render();
    bool HandleEvent(ftxui::Event event);
};
