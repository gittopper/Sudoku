#pragma once

#include <memory>
#include <string>
#include <vector>

using namespace std;

class ResourceLoader {
  public:
    virtual std::vector<char> readFile(string filename) = 0;
    virtual void saveToUserFile(std::string filename, const std::vector<char>& data) = 0;
    virtual std::vector<char> readFromUserFile(std::string filename) = 0;
    virtual void setResourcesPath(string path) = 0;

    virtual ~ResourceLoader() {}
};
using ResourceLoaderPtr = std::shared_ptr<ResourceLoader>;
