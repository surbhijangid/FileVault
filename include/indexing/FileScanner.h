
#pragma once

#include <filesystem>
#include <vector>
#include "core/FileMetadata.h"

class FileScanner {
public:
    std::vector<FileMetadata> scanDirectory(
        const std::filesystem::path& directoryPath
    ) const;
};
