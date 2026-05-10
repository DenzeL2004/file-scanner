#include "utils.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <stdexcept>

std::string toLowerString(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return str;
}

void WriteJsonToFile(const std::filesystem::path& path,
                     const nlohmann::json& json_file) {
    std::ofstream out(path);
    if (!out) {
        throw std::runtime_error("Failed to open file for writing: " + path.string());
    }
    
    out << json_file.dump();
}
