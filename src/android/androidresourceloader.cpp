#include "android/androidresourceloader.h"

using namespace std;

AndroidResourceLoader::AndroidResourceLoader(AAssetManager* manager)
    : assetManager_(manager) {}
std::vector<char> AndroidResourceLoader::readFile(std::string filename) {
    AAssetDir* assetDir =
        AAssetManager_openDir(assetManager_, resPath_.c_str());
    if (!assetDir) {
        return {};
    }

    AAsset* asset =
        AAssetManager_open(assetManager_, filename.c_str(), AASSET_MODE_BUFFER);
    if (asset == nullptr) {
        return {};
    }
    long length = AAsset_getLength(asset);

    std::vector<char> buffer(length);
    long offset = 0;
    long readed = 0;
    while ((readed = AAsset_read(asset, buffer.data() + offset, length - offset)) >
           0) {
        offset += readed;
    }

    AAsset_close(asset);
    AAssetDir_close(assetDir);

    return buffer;
}
void AndroidResourceLoader::setResourcesPath(string path) { resPath_ = path; }
void AndroidResourceLoader::setUserDataPath(string user_data_path) { user_data_path_ = user_data_path + "/"; }

std::vector<char> AndroidResourceLoader::readFromUserFile(string filename) {
    string filePath = user_data_path_ + filename;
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

void AndroidResourceLoader::saveToUserFile(std::string filename, const std::vector<char>& data) {
    std::string filePath = user_data_path_ + filename;

    FILE* file = fopen(filePath.c_str(), "w");
    if (file == nullptr) {
        return;
    }
    size_t bytesWritten = fwrite(data.data(), sizeof(char), data.size(), file);
    fclose(file);
}
