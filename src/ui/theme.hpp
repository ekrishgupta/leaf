#pragma once

#include <ftxui/screen/color.hpp>

namespace Theme {
    // Background and Foreground
    const ftxui::Color Bg = ftxui::Color::RGB(26, 27, 38);
    const ftxui::Color Fg = ftxui::Color::RGB(192, 202, 245);
    
    // Accents
    const ftxui::Color Accent = ftxui::Color::RGB(187, 154, 247);
    const ftxui::Color Secondary = ftxui::Color::RGB(125, 207, 255);
    
    // Status
    const ftxui::Color Success = ftxui::Color::RGB(158, 206, 106);
    const ftxui::Color Warning = ftxui::Color::RGB(224, 175, 104);
    const ftxui::Color Error = ftxui::Color::RGB(247, 118, 142);
    
    // Editor UI Elements
    const ftxui::Color Gutter = ftxui::Color::RGB(59, 66, 97);
    const ftxui::Color CurrentLine = ftxui::Color::RGB(36, 40, 59);
    const ftxui::Color Selection = ftxui::Color::RGB(51, 70, 124);
}
