#include <game/game.h>

#include <math.h>

namespace Game {

Game::Game() : overlay_(game_state_) {}

void Game::resize(int w, int h) {
    game_state_.camera_.setViewport(w, h);
    overlay_.resize();
}
void Game::setupGame(int w, int h) {
    game_state_.camera_.setViewport(w, h);
    game_state_.camera_.setInternalWidth(game_state_.config_.internal_width_);
    getRenderer()->setCamera(&game_state_.camera_);
    overlay_.setup();
}

void Game::tap(int x, int y) {
    overlay_.tap(x, y);
}

void Game::renderStep() {
    renderer_->prepareFrame();
    overlay_.renderOverlay();
    if (nullptr != overlay_.overlay_) {
        renderer_->drawOverlay(*overlay_.overlay_);
    }
    renderer_->showFrame();
}

void Game::showFrame() {
    renderer_->showFrame();
}

}  // namespace Game
