#pragma once

#include <game/font.h>
#include <game/igame.h>
#include <game/sprite.h>

#include <memory>

#include <game/sudoku.h>

#include <SFML/Graphics/Font.hpp>

namespace Game {

class Overlay {
  public:
    std::shared_ptr<Sprite> overlay_;
    Overlay(IGame::GameStateData& game_data);
    void setup();
    void resize();
    void tap(int x, int y);
    void renderOverlay();

  private:
    void renderDigits(Sprite& overlay);

    IGame::GameStateData& game_data_;
    std::shared_ptr<Sprite> overlay_template_;
    std::shared_ptr<ResourceLoader> resource_loader_;
    std::shared_ptr<Font> font_;
    std::shared_ptr<Font> button_font_;
    std::shared_ptr<Font> big_font_;
    std::shared_ptr<Font> small_font_;
    std::vector<Rect2D> big_numbers_;
    std::vector<Rect2D> small_numbers_;
    Rect2D sudokuRect_;
    Rect2D calcButton_;
    Rect2D saveButton_, loadButton_;
    Rect2D forwardButton_, backButton_;
    Rect2D actButton_, resetButton_;
    int tapped_x_ = -1, tapped_y_ = -1;
    Sudoku sudoku_ = Sudoku(9, 9, 9);
};
}  // namespace Game
