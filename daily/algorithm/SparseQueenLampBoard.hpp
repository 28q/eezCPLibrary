#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseQueenLampBoard.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseQueenLampBoard.hpp.html
#include "detail/grid_operation_base.inc"
#include <set>
namespace eez::daily::board {
class SparseQueenLampBoard {
    int n_;
    std::set<std::pair<int, int>> active_;
    std::map<std::int64_t, std::int64_t> row_, col_, plus_, minus_;
    bool in(Cell x) const { return x.r >= 0 && x.c >= 0 && x.r < n_ && x.c < n_; }
    void valid(Cell x) const {
        if (!in(x))
            throw std::out_of_range("lamp cell");
    }
    void counts(Cell x, int delta) {
        auto set = [&](auto &m, std::int64_t k) {
            auto &v = m[k];
            v += delta;
            if (!v)
                m.erase(k);
        };
        set(row_, x.r);
        set(col_, x.c);
        set(plus_, std::int64_t(x.r) + x.c);
        set(minus_, std::int64_t(x.r) - x.c);
    }

  public:
    explicit SparseQueenLampBoard(int n) : n_(n) {
        if (n < 0)
            throw std::invalid_argument("negative lamp board");
    }
    bool enable(Cell x) {
        valid(x);
        if (!active_.emplace(x.r, x.c).second)
            return false;
        counts(x, 1);
        return true;
    }
    bool disable(Cell x) {
        valid(x);
        if (!active_.erase({x.r, x.c}))
            return false;
        counts(x, -1);
        return true;
    }
    bool lit(Cell x) const {
        valid(x);
        return row_.contains(x.r) || col_.contains(x.c) || plus_.contains(std::int64_t(x.r) + x.c) ||
               minus_.contains(std::int64_t(x.r) - x.c);
    }
    bool query_and_extinguish(Cell x) {
        bool b = lit(x);
        for (int dr = -1; dr <= 1; ++dr)
            for (int dc = -1; dc <= 1; ++dc) {
                Cell y{x.r + dr, x.c + dc};
                if (in(y))
                    disable(y);
            }
        return b;
    }
};
} // namespace eez::daily::board
