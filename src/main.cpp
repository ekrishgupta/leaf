#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>
#include <iostream>

using namespace ftxui;

int main(int argc, const char* argv[]) {
    (void)argc;
    (void)argv;
    
    auto screen = ScreenInteractive::Fullscreen();
    auto document = vbox({
        text("Leaf Text Editor") | bold | center,
        separator(),
        text("Press 'q' to quit.") | center 
    }) | border;

    auto component = Renderer([&] { return document; });
    
    component |= CatchEvent([&](Event event) {
        if (event == Event::Character('q') || event == Event::Escape) {
            screen.ExitLoopClosure()();
            return true;
        }
        return false;
    });

    screen.Loop(component);

    return 0;
}
