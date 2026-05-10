#ifndef SCANNER_H
#define SCANNER_H

#include <string>
#include <vector>

class Scanner {
    public:
        Scanner(const std::string& path);

        /**
        * Recursively scans the directory and looks for files that match the extension.
        *
        * @param ext  File extension to match, including the leading dot.
        * @return     Filenames of matching regular files.
        **/
        std::vector<std::string> Scan(const std::string& ext) const;
    private:
        std::string path_;
};

#endif