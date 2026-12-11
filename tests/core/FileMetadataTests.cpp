
#include <gtest/gtest.h>
#include "core/FileMetadata.h"

TEST(FileMetadataTest, StoresFileNameCorrectly)
{
    FileMetadata file(
        "notes.txt",
        "C:/SampleFiles/notes.txt",
        100
    );

    EXPECT_EQ(file.getFileName(), "notes.txt");
}

TEST(FileMetadataTest, StoresFilePathCorrectly)
{
    FileMetadata file(
        "notes.txt",
        "C:/SampleFiles/notes.txt",
        100
    );

    EXPECT_EQ(
        file.getFilePath(),
        std::filesystem::path("C:/SampleFiles/notes.txt")
    );
}

TEST(FileMetadataTest, ExtractsExtensionCorrectly)
{
    FileMetadata file(
        "notes.txt",
        "C:/SampleFiles/notes.txt",
        100
    );

    EXPECT_EQ(file.getExtension(), ".txt");
}

TEST(FileMetadataTest, StoresFileSizeCorrectly)
{
    FileMetadata file(
        "notes.txt",
        "C:/SampleFiles/notes.txt",
        100
    );

    EXPECT_EQ(file.getFileSize(), 100);
}
