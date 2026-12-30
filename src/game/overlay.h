#pragma once

#include <game/font.h>
#include <game/igame.h>
#include <game/sprite.h>

#include <memory>
#include <set>
#include <map>
#include <sstream>

#include <SFML/Graphics/Font.hpp>

namespace Game {

struct Box2DInt {
    int min_x = 1;
    int min_y = 1;
    int max_x = -1;
    int max_y = -1;
    bool isInitialized() const {
        return min_x <= max_x && min_y <= max_y;
    }
    void update(int x, int y) {
        if (!isInitialized()) {
            min_x= max_x = x;
            min_y = max_y = y;
            return;
        }
        min_x = std::min(min_x, x);
        min_y = std::min(min_y, y);
        max_x = std::max(max_x, x);
        max_y = std::max(max_y, y);
    }
    int width() const {
        return max_x - min_x + 1;
    }
    int height() const {
        return max_y - min_y + 1;
    }
};

struct SudokuCell {
    int digit() const {
        return digit_;
    }
    void setDigit(int d) {
        digit_ = d;
        possibles_ = {digit_};
    }
    bool hasDigit() const {
        return digit_ > 0;
    }
    bool cleanPossible(int d) {
        if(hasDigit()) {
            return false;
        }
        auto it = possibles_.find(d);
        if (it != possibles_.end()) {
            possibles_.erase(it);
            return true;
        }
        return false;
    }
    bool hasPossible(int p) const {
        auto it = possibles_.find(p);
        return it != possibles_.end();
    }
    void insertPossible(int p) {
        possibles_.insert(p);
    }
    void setPossibles(const std::set<int>& possibles) {
        possibles_ = possibles;
    }
    const std::set<int>& possibles() const {
        return possibles_;
    }
    std::vector<int> possiblesAsVector() const {
        return std::vector<int>{possibles_.begin(), possibles_.end()};
    }
    void togglePossible(int p) {
        if(hasDigit()) {
            return;
        }
        auto it = possibles_.find(p);
        if (it == possibles_.end()) {
            possibles_.insert(p);
        }else {
            possibles_.erase(it);
            if (possibles_.empty()) {
                bool bug = true;
            }
        }
    }
    void toggleDigit(int d) {
        if(digit_ == d) {
            digit_ = 0;
            return;
        }
        if (hasPossible(d)) {
            setDigit(d);
        }
    }
private:
    int digit_ = 0;
    std::set<int> possibles_;
};

struct Sudoku {
    Sudoku(int n, int w, int h): num_digits_(n){
        init(w, h);
    }
    int numDigits() const {
        return num_digits_;
    }
    int width() const {
        return width_;
    }
    int height() const {
        return height_;
    }
    SudokuCell& cell(int x, int y) {
        return cells_[idx(x, y)];
    }
    const SudokuCell& cell(int x, int y) const {
        return cells_[idx(x, y)];
    }
    void fill() {
        for(int i = 1; i <= num_digits_; ++i) {
            all_possibles_.insert(i);
        }
        for(int x = 0; x < width_; ++x){
            for(int y = 0; y < height_; ++y){
                auto& c = cell(x, y);
                if (!c.hasDigit()) {
                    c.setPossibles(all_possibles_);
                }
            }
        }
    }
    bool cleanAround(int x, int y, int d) {
        bool cleaned = false;
        for(int xx = 0; xx < width_; ++xx) {
            if (xx != x) {
                cleaned |= cell(xx, y).cleanPossible(d);
            }
        }
        for(int yy = 0; yy < height_; ++yy) {
            if (yy != y) {
                cleaned |= cell(x, yy).cleanPossible(d);
            }
        }
        int xx = x / 3;
        int yy = y / 3;
        for(int xxx = xx * 3; xxx < (xx + 1) * 3; ++xxx) {
            for(int yyy = yy * 3; yyy < (yy + 1) * 3; ++yyy) {
                if (!(xxx == x && yyy == y)) {
                    cleaned |= cell(xxx, yyy).cleanPossible(d);
                }
            }
        }
        return cleaned;
    }
    void actualize() {
        fill();
        for(int x = 0; x < width_; ++x){
            for(int y = 0; y < height_; ++y){
                auto& c = cell(x, y);
                if(c.hasDigit()) {
                    cleanAround(x, y, c.digit());
                }
            }
        }
        bool cleaned = false;
        do {
            cleaned = false;
            for(int x = 0; x < 3; ++x) {
                for(int y = 0; y < 3; ++y) {
                    cleaned |= analyzeBlock(x, y);
                }
            }
        } while(cleaned);
        //fixDigit();
    }
    void setOneDigit() {
        for(int x = 0; x < numDigits(); ++x) {
            for(int y = 0; y < numDigits(); ++y) {
                auto& c = cell(x, y);
                if(!c.hasDigit() && c.possibles().size() == 1) {
                    c.setDigit(*c.possibles().begin());
                    cleanAround(x, y, c.digit());
                }
            }
        }
    }
    std::vector<char> dump() const {
        std::stringstream s;
        s << numDigits() << "\n";
        s << width() << "\n";
        s << height() << "\n";
        for(int y = 0; y < height(); ++y) {
            for(int x = 0; x < height(); ++x) {
                auto& c = cell(x, y);
                s << (c.hasDigit() ? std::to_string(c.digit()) : "X");
            }
            s << "\n";
        }
        auto ss = s.str();
        std::vector<char> data(ss.begin(), ss.end());
        return data;
    }
    void load(std::vector<char> file) {
        std::string data(file.begin(), file.end());
        std::stringstream s(data);
        s >> num_digits_;
        s >> width_;
        s >> height_;
        init(width_, height_);
        char str_digit;
        for(int y = 0; y < height(); ++y) {
            for(int x = 0; x < height(); ++x) {
                auto& c = cell(x, y);
                s >> str_digit;
                if (str_digit != 'X') {
                    std::string ss;
                    ss += str_digit;
                    c.setDigit(std::stoi(ss));
                }
            }
        }
    }
    void storeDump() {
        resource_loader_->saveToUserFile("sudoku.state", dump());
    }
    void loadFromDump() {
        auto data = resource_loader_->readFromUserFile("sudoku.state");
        if (data.empty()) {
            return;
        }
        load(data);
    }
    void storePoint() {
        auto state = dump();
        if(states_.empty() || state != (state_ < 0 ? states_.back() : states_[state_])) {
            if (state_ >= 0) {
                states_.resize(state_ + 1);
            }
            states_.push_back(state);
            state_ = -1;
        }
    }
    void backPoint() {
        if (states_.empty()) {
            return;
        }
        if (state_ < 0) {
            state_ = states_.size() - 2;
            if (states_.size() > 1) {
                state_ = states_.size() - 2;
            } else {
                state_ = 0;
            }
        } else if (state_ > 0) {
            --state_;
        }
        load(states_[state_]);
    }
    void fowardPoint() {
        if (state_ < 0) {
            return;
        }
        if (state_ >= states_.size() - 1) {
            state_ = -1;
            return;
        }
        ++state_;
        load(states_[state_]);
    }
    void setResourceManager(std::shared_ptr<ResourceLoader> resource_loader) {
        resource_loader_ = resource_loader;
    }
    void reset() {
        init(width(), height());
    }
private:
    bool fixDigit() {
        for(int x = 0; x < width_; ++x){
            for(int y = 0; y < height_; ++y){
                auto& c = cell(x, y);
                if(!c.hasDigit() && c.possibles().size() == 1) {
                    c.setDigit(*c.possibles().begin());
                    cleanAround(x, y, *c.possibles().begin());
                    return true;
                }
            }
        }
        return false;
    }
    bool analyzeBlock(int i, int j) {
        struct CellInfo{
            int x;
            int y;
            SudokuCell* c;
        };
        std::map<int, std::vector<CellInfo>> digits;
        for(int x = 0; x < 3; ++x) {
            auto xx = x + i * 3;
            for(int y = 0; y < 3; ++y) {
                auto yy = y + j * 3;
                auto& c = cell(xx, yy);
                for(auto p : c.possibles()) {
                    auto it = digits.find(p);
                    if (it == digits.end()) {
                        digits[p] = {CellInfo{xx, yy, &c}};
                    } else {
                        digits[p].push_back(CellInfo{xx, yy, &c});
                    }
                }
            }
        }
        bool cleaned = false;
        for(auto& [p, v]: digits) {
            if (v.size() == 1) {
                auto& vv = v[0];
                if (!vv.c->hasDigit()) {
                    cleaned = true;
                    vv.c->setDigit(p);
                    vv.c->setPossibles({p});
                }
                cleaned |= cleanAround(vv.x, vv.y, p);
            }
            if (v.size() > 1 && v.size() <= 3) {
                Box2DInt bbox;
                for(auto& vv: v) {
                    bbox.update(vv.x, vv.y);
                }
                if (bbox.width() == 1) {
                    int yy = bbox.min_y / 3;
                    for(int y = 0; y < numDigits(); ++y) {
                        if (y / 3 != yy) {
                            cleaned |= cell(bbox.min_x, y).cleanPossible(p);
                        }
                    }
                }
                if (bbox.height() == 1) {
                    int xx = bbox.min_x / 3;
                    for(int x = 0; x < numDigits(); ++x) {
                        if (x / 3 != xx) {
                            cleaned |= cell(x, bbox.min_y).cleanPossible(p);
                        }
                    }
                }
            }
        }
        return cleaned;
    }
    std::vector<std::vector<char>> states_;
    int state_ = -1;
    std::shared_ptr<ResourceLoader> resource_loader_;
    std::set<int> all_possibles_;
    std::vector<SudokuCell> cells_;
    int idx(int x, int y) const {
        return y * width_ + x;
    }
    int width_;
    int height_;
    int num_digits_;
    void init(int w, int h)
    {
        width_ = w;
        height_ = h;
        cells_.clear();
        cells_.resize(width_ * height_);
        fill();
    }
};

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
    bool actualize_ = true;
};
}  // namespace Game
