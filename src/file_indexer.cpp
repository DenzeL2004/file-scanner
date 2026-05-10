#include "file_indexer.h"

#include "utils.h"

using nlohmann::json;

FileIndexer::FileIndexer(const Config& cnf) :
    cnf_(cnf), scanner_(cnf_.scanned_dir_path) {}

json FileIndexer::Build() const {

    std::vector<std::string> all_exts;
    for (const auto& [tag, exts] : cnf_.extension_list) {
        all_exts.insert(all_exts.end(), exts.begin(), exts.end());
    }

    Scanner::FileGroups files_by_ext = scanner_.ScanAll(all_exts);

    json result;
    for (const auto& [tag, exts] : cnf_.extension_list) {
        result[tag] = json::array();
        auto& tag_files = result.at(tag);

        for (const auto& ext : exts) {
            auto& bucket = files_by_ext[toLowerString(ext)];
            for (auto& path : bucket) {
                tag_files.push_back(std::move(path));
            }
        }
    }

    return result;
}