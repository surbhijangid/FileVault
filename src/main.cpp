#include <iostream>
#include <filesystem>
#include <exception>

#include "indexing/FileScanner.h"

using namespace std;

int main(int argc, char* argv[]) {

    if (argc < 2) {
        cout << "Usage: FileVault <directory_path>\n";
        return 1;
    }

    try {
        filesystem::path directoryPath = argv[1];

        FileScanner scanner;

        vector<FileMetadata> files =
            scanner.scanDirectory(directoryPath);

        cout << "\nFiles discovered: " << files.size() << "\n\n";

        for (const auto& file : files) {
            cout << "Name: " << file.getFileName() << '\n';
            cout << "Path: " << file.getFilePath().string() << '\n';
            cout << "Extension: " << file.getExtension() << '\n';
            cout << "Size: " << file.getFileSize() << " bytes\n";
            cout << "-----------------------------\n";
        }
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
