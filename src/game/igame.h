#pragma once

#include <game/camera.h>
#include <game/gameconfig.h>
#include <game/isoundplayer.h>
#include <game/resourceloader.h>

#include <memory>

namespace Game {

class IGame {
  public:
    struct GameStateData {
        Camera camera_;
        GameConfig config_;
        std::shared_ptr<ISoundPlayer> player_;
        std::shared_ptr<ResourceLoader> resource_loader_;
    };

    virtual ~IGame() {}
    GameStateData game_state_;
};

}  // namespace Game
