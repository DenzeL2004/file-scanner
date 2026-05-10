#ifndef FILE_INDEXER_H
#define FILE_INDEXER_H

#include <string>
#include <unordered_map>
#include <vector>

#include "scanner.h"
#include "json.hpp"

class FileIndexer
{
    public:
        struct Config {
            std::string scanned_dir_path;
            std::unordered_map<std::string, std::vector<std::string>> extension_list;
        };
    
        FileIndexer(const Config& cnf);

        nlohmann::json Build() const;
    
    private:
        Config cnf_;
        Scanner scanner_;
};


#endif