
#include "indexing/FileScanner.h"

using namespace std;

vector<FileMetadata> FileScanner::scanDirectory(
    const filesystem::path& directoryPath
) const {

    vector<FileMetadata> files;

    // Check whether the directory exists
    if (!filesystem::exists(directoryPath)) {
        throw runtime_error("Directory does not exist.");
    }

    if (!filesystem::is_directory(directoryPath)) {
        throw runtime_error("Provided path is not a directory.");
    }

    // Recursively visit files and subdirectories
    for (const auto& entry :
        filesystem::recursive_directory_iterator(directoryPath)) {

        if (entry.is_regular_file()) {

            filesystem::path filePath = entry.path();

            string fileName = filePath.filename().string();
            uintmax_t fileSize = filesystem::file_size(filePath);

            files.emplace_back(
                fileName,
                filePath,
                fileSize
            );
        }
    }

    return files;
}
