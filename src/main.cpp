#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <thread>

#include "file_indexer.h"
#include "utils.h"

constexpr auto kInterval = std::chrono::minutes(5);

int main() {
    const char* home = std::getenv("HOME");
    if (!home) {
        std::cerr << "HOME is not set\n";
        return 1;
    }

    FileIndexer::Config cfg;
    cfg.scanned_dir_path = home;
    cfg.extension_list = {
        {"audio",  {".mp3", ".wav", ".flac", ".ogg"}},
        {"video",  {".mp4", ".mpg", ".mpeg", ".avi", ".mkv", ".mov"}},
        {"images", {".jpg", ".jpeg", ".png", ".gif", ".bmp"}},
    };

    FileIndexer indexer(cfg);
    const std::filesystem::path output = std::filesystem::path(home) / ".media_files";

    while (true) {
        try {
            WriteJsonToFile(output, indexer.Build());
        } catch (const std::exception& e) {
            std::cerr << "scan failed: " << e.what() << "\n";
        }
        std::this_thread::sleep_for(kInterval);
    }

    return 0;
}
