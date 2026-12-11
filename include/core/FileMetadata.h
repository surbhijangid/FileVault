#ifndef FILE_METADATA_H
#define FILE_METADATA_H

#include <string>
#include <filesystem>
#include <cstdint>

using namespace std;

class FileMetadata {
private:
	string fileName;
	filesystem::path filePath;
	std::string extension;
	uintmax_t fileSize;

public:
	FileMetadata(
		const string& name,
		const filesystem::path& path,
		uintmax_t size
	);

	const string& getFileName() const;
	const filesystem::path& getFilePath() const;
	const string& getExtension() const;
	uintmax_t getFileSize() const;

};

#endif