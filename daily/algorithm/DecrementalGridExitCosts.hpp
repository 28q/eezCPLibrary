#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecrementalGridExitCosts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DecrementalGridExitCosts.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
class DecrementalGridExitCosts {
    int h_, w_;
    std::vector<int> d_;
    std::vector<bool> occupied_;
    int id(Cell c) const {
        if (c.r < 0 || c.c < 0 || c.r >= h_ || c.c >= w_)
            throw std::out_of_range("exit cost cell");
        return c.r * w_ + c.c;
    }

  public:
    // Initially every cell is occupied. An escape path pays for each occupied cell entered, not the start.
    DecrementalGridExitCosts(int h, int w) : h_(h), w_(w) {
        if (h < 0 || w < 0 || std::int64_t(h) * w > INT32_MAX - 1)
            throw std::length_error("exit grid dimensions");
        d_.resize(h * w);
        occupied_.assign(h * w, true);
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w; ++j)
                d_[i * w + j] = std::min({i, j, h - 1 - i, w - 1 - j});
    }
    int cost(Cell x) const { return d_[id(x)]; }
    std::pair<bool, int> erase(Cell x) {
        int s = id(x), old = d_[s];
        if (!occupied_[s])
            return {false, old};
        occupied_[s] = false;
        std::vector<int> q{s};
        for (std::size_t k = 0; k < q.size(); ++k) {
            int u = q[k], i = u / w_, j = u % w_, v = d_[u] + int(occupied_[u]);
            for (int z = 0; z < 4; ++z) {
                int r = i + detail::dr[z], c = j + detail::dc[z];
                if (r < 0 || c < 0 || r >= h_ || c >= w_)
                    continue;
                int y = r * w_ + c;
                if (d_[y] > v) {
                    d_[y] = v;
                    q.push_back(y);
                }
            }
        }
        return {true, old};
    }
};
} // namespace eez::daily::board
