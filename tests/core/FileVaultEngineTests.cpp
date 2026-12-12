
#include <gtest/gtest.h>

#include "core/FileVaultEngine.h"

#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

TEST(FileVaultEngineTest, IndexesFilesAndSearchesContent)
{
    fs::path testDir = fs::temp_directory_path() /
        "FileVaultEngineTest";

    fs::create_directories(testDir);

    {
        std::ofstream file(testDir / "hello.txt");
        file << "hello world";
    }

    {
        std::ofstream file(testDir / "notes.cpp");
        file << "hello cpp";
    }

    FileVaultEngine engine;
    engine.indexDirectory(testDir);

    auto results = engine.search("hello");

    EXPECT_EQ(results.size(), 2);

    fs::remove_all(testDir);
}
