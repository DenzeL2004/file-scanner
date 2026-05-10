#include "utils.h"

#include <algorithm>
#include <cctype>

std::string toLowerString(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return str;
}
