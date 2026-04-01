#include "file_io.hpp"
#include <fstream>
#include <sstream>
#include <cstdio>

namespace IO {

bool read_file(const std::string& path, std::vector<std::string>& out_lines) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }

    out_lines.clear();
    std::string line;
    while (std::getline(file, line)) {
        out_lines.push_back(line);
    }
    
    // If the file was completely empty or didn't end in newline properly, ensure we have at least one line
    if (out_lines.empty()) {
        out_lines.push_back("");
    }
    return true;
}

bool write_file(const std::string& path, const std::vector<std::string>& lines) {
    std::string temp_path = path + ".tmp";
    std::ofstream file(temp_path);
    if (!file.is_open()) {
        return false;
    }

    for (size_t i = 0; i < lines.size(); ++i) {
        file << lines[i];
        if (i < lines.size() - 1) {
            file << "\n";
        }
    }
    file.close();

    // Atomic rename
    if (std::rename(temp_path.c_str(), path.c_str()) != 0) {
        // Fallback on some systems where rename cross-device doesn't work (rare for local but good practice)
        std::remove(temp_path.c_str());
        return false;
    }
    return true;
}

} // namespace IO
