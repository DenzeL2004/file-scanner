#include "scanner.h"

#include <filesystem>

#include "utils.h"

namespace fs = std::filesystem;

Scanner::Scanner(const std::string& path) : path_(path) {
    if (!fs::exists(path)) {
        throw std::invalid_argument("File is not exist: " + path);
    }

    if (!fs::is_directory(path)) {
        throw std::invalid_argument("Path is not a directory: " + path);
    }
}

std::vector<std::string> Scanner::Scan(const std::string& ext) const {

    std::vector<std::string> matches;
    const std::string ext_low = toLowerString(ext);

    for (const auto& entry : fs::recursive_directory_iterator(path_, fs::directory_options::skip_permission_denied)) {
        if (entry.is_regular_file()) {
            const std::string entry_ext = toLowerString(entry.path().extension().string());
            if (entry_ext == ext_low) {
                std::string entry_path = fs::relative(entry.path(), path_).string();
                matches.push_back(entry_path);
            }
        }
    }

    return matches;
}

Scanner::FileGroups Scanner::ScanAll(const std::vector<std::string>& exts) const {

    FileGroups result;
    for (const auto& ext : exts) {
        result[toLowerString(ext)];
    }

    for (const auto& entry : fs::recursive_directory_iterator(path_, fs::directory_options::skip_permission_denied)) {
        if (entry.is_regular_file()) {
            const std::string entry_ext = toLowerString(entry.path().extension().string());
            auto found = result.find(entry_ext);
            
            if (found == result.end()) 
                continue;

            std::string entry_path = fs::relative(entry.path(), path_).string();
            found->second.push_back(entry_path);
        }
    }

    return result;
}

