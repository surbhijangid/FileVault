#include "core/FileMetadata.h"

FileMetadata::FileMetadata(
	const string& name,
	const filesystem::path& path,
	uintmax_t size
)
	: fileName(name),
	filePath(path),
	extension(path.extension().string()),
	fileSize(size)
{

}

const string& FileMetadata::getFileName() const {
	return fileName;
}

const filesystem::path& FileMetadata::getFilePath() const {
	return filePath;
}

const string& FileMetadata::getExtension() const {
	return extension;
}

uintmax_t FileMetadata::getFileSize() const {
	return fileSize;
}