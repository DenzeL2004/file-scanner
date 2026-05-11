#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>

#include <getopt.h>

#include "file_indexer.h"
#include "utils.h"

constexpr int kDefaultIntervalSec = 300;

struct AppConfig {
    std::string scanned_path;
    std::string output_path;
    int interval_sec = kDefaultIntervalSec;
};

void PrintHelp(const char* prog) {
    std::cout << "Usage: " << prog << " [options]\n"
              << "  --path PATH       directory to scan (default: $HOME)\n"
              << "  --interval SEC    scan interval in seconds (default: " << kDefaultIntervalSec << ")\n"
              << "  --output FILE     output JSON file path (default: $HOME/.media_files)\n"
              << "  --help            show this message\n";
}

AppConfig ParseArgs(int argc, char** argv) {
    enum AppArguments {
        kOptPath,
        kOptInterval,
        kOptOutput,
        kOptHelp,
    };

    static const option long_opts[] = {
        {"path",     required_argument, nullptr, kOptPath},
        {"interval", required_argument, nullptr, kOptInterval},
        {"output",   required_argument, nullptr, kOptOutput},
        {"help",     no_argument,       nullptr, kOptHelp},
        {nullptr, 0, nullptr, 0}
    };

    AppConfig cfg;

    int opt;
    while ((opt = getopt_long(argc, argv, "", long_opts, nullptr)) != -1) {
        switch (opt) {
            case kOptPath:
                cfg.scanned_path = optarg;
                break;
            case kOptInterval:
                try {
                    cfg.interval_sec = std::stoi(optarg);
                } catch (const std::exception&) {
                    std::cerr << "Invalid --interval value: " << optarg << "\n";
                    std::exit(1);
                }
                
                if (cfg.interval_sec <= 0) {
                    std::cerr << "--interval must be positive\n";
                    std::exit(1);
                }
                break;
            case kOptOutput:
                cfg.output_path = optarg;
                break;
            case kOptHelp:
                PrintHelp(argv[0]);
                std::exit(0);
            default:
                std::exit(1);
        }
    }

    if (cfg.scanned_path.empty() || cfg.output_path.empty()) {
        const char* home = std::getenv("HOME");
        if (!home) {
            std::cerr << "HOME is not set and --path/--output not provided\n";
            std::exit(1);
        }
        
        if (cfg.scanned_path.empty()) {
            cfg.scanned_path = home;
        }

        if (cfg.output_path.empty()) {
            cfg.output_path = (std::filesystem::path(home) / ".media_files").string();
        }
    }

    return cfg;
}



int main(int argc, char** argv) {
    AppConfig app = ParseArgs(argc, argv);

    FileIndexer::Config cfg;
    cfg.scanned_dir_path = app.scanned_path;
    cfg.extension_list = {
        {"audio",  {".mp3", ".wav", ".flac", ".ogg"}},
        {"video",  {".mp4", ".mpg", ".mpeg", ".avi", ".mkv", ".mov"}},
        {"images", {".jpg", ".jpeg", ".png", ".gif", ".bmp"}},
    };

    FileIndexer indexer(cfg);

    while (true) {
        try {
            WriteJsonToFile(app.output_path, indexer.Build());
        } catch (const std::exception& e) {
            std::cerr << "scan failed: " << e.what() << "\n";
        }
        
        std::this_thread::sleep_for(std::chrono::seconds(app.interval_sec));
    }

    return 0;
}
