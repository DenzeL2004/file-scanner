#ifndef SCANNER_H
#define SCANNER_H

#include <string>
#include <unordered_map>
#include <vector>

class Scanner {
    public:
        using FileGroups = std::unordered_map<std::string, std::vector<std::string>>;

        Scanner(const std::string& path);

        /**
        * Recursively scans the directory and looks for files that match the extension.
        *
        * @param ext  File extension to match, including the leading dot.
        * @return     Filenames of matching regular files.
        **/
        std::vector<std::string> Scan(const std::string& ext) const;

        /**
        * Recursively scans the directory in a single pass and groups
        * matching regular files by their extension.
        * @param exts  Extensions to match, each with the leading dot.
        * @return      Map: extension with paths relative to scan root.
        **/
        FileGroups ScanAll(const std::vector<std::string>& exts) const;
    private:
        std::string path_;
};

#endif