#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatchThreeCascade.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MatchThreeCascade.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct CascadeResult {
    Matrix stable;
    std::vector<std::vector<Cell>> removed;
};
// Mark all horizontal/vertical same-color runs of length >=3, erase together, then let gravity act.
inline CascadeResult match_three_cascade(Matrix a) {
    auto [h, w] = detail::shape(a);
    for (auto const &row : a)
        for (auto c : row)
            if (c < 0)
                throw std::invalid_argument("negative candy");
    CascadeResult out;
    for (;;) {
        std::vector<bool> hit(h * w);
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w;) {
                int l = j++;
                while (j < w && a[i][j] == a[i][l])
                    ++j;
                if (a[i][l] && j - l >= 3)
                    for (int x = l; x < j; ++x)
                        hit[i * w + x] = true;
            }
        for (int j = 0; j < w; ++j)
            for (int i = 0; i < h;) {
                int t = i++;
                while (i < h && a[i][j] == a[t][j])
                    ++i;
                if (a[t][j] && i - t >= 3)
                    for (int x = t; x < i; ++x)
                        hit[x * w + j] = true;
            }
        std::vector<Cell> cells;
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w; ++j)
                if (hit[i * w + j]) {
                    a[i][j] = 0;
                    cells.push_back({i, j});
                }
        if (cells.empty())
            break;
        out.removed.push_back(std::move(cells));
        for (int j = 0; j < w; ++j) {
            int t = h;
            for (int i = h - 1; i >= 0; --i)
                if (a[i][j])
                    a[--t][j] = a[i][j];
            while (t)
                a[--t][j] = 0;
        }
    }
    out.stable = std::move(a);
    return out;
}
} // namespace eez::daily::board
