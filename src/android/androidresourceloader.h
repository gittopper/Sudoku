//
//  androidresourceloader.h
//  SpaceArcade
//
//  Created by Stanislav Fedorov on 09/12/14.
//
//

#ifndef Shader_androidresourceloader_h
#define Shader_androidresourceloader_h

#include <android/asset_manager.h>
#include <android/asset_manager_jni.h>

#include <jni.h>

#include "game/resourceloader.h"

class AndroidResourceLoader : public ResourceLoader {
  public:
    AndroidResourceLoader(AAssetManager* manager);
    virtual std::vector<char> readFile(string filename);
    virtual void setResourcesPath(std::string path);
    virtual void setUserDataPath(std::string user_data_path);
    virtual void saveToUserFile(std::string filename, const std::vector<char>& data);
    virtual std::vector<char> readFromUserFile(std::string filename);

  private:
    std::string resPath_;
    std::string user_data_path_;
    AAssetManager* assetManager_;
};

#endif
