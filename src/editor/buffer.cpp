#include "buffer.hpp"
#include <algorithm>

Buffer::Buffer() : lines(1, ""), cursor_row(0), cursor_col(0), preferred_col(0) {}

void Buffer::insert(char c) {
    if (c == '\n') {
        std::string right_part = lines[cursor_row].substr(cursor_col);
        lines[cursor_row].erase(cursor_col);
        lines.insert(lines.begin() + cursor_row + 1, right_part);
        cursor_row++;
        cursor_col = 0;
    } else {
        lines[cursor_row].insert(lines[cursor_row].begin() + cursor_col, c);
        cursor_col++;
    }
    calculate_preferred_col();
}

void Buffer::insert(const std::string& str) {
    for (char c : str) {
        insert(c);
    }
}

void Buffer::set_lines(const std::vector<std::string>& new_lines) {
    if (new_lines.empty()) {
        lines = {""};
    } else {
        lines = new_lines;
    }
    cursor_row = 0;
    cursor_col = 0;
    preferred_col = 0;
}

void Buffer::backspace() {
    if (cursor_col > 0) {
        cursor_col--;
        lines[cursor_row].erase(cursor_col, 1);
    } else if (cursor_row > 0) {
        std::string current_line = lines[cursor_row];
        lines.erase(lines.begin() + cursor_row);
        cursor_row--;
        cursor_col = lines[cursor_row].length();
        lines[cursor_row] += current_line;
    }
    calculate_preferred_col();
}

void Buffer::del() {
    if (cursor_col < lines[cursor_row].length()) {
        lines[cursor_row].erase(cursor_col, 1);
    } else if (cursor_row < lines.size() - 1) {
        std::string next_line = lines[cursor_row + 1];
        lines.erase(lines.begin() + cursor_row + 1);
        lines[cursor_row] += next_line;
    }
}

void Buffer::move_left() {
    if (cursor_col > 0) {
        cursor_col--;
    } else if (cursor_row > 0) {
        cursor_row--;
        cursor_col = lines[cursor_row].length();
    }
    calculate_preferred_col();
}

void Buffer::move_right() {
    if (cursor_col < lines[cursor_row].length()) {
        cursor_col++;
    } else if (cursor_row < lines.size() - 1) {
        cursor_row++;
        cursor_col = 0;
    }
    calculate_preferred_col();
}

void Buffer::move_up() {
    if (cursor_row > 0) {
        cursor_row--;
        cursor_col = std::min(preferred_col, lines[cursor_row].length());
    }
}

void Buffer::move_down() {
    if (cursor_row < lines.size() - 1) {
        cursor_row++;
        cursor_col = std::min(preferred_col, lines[cursor_row].length());
    }
}

std::vector<std::string> Buffer::get_lines() const {
    return lines;
}

size_t Buffer::get_cursor_line() const {
    return cursor_row;
}

size_t Buffer::get_cursor_col() const {
    return cursor_col;
}

void Buffer::calculate_preferred_col() {
    preferred_col = cursor_col;
}
