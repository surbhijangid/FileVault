
#include "core/FileVaultEngine.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

void FileVaultEngine::indexDirectory(
    const filesystem::path& directoryPath)
{
    // Step 1: Discover files
    vector<FileMetadata> files =
        scanner.scanDirectory(directoryPath);

    for (const auto& file : files)
    {
        // Step 2: Check supported extensions
        string extension = file.getExtension();

        if (extension != ".txt" &&
            extension != ".cpp" &&
            extension != ".h" &&
            extension != ".md")
        {
            continue;
        }

        // Step 3: Open and read file
        ifstream inputFile(file.getFilePath());

        if (!inputFile.is_open())
        {
            continue;
        }

        stringstream buffer;
        buffer << inputFile.rdbuf();

        string content = buffer.str();

        inputFile.close();

        // Step 4: Generate document ID
        uint32_t documentId = nextDocumentId++;

        // Step 5: Add content to inverted index
        index.addDocument(documentId, content);

        // Step 6: Store document metadata
        documents.emplace(documentId, file);
    }
}


vector<FileMetadata> FileVaultEngine::search(
    const string& word) const
{
    vector<FileMetadata> results;

    // Step 1: Search the inverted index
    const vector<uint32_t>& documentIds = index.search(word);

    // Step 2: Resolve document IDs to file metadata
    for (uint32_t documentId : documentIds)
    {
        auto it = documents.find(documentId);

        if (it != documents.end())
        {
            results.push_back(it->second);
        }
    }

    return results;
}
