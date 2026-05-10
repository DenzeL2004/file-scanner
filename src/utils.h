#ifndef UTILS_H
#define UTILS_H

#include <filesystem>
#include <string>

#include "json.hpp"

std::string toLowerString(std::string str);

void WriteJsonToFile(const std::filesystem::path& path, 
                     const nlohmann::json& json_file);

#endif
