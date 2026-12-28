#include "fileresourceloader.h"

#include <cstring>

std::vector<char> FileResourceLoader::readFile(string filename) {
    string filePath = resourcesPath_ + filename;
    FILE* fin = fopen(filePath.c_str(), "ra");
    if (fin == nullptr) {
        return {};
    }

    fseek(fin, 0L, SEEK_END);
    long sz = ftell(fin);
    fseek(fin, 0L, SEEK_SET);

    std::vector<char> buffer(sz);

    fread(buffer.data(), 1, sz, fin);

    fclose(fin);
    return buffer;
}

void FileResourceLoader::saveToUserFile(std::string filename, const std::vector<char>& data) {
    std::string filePath = resourcesPath_ + filename;

    FILE* file = fopen(filePath.c_str(), "w");
    if (file == nullptr) {
        return;
    }
    size_t bytesWritten = fwrite(data.data(), sizeof(char), data.size(), file);
    fclose(file);
}

std::vector<char> FileResourceLoader::readFromUserFile(std::string filename) {
    return readFile(filename);
}

void FileResourceLoader::setResourcesPath(string path) {
    resourcesPath_ = path;
}
