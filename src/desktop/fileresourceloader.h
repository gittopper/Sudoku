#pragma once

#include <game/resourceloader.h>

class FileResourceLoader : public ResourceLoader {
  public:
    virtual std::vector<char> readFile(std::string filename);
    virtual void saveToUserFile(std::string filename, const std::vector<char>& data);
    virtual std::vector<char> readFromUserFile(std::string filename);
    virtual void setResourcesPath(std::string path);

  private:
    std::string resourcesPath_;
};
