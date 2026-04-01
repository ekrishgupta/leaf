#pragma once

#include <string>
#include <vector>

namespace IO {
    // Reads a file into a vector of lines.
    // Preserves empty files as a vector with one empty string.
    bool read_file(const std::string& path, std::vector<std::string>& out_lines);

    // Writes a vector of lines to a file, using a temporary file and renaming for safety.
    bool write_file(const std::string& path, const std::vector<std::string>& lines);
}
