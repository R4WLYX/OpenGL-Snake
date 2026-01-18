#pragma once
#include <string>
#include <sstream>
#include <fstream>

inline std::string read_file(const std::string& path) {
    std::ifstream file(path.c_str(), std::ios_base::binary);
    std::ostringstream buf;
    buf << file.rdbuf();
    return buf.str();
}