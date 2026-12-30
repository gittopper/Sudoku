#include <game/overlay.h>

#include <algorithm>

namespace Game {

Overlay::Overlay(IGame::GameStateData& game_data) : game_data_(game_data) {}
void Overlay::setup() {
    sudoku_.setResourceManager(game_data_.resource_loader_);
    sudoku_.loadFromDump();
    sudoku_.storePoint();
    sudoku_.actualize();
    auto font_mem_file = game_data_.resource_loader_->readFile("XI20.ttf");
    font_ = std::make_shared<Font>(font_mem_file);
    button_font_ = std::make_shared<Font>(font_mem_file);
    big_font_ = std::make_shared<Font>(font_mem_file);
    small_font_ = std::make_shared<Font>(font_mem_file);
    resize();
}
void Overlay::resize() {
    int w = game_data_.camera_.width();
    int h = game_data_.camera_.height();
    overlay_template_ = std::make_shared<Sprite>(w, h, Color(0, 0, 0, 0));
    overlay_ = std::make_shared<Sprite>(w, h, Color(0, 0, 0, 0));

    font_->setFontSize(game_data_.camera_.width() / 10);
    Color green{255, 255, 255, 255};
    font_->setColor(green);

    int big_numbers_height = 0;
    int text_shift_y = 0;
    for(int i = 1; i <= sudoku_.numDigits(); ++i) {
        auto digit_text= Font::convertToUtf32(std::to_string(i));
        auto digit_rect = font_->getTextRectExperimental(digit_text);
        big_numbers_height = std::max(big_numbers_height, digit_rect.height);
        text_shift_y = std::min(text_shift_y, digit_rect.y);
        digit_rect = font_->getTextRectExperimental(Font::convertToUtf32(" "));
    }
    int padding = game_data_.camera_.height() / 100;
    calcButton_.y = calcButton_.x = padding;
    calcButton_.width = game_data_.camera_.width() / 3;
    int digits_start_x = calcButton_.x + calcButton_.width + 2 * padding;
    int shift_y = padding - text_shift_y + big_numbers_height * 1.5;


    calcButton_.height = shift_y + padding + big_numbers_height * 1.5;
    sudokuRect_.y = calcButton_.height + calcButton_.y + padding;
    //overlay_template_->drawRect(calcButton_.x, calcButton_.y, calcButton_.width, calcButton_.height, Color(255, 255, 0, 255));

    int button_padding = calcButton_.width * 0.05;
    int button_width = (calcButton_.width - 6 * button_padding) / 3;
    int button_height = (calcButton_.height - 4 * button_padding) / 2;

    button_font_->setFontSize(game_data_.camera_.width() / 20);
    button_font_->setColor(Color{200, 200, 200, 255});

    saveButton_.x = calcButton_.x + button_padding;
    saveButton_.width = button_width;
    saveButton_.y = calcButton_.y + button_padding;
    saveButton_.height = button_height;

    loadButton_.x = saveButton_.x + saveButton_.width + button_padding * 2;
    loadButton_.width = button_width;
    loadButton_.y = saveButton_.y;
    loadButton_.height = button_height;

    actButton_.x = loadButton_.x + loadButton_.width + button_padding * 2;
    actButton_.width = button_width;
    actButton_.y = saveButton_.y;
    actButton_.height = button_height;

    backButton_.x = saveButton_.x;
    backButton_.width = button_width;
    backButton_.y = saveButton_.y + saveButton_.height + button_padding * 2;
    backButton_.height = button_height;

    forwardButton_.x = loadButton_.x;
    forwardButton_.width = button_width;
    forwardButton_.y = backButton_.y;
    forwardButton_.height = button_height;

    resetButton_.x = forwardButton_.x + loadButton_.width + button_padding * 2;
    resetButton_.width = button_width;
    resetButton_.y = backButton_.y;
    resetButton_.height = button_height;

    auto drawButton = [this](const Rect2D& rect, const std::string& text) {
        overlay_template_->drawRect(rect.x, rect.y, rect.width, rect.height, Color(50,50, 50, 255));
        auto utf_text= Font::convertToUtf32(text);
        auto text_rect = button_font_->getTextRectExperimental(utf_text);
        button_font_->renderText(*overlay_template_, rect.x + rect.width / 2 - text_rect.width / 2, rect.y, utf_text);
    };
    drawButton(saveButton_, "save");
    drawButton(loadButton_, "load");
    drawButton(actButton_, "act");
    drawButton(backButton_, "<<");
    drawButton(forwardButton_, ">>");
    drawButton(resetButton_, "reset");

    int height = h - sudokuRect_.y;
    float margin = 0.1;
    float sudoku_ratio = float(sudoku_.height()) / sudoku_.width();
    if (height / float(w) > sudoku_ratio) {
        sudokuRect_.x = margin * w;
        sudokuRect_.width = w * (1 - 2 * margin);
        sudokuRect_.height = sudokuRect_.width * sudoku_ratio;
    } else {
        sudokuRect_.height = height * (1 - 2 * margin);
        sudokuRect_.width = sudokuRect_.height / sudoku_ratio;
        sudokuRect_.x = w / 2 - sudokuRect_.width / 2.;
    }
    big_font_->setFontSize(sudokuRect_.width / 5);
    big_font_->setColor(green);
    small_font_->setFontSize(sudokuRect_.width / 17);
    Color gray{5, 5, 5, 255};
    small_font_->setColor(gray);
    float step = float(sudokuRect_.width) / sudoku_.width();
    Color black(0,0,0, 255);
    for(int i = 0; i <= sudoku_.width(); ++i) {
        bool is_separating = sudoku_.width() == 9 && (i % 3 == 0);
        overlay_template_->drawRect(int(sudokuRect_.x + i * step) - (is_separating ? 1 : 0), sudokuRect_.y, is_separating ? 3 : 1, sudokuRect_.height, black);
    }
    for(int i = 0; i <= sudoku_.height(); ++i) {
        bool is_separating = sudoku_.height() == 9 && (i % 3 == 0);
        overlay_template_->drawRect(sudokuRect_.x, int(sudokuRect_.y + i * step) - (is_separating ? 1 : 0), sudokuRect_.width, is_separating ? 3 : 1, black);
    }
    renderDigits(*overlay_template_);
}

void Overlay::renderDigits(Sprite& overlay) {
    int text_width = 0;
    int big_numbers_height = 0;
    int text_shift_y = 0;
    for(int i = 1; i <= sudoku_.numDigits(); ++i) {
        auto digit_text= Font::convertToUtf32(std::to_string(i));
        auto digit_rect = font_->getTextRectExperimental(digit_text);
        big_numbers_height = std::max(big_numbers_height, digit_rect.height);
        text_shift_y = std::min(text_shift_y, digit_rect.y);
        text_width += digit_rect.width + digit_rect.x;
        digit_rect = font_->getTextRectExperimental(Font::convertToUtf32(" "));
        text_width += digit_rect.width + digit_rect.x;
    }
    int padding = game_data_.camera_.height() / 100;
    int digits_start_x = calcButton_.x + calcButton_.width + 2 * padding;
    int shift_y = padding - text_shift_y;
    float oversize = 0.2;
    big_numbers_.clear();
    Color green{255, 255, 255, 255};
    font_->setColor(green);
    int advance = digits_start_x;
    for(int i = 1; i <= sudoku_.numDigits(); ++i) {
        auto digit_text= Font::convertToUtf32(std::to_string(i));
        auto digit_rect = font_->getTextRectExperimental(digit_text);
        font_->renderText(overlay, advance, shift_y, digit_text);
        big_numbers_.push_back(Rect2D{.x = int(advance + digit_rect.x - oversize * digit_rect.width),
                                      .y = int(shift_y + digit_rect.y - oversize * digit_rect.height),
                                      .width = int(digit_rect.width * (1 + 2 * oversize)),
                                      .height = int(digit_rect.height * (1 + 2 * oversize))});
        big_numbers_height = std::max(big_numbers_height, digit_rect.height);
        advance += digit_rect.width + digit_rect.x;
        digit_rect = font_->getTextRectExperimental(Font::convertToUtf32(" "));
        advance += digit_rect.width + digit_rect.x;
    }
    Color red{255, 0, 0, 255};
    font_->setColor(red);

    shift_y = padding - text_shift_y + big_numbers_height * 1.5;
    small_numbers_.clear();
    advance = digits_start_x;
    for(int i = 1; i <= sudoku_.numDigits(); ++i) {
        auto digit_text= Font::convertToUtf32(std::to_string(i));
        auto digit_rect = font_->getTextRectExperimental(digit_text);
        font_->renderText(overlay, advance, shift_y, digit_text);
        small_numbers_.push_back(Rect2D{.x = int(advance + digit_rect.x - oversize * digit_rect.width),
                                        .y = int(shift_y + digit_rect.y - oversize * digit_rect.height),
                                        .width = int(digit_rect.width * (1 + 2 * oversize)),
                                        .height = int(digit_rect.height * (1 + 2 * oversize))});
        big_numbers_height = std::max(big_numbers_height, digit_rect.height);
        advance += digit_rect.width + digit_rect.x;
        digit_rect = font_->getTextRectExperimental(Font::convertToUtf32(" "));
        advance += digit_rect.width + digit_rect.x;
    }
}

void Overlay::tap(int x, int y){
    if (calcButton_.isInside(x, y)) {
        if (saveButton_.isInside(x, y)) {
            sudoku_.storeDump();
            return;
        }
        if (loadButton_.isInside(x, y)) {
            sudoku_.loadFromDump();
            sudoku_.actualize();
            return;
        }
        if (backButton_.isInside(x, y)) {
            sudoku_.backPoint();
            sudoku_.actualize();
            return;
        }
        if (forwardButton_.isInside(x, y)) {
            sudoku_.fowardPoint();
            sudoku_.actualize();
            return;
        }
        if (actButton_.isInside(x, y)) {
            sudoku_.setOneDigit();
            if (actualize_) {
                sudoku_.actualize();
            }
            sudoku_.storePoint();
        }
        if (resetButton_.isInside(x, y)) {
            sudoku_.reset();
            sudoku_.storePoint();
        }
        return;
    }
    bool clicked_digit = false;
    if(sudokuRect_.isInside(x, y))
    {
        float cell_width = float(sudokuRect_.width) / sudoku_.width();
        int new_tapped_x_ = std::clamp(int(float(x - sudokuRect_.x) / cell_width), 0, sudoku_.width() - 1);
        int new_tapped_y_ = std::clamp(int(float(y - sudokuRect_.y) / cell_width), 0, sudoku_.height() - 1);
        if (new_tapped_x_ == tapped_x_ && new_tapped_y_ == tapped_y_) {
            tapped_x_ = -1;
            tapped_y_ = -1;
        }
        else {
            tapped_x_ = new_tapped_x_;
            tapped_y_ = new_tapped_y_;
        }
    }
    for(int i = 0; i < sudoku_.numDigits(); ++i){
        if (big_numbers_[i].isInside(x, y))
        {
            if (tapped_x_ >= 0){
                clicked_digit = true;
                auto& cell = sudoku_.cell(tapped_x_, tapped_y_);
                cell.toggleDigit(i + 1);
                if (!cell.hasDigit()) {
                    for(int p = 1; p < sudoku_.numDigits(); ++p) {
                        cell.insertPossible(p);
                    }
                }
            }
            if (actualize_) {
                sudoku_.actualize();
            }
        }
        if (small_numbers_[i].isInside(x, y))
        {
            if (tapped_x_ >= 0){
                clicked_digit = true;
                sudoku_.cell(tapped_x_, tapped_y_).togglePossible(i + 1);
            }
            if (actualize_) {
                sudoku_.actualize();
            }
        }
    }
    if (not clicked_digit && not sudokuRect_.isInside(x, y))
    {
        tapped_x_ = -1;
        tapped_y_ = -1;
    }
    sudoku_.storePoint();
}

void Overlay::renderOverlay() {
    overlay_->copy(*overlay_template_);
    float cell_width = float(sudokuRect_.width) / sudoku_.width();
    if (tapped_x_ >= 0) {
        Color selection_color(0, 255, 255, 100);
        for(int x = 0; x < int(cell_width); ++x) {
            for(int y = 0; y < int(cell_width); ++y) {
                overlay_->setPixel(sudokuRect_.x + int(tapped_x_* cell_width + x),
                                   sudokuRect_.y + int(tapped_y_* cell_width + y), selection_color);
            }
        }
        auto& tapped_cell = sudoku_.cell(tapped_x_, tapped_y_);
        if(tapped_cell.hasDigit()) {
            const auto& rect = big_numbers_[tapped_cell.digit() - 1];
            overlay_->drawRect(rect.x, rect.y, rect.width, rect.height, selection_color);
        }
        for(auto& p: tapped_cell.possibles()) {
            const auto& rect = small_numbers_[p - 1];
            overlay_->drawRect(rect.x, rect.y, rect.width, rect.height, selection_color);
        }
    }
    renderDigits(*overlay_);
    for(int x = 0; x < sudoku_.width(); ++x) {
        for(int y = 0; y < sudoku_.height(); ++y) {
            auto& cell = sudoku_.cell(x, y);
            if (cell.hasDigit()) {
                auto text = Font::convertToUtf32(std::to_string(cell.digit()));
                auto rect = big_font_->getTextRect(text);
                big_font_->renderText(*overlay_, cell_width * (x + 0.5) - rect.width * 0.5 + sudokuRect_.x,
                                      cell_width * (y + 0.5) - rect.height * 0.5 + sudokuRect_.y, text);
            } else {
                auto possibles = cell.possiblesAsVector();
                int i = 0;
                int row = 0;
                while(i < possibles.size()) {
                    std::string text;
                    Rect2D trect;
                    int padding = cell_width * 0.05;
                    while(i < possibles.size()) {
                        auto wider_text = text + std::to_string(possibles[i]);
                        auto utf_text = Font::convertToUtf32(wider_text);
                        trect = small_font_->getTextRect(utf_text);
                        if (trect.x + trect.width + padding * 2 > cell_width) {
                            break;
                        }
                        text = wider_text;
                        ++i;
                    }
                    small_font_->renderText(*overlay_, cell_width * x + sudokuRect_.x + trect.x + padding,
                                            cell_width * y + row * trect.height + sudokuRect_.y, Font::convertToUtf32(text));
                    ++row;
                }
            }
        }
    }
}
}  // namespace Game
