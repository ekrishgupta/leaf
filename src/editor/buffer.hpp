#pragma once

#include <string>
#include <vector>

class Buffer {
public:
    Buffer();

    // Insert a character at the current cursor position
    void insert(char c);

    // Insert a string
    void insert(const std::string& str);

    // Set buffer content (for loading)
    void set_lines(const std::vector<std::string>& new_lines);

    // Delete a character before cursor
    void backspace();

    // Delete a character after cursor
    void del();

    // Movement
    void move_left();
    void move_right();
    void move_up();
    void move_down();
    
    // Getters for rendering
    std::vector<std::string> get_lines() const;
    size_t get_cursor_line() const;
    size_t get_cursor_col() const;

private:
    // We'll use a simple vector of strings to represent lines for simplicity in MVP,
    // rather than a full monolithic gap buffer, which is easier to render line-by-line.
    std::vector<std::string> lines;
    size_t cursor_row;
    size_t cursor_col;
    size_t preferred_col; // For up/down movement
    
    void calculate_preferred_col();
};
