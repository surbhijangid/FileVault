
#include "indexing/InvertedIndex.h"

#include <sstream>
#include <algorithm>
#include <cctype>

using namespace std;

void InvertedIndex::addDocument(
    uint32_t documentId,
    const string& content)
{
    stringstream ss(content);
    string word;

    while (ss >> word)
    {
        // Convert word to lowercase
        transform(
            word.begin(),
            word.end(),
            word.begin(),
            [](unsigned char ch) {
                return static_cast<char>(tolower(ch));
            }
        );

        // Get posting list for this word
        auto& documentIds = index[word];

        // Avoid duplicate document IDs
        if (find(documentIds.begin(), documentIds.end(), documentId)
            == documentIds.end())
        {
            documentIds.push_back(documentId);
        }
    }
}

const vector<uint32_t>& InvertedIndex::search(
    const string& word) const
{
    static const vector<uint32_t> emptyResult;

    string normalizedWord = word;

    transform(
        normalizedWord.begin(),
        normalizedWord.end(),
        normalizedWord.begin(),
        [](unsigned char ch) {
            return static_cast<char>(tolower(ch));
        }
    );

    auto it = index.find(normalizedWord);

    if (it == index.end())
    {
        return emptyResult;
    }

    return it->second;
}
