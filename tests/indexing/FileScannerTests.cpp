
#include <gtest/gtest.h>
#include <fstream>
#include <filesystem>

#include "indexing/FileScanner.h"

class FileScannerTest : public ::testing::Test
{
protected:
    std::filesystem::path testDirectory;

    void SetUp() override
    {
        testDirectory =
            std::filesystem::temp_directory_path()
            / "FileVaultScannerTest";

        std::filesystem::remove_all(testDirectory);

        std::filesystem::create_directories(
            testDirectory / "Projects"
        );

        std::ofstream(testDirectory / "notes.txt")
            << "Hello FileVault";

        std::ofstream(testDirectory / "Projects" / "main.cpp")
            << "int main() {}";
    }

    void TearDown() override
    {
        std::filesystem::remove_all(testDirectory);
    }
};

TEST_F(FileScannerTest, FindsFilesRecursively)
{
    FileScanner scanner;

    auto files = scanner.scanDirectory(testDirectory);

    EXPECT_EQ(files.size(), 2);
}

TEST_F(FileScannerTest, ThrowsWhenDirectoryDoesNotExist)
{
    FileScanner scanner;

    EXPECT_THROW(
        scanner.scanDirectory(testDirectory / "Missing"),
        std::runtime_error
    );
}
