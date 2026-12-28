#pragma once

#include <game/gameconfig.h>
#include <game/igame.h>
#include <game/overlay.h>
#include <game/resourceloader.h>
#include <rendering/renderer.h>

namespace Game {

class Game : public IGame {
  public:
    Game();

    void setupGame(int w, int h);

    void resize(int w, int h);

    void tap(int x, int y);

    void renderStep();
    void showFrame();
    void setRenderer(std::shared_ptr<Renderer> r) {
        renderer_ = r;
    }
    std::shared_ptr<Renderer> getRenderer() {
        return renderer_;
    }

  private:
    void renderOverlay();

    Overlay overlay_;
    double drag_start_;
    double internal_scale_start_;

    std::shared_ptr<Renderer> renderer_;
};
}  // namespace Game
