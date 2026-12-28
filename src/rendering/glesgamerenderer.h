#pragma once

#include <rendering/glesrenderer.h>

#include <SFML/Graphics/Image.hpp>

namespace Game {
class GLESGameRenderer :
    virtual public GLESRenderer {
  public:
    void drawOverlay(const Sprite& sprite) override;
    void drawOverlay(const sf::Image& sprite) override;
    void drawOverlay(const void* data, int data_width, int data_height);
};
}  // namespace Game
