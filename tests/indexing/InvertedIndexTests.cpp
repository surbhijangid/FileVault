
#include <gtest/gtest.h>
#include "indexing/InvertedIndex.h"

TEST(InvertedIndexTest, AddsSingleDocument)
{
    InvertedIndex index;

    index.addDocument(1, "hello world");

    const auto& results = index.search("hello");

    ASSERT_EQ(results.size(), 1);
    EXPECT_EQ(results[0], 1);
}

TEST(InvertedIndexTest, MapsWordsToMultipleDocuments)
{
    InvertedIndex index;

    index.addDocument(1, "hello world");
    index.addDocument(2, "hello cpp");
    index.addDocument(3, "world cpp");

    const auto& helloResults = index.search("hello");
    const auto& worldResults = index.search("world");
    const auto& cppResults = index.search("cpp");

    EXPECT_EQ(helloResults, (std::vector<uint32_t>{1, 2}));
    EXPECT_EQ(worldResults, (std::vector<uint32_t>{1, 3}));
    EXPECT_EQ(cppResults, (std::vector<uint32_t>{2, 3}));
}

TEST(InvertedIndexTest, DoesNotAddDuplicateDocumentIds)
{
    InvertedIndex index;

    index.addDocument(1, "hello hello hello");

    const auto& results = index.search("hello");

    ASSERT_EQ(results.size(), 1);
    EXPECT_EQ(results[0], 1);
}

TEST(InvertedIndexTest, SearchIsCaseInsensitive)
{
    InvertedIndex index;

    index.addDocument(1, "Hello WORLD");

    EXPECT_EQ(index.search("hello"), (std::vector<uint32_t>{1}));
    EXPECT_EQ(index.search("WORLD"), (std::vector<uint32_t>{1}));
}

TEST(InvertedIndexTest, ReturnsEmptyForUnknownWord)
{
    InvertedIndex index;

    index.addDocument(1, "hello world");

    EXPECT_TRUE(index.search("python").empty());
}
