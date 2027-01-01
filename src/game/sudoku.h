#pragma once

#include <set>
#include <map>
#include <sstream>
#include <vector>
#include <memory>

#include <game/resourceloader.h>

namespace Game {

struct Box2DInt {
    int min_x = 1;
    int min_y = 1;
    int max_x = -1;
    int max_y = -1;
    bool isInitialized() const {
        return min_x <= max_x && min_y <= max_y;
    }
    void update(int x, int y);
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
    bool cleanPossible(int d);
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
    void togglePossible(int p);
    void toggleDigit(int d);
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
    void actualize();
    bool tryToSetOneDigit();
    void greedySet();
    std::vector<char> dump() const;
    void load(std::vector<char> file);
    void storeDump();
    void loadFromDump();
    void storePoint();
    void backPoint();
    void fowardPoint();
    void setResourceManager(std::shared_ptr<ResourceLoader> resource_loader) {
        resource_loader_ = resource_loader;
    }
    void reset() {
        init(width(), height());
    }
private:
    void init(int w, int h);
    void resetAllPossibles();
    bool cleanAround(int x, int y, int d);
    bool actualizeAllBlocks();
    void excludeOnePossibles();
    bool actualizeBlock(int i, int j);
    std::set<int> get3x3NonDigits(int i, int j);
    std::set<int> get9x1NonDigits(int x) const;
    std::set<int> get1x9NonDigits(int y) const;
    bool narrowBlock(const std::set<int>& idxs);

    struct CellInfo{
        int x;
        int y;
        SudokuCell* c;
    };

    std::map<int, std::vector<CellInfo>> getPossiblesForBlock(int i, int j);
    bool cleanNarrowPossibles(int p , const std::vector<CellInfo>& v);
    bool actualizePairs2(const  std::map<int, std::vector<CellInfo>>& digits);
    bool actualizePairs3(const  std::map<int, std::vector<CellInfo>>& digits);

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
};

}
