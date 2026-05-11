#include <algorithm>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "file_indexer.h"

namespace {
    FileIndexer::Config DefaultConfig() {
        return {
            TEST_DATA_DIR,
            {
                {"audio",  {".mp3", ".wav"}},
                {"video",  {".mp4"}},
                {"images", {".jpg", ".png"}},
            }
        };
    }
}

TEST(FileIndexer, BuildProducesAllConfiguredCategories) {
    FileIndexer idx(DefaultConfig());
    auto json = idx.Build();
    
    EXPECT_TRUE(json.contains("audio"));
    EXPECT_TRUE(json.contains("video"));
    EXPECT_TRUE(json.contains("images"));
}

TEST(FileIndexer, BuildAggregatesAllExtensionsInCategory) {
    FileIndexer idx(DefaultConfig());
    auto json = idx.Build();

    auto& audio_files = json["audio"];
    std::sort(audio_files.begin(), audio_files.end());
    EXPECT_EQ(audio_files, (std::vector<std::string>{"nested.mp3", "song1.mp3", "song2.WAV"}));

    auto& video_files = json["video"];
    std::sort(video_files.begin(), video_files.end());
    EXPECT_EQ(video_files, (std::vector<std::string>{"movie.mp4"}));

    auto& images_files = json["images"];
    std::sort(images_files.begin(), images_files.end());
    EXPECT_EQ(images_files, (std::vector<std::string>{"deep.png", "photo.jpg"}));
}
   
TEST(FileIndexer, BuildEmptyCategoryIsEmptyArray) {
    FileIndexer::Config cfg{
        TEST_DATA_DIR,
        {{"weird", {".xyz"}}}
    };
    FileIndexer idx(cfg);
    auto json = idx.Build();

    ASSERT_TRUE(json["weird"].is_array());
    EXPECT_EQ(json["weird"].size(), 0u);
}

TEST(FileIndexer, BuildIgnoresUnmappedFiles) {
    FileIndexer idx(DefaultConfig());
    auto json = idx.Build();

    for (const auto& [tag, arr] : json.items()) {
        for (const auto& name : arr) {
            EXPECT_NE(name.get<std::string>(), "notes.txt");
        }
    }
}
