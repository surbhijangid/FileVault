
#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <cstdint>
#include <filesystem>

#include "core/FileMetadata.h"
#include "indexing/FileScanner.h"
#include "indexing/InvertedIndex.h"

class FileVaultEngine
{
private:
    FileScanner scanner;
    InvertedIndex index;

    // Maps document ID to its file metadata
    std::unordered_map<uint32_t, FileMetadata> documents;

    // Generates unique document IDs
    uint32_t nextDocumentId = 1;

public:
    void indexDirectory(const std::filesystem::path& directoryPath);

    std::vector<FileMetadata> search(const std::string& word) const;
};
