#include <algorithm>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "scanner.h"

namespace fs = std::filesystem;

class ScannerTest : public ::testing::Test {
    protected:
        Scanner scanner_{TEST_DATA_DIR};
};

TEST(ScannerCtor, ThrowsOnMissingPath) {
    EXPECT_THROW(Scanner("/definitely/does/not/exist/abc123"), std::invalid_argument);
}

TEST(ScannerCtor, ThrowsOnFile) {
    fs::path file = fs::path(TEST_DATA_DIR) / "notes.txt";
    EXPECT_THROW(Scanner(file.string()), std::invalid_argument);
}

TEST_F(ScannerTest, ScanFindsFilesRecursively) {
    auto files = scanner_.Scan(".mp3");
    std::sort(files.begin(), files.end());
    EXPECT_EQ(files, (std::vector<std::string>{"nested.mp3", "song1.mp3"}));
}

TEST_F(ScannerTest, ScanIsCaseInsensitive) {
    EXPECT_EQ(scanner_.Scan(".wav"), (std::vector<std::string>{"song2.WAV"}));
}

TEST_F(ScannerTest, ScanReturnsEmptyForNoMatches) {
    EXPECT_TRUE(scanner_.Scan(".xyz").empty());
}

TEST_F(ScannerTest, ScanIgnoresUnmappedExtensions) {
    auto files = scanner_.Scan(".mp3");
    for (const auto& name : files) {
        EXPECT_NE(name, "notes.txt");
        EXPECT_NE(name, "movie.mp4");
    }
}

TEST_F(ScannerTest, ScanAllGroupsByExtension) {
    auto matched = scanner_.ScanAll({".mp3", ".wav", ".png"});
    auto mp3_files = matched[".mp3"];
    std::sort(mp3_files.begin(), mp3_files.end());

    EXPECT_EQ(mp3_files, (std::vector<std::string>{"nested.mp3", "song1.mp3"}));
    EXPECT_EQ(matched[".wav"], (std::vector<std::string>{"song2.WAV"}));
    EXPECT_EQ(matched[".png"], (std::vector<std::string>{"deep.png"}));
}

TEST_F(ScannerTest, ScanAllKeepsRequestedKeysEvenIfEmpty) {
    auto matched = scanner_.ScanAll({".mp3", ".xyz"});
    ASSERT_EQ(matched.count(".xyz"), 1u);
    EXPECT_TRUE(matched[".xyz"].empty());
}

TEST_F(ScannerTest, ScanAllNormalizesKeysToLowercase) {
    auto matched = scanner_.ScanAll({".MP3"});
    EXPECT_EQ(matched.count(".mp3"), 1u);
    EXPECT_EQ(matched.count(".MP3"), 0u);
}
