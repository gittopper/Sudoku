#include <game/sudoku.h>

namespace Game {

void Box2DInt::update(int x, int y) {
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

void SudokuCell::togglePossible(int p) {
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
void SudokuCell::toggleDigit(int d) {
    if(digit_ == d) {
        digit_ = 0;
        return;
    }
    if (hasPossible(d)) {
        setDigit(d);
    }
}

bool SudokuCell::cleanPossible(int d) {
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

void Sudoku::init(int w, int h)
{
    width_ = w;
    height_ = h;
    cells_.clear();
    cells_.resize(width_ * height_);
    fill();
}

void Sudoku::fill() {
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

bool Sudoku::cleanAround(int x, int y, int d) {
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

std::vector<char> Sudoku::dump() const {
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
void Sudoku::load(std::vector<char> file) {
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
void Sudoku::storeDump() {
    resource_loader_->saveToUserFile("sudoku.state", dump());
}
void Sudoku::loadFromDump() {
    auto data = resource_loader_->readFromUserFile("sudoku.state");
    if (data.empty()) {
        return;
    }
    load(data);
}
void Sudoku::storePoint() {
    auto state = dump();
    if(states_.empty() || state != (state_ < 0 ? states_.back() : states_[state_])) {
        if (state_ >= 0) {
            states_.resize(state_ + 1);
        }
        states_.push_back(state);
        state_ = -1;
    }
}
void Sudoku::backPoint() {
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
void Sudoku::fowardPoint() {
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

void Sudoku::actualize() {
    fill();
    for(int x = 0; x < width_; ++x){
        for(int y = 0; y < height_; ++y){
            auto& c = cell(x, y);
            if(c.hasDigit()) {
                cleanAround(x, y, c.digit());
            }
        }
    }
    actualizeAllBlocks();
}

bool Sudoku::tryToSetOneDigit() {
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

void Sudoku::greedySet() {
    bool cleaned;
    do {
        cleaned = false;
        cleaned |= tryToSetOneDigit();
        cleaned |= actualizeAllBlocks();
    } while(cleaned);
}

bool Sudoku::actualizeAllBlocks() {
    bool cleaned = false;
    for(int x = 0; x < 3; ++x) {
        for(int y = 0; y < 3; ++y) {
            cleaned |= actualizeBlock(x, y);
        }
    }
    return cleaned;
}

bool Sudoku::actualizeBlock(int i, int j) {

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
    cleaned |= actualizePairs2(digits);
    //cleaned |= actualizePairs3(digits);
    return cleaned;
}

bool Sudoku::actualizePairs2(const  std::map<int, std::vector<CellInfo>>& digits) {
    std::set<int> cells;
    bool cleaned = false;
    auto modify2=[&cleaned](SudokuCell& c, const std::set<int>& possibles) {
        std::set<int> new_possibles;
        for(auto p: c.possibles()) {
            if (possibles.find(p) != possibles.end()) {
                new_possibles.insert(p);
            }
        }
        cleaned |= c.possibles().size() != new_possibles.size();
        c.setPossibles(new_possibles);
    };
    for(const auto& [p1, v1]: digits) {
        if(v1.size() != 2) {
            continue;
        }
        for(const auto& [p2, v2]: digits) {
            if(v2.size() != 2 || p1 == p2) {
                continue;
            }
            cells.clear();
            cells.insert(idx(v1[0].x, v1[0].y));
            cells.insert(idx(v1[1].x, v1[1].y));
            cells.insert(idx(v2[0].x, v2[0].y));
            cells.insert(idx(v2[1].x, v2[1].y));
            if(cells.size() == 2) {
                std::set<int> possibles{p1, p2};
                modify2(*v1[0].c, possibles);
                modify2(*v1[1].c, possibles);
                modify2(*v2[0].c, possibles);
                modify2(*v2[1].c, possibles);
            }
        }
    }
    return cleaned;
}

bool Sudoku::actualizePairs3(const  std::map<int, std::vector<CellInfo>>& digits) {
    std::set<int> cells;
    bool cleaned = false;
    auto modify3=[&cleaned](SudokuCell& c, const std::set<int>& possibles) {
        std::set<int> new_possibles;
        for(auto p: c.possibles()) {
            if (possibles.find(p) != possibles.end()) {
                new_possibles.insert(p);
            }
        }
        cleaned |= c.possibles().size() != new_possibles.size();
        c.setPossibles(new_possibles);
    };
    for(const auto& [p1, v1]: digits) {
        if(not (v1.size() > 1 && v1.size() <= 3)) {
            continue;
        }
        for(const auto& [p2, v2]: digits) {
            if(not (v2.size() > 1 && v2.size() <= 3) || p1 == p2) {
                continue;
            }
            for(const auto& [p3, v3]: digits) {
                if(not (v3.size() > 1 && v3.size() <= 3) || p1 == p3 || p2 == p3 ) {
                    continue;
                }
                cells.clear();
                cells.insert(idx(v1[0].x, v1[0].y));
                cells.insert(idx(v1[1].x, v1[1].y));
                cells.insert(idx(v2[0].x, v2[0].y));
                cells.insert(idx(v2[1].x, v2[1].y));
                cells.insert(idx(v3[0].x, v3[0].y));
                cells.insert(idx(v3[1].x, v3[1].y));
                if(cells.size() == 3) {
                    std::set<int> possibles{p1, p2, p3};
                    modify3(*v1[0].c, possibles);
                    modify3(*v1[1].c, possibles);
                    modify3(*v2[0].c, possibles);
                    modify3(*v2[1].c, possibles);
                    modify3(*v3[0].c, possibles);
                    modify3(*v3[1].c, possibles);
                }
            }
        }
    }
    return cleaned;
}

}
