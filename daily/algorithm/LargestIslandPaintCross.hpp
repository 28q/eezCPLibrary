#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestIslandPaintCross.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestIslandPaintCross.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct IslandPaintCross {
    int area;
    Cell center;
};
// Paint all cells in one chosen row AND one chosen column. Return the largest obtainable island.
inline IslandPaintCross largest_island_paint_cross(const Bits &p) {
    auto [h, w] = detail::bits(p);
    if (!h || !w)
        return {0, {-1, -1}};
    int n = h * w;
    std::vector<int> rz(h), cz(w);
    std::vector<std::int64_t> row(h + 1), col(w + 1), twice(n);
    std::vector<bool> seen(n);
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            if (p[i][j] == '0') {
                ++rz[i];
                ++cz[j];
                continue;
            }
            if (seen[i * w + j])
                continue;
            int t = i, b = i, l = j, r = j;
            seen[i * w + j] = true;
            std::vector<Cell> q{{i, j}};
            for (std::size_t k = 0; k < q.size(); ++k) {
                auto x = q[k];
                t = std::min(t, x.r);
                b = std::max(b, x.r);
                l = std::min(l, x.c);
                r = std::max(r, x.c);
                for (int d = 0; d < 4; ++d) {
                    int y = x.r + detail::dr[d], z = x.c + detail::dc[d];
                    if (y >= 0 && y < h && z >= 0 && z < w && p[y][z] == '1' && !seen[y * w + z]) {
                        seen[y * w + z] = true;
                        q.push_back({y, z});
                    }
                }
            }
            int size = static_cast<int>(q.size());
            t = std::max(t - 1, 0);
            b = std::min(h - 1, b + 1);
            l = std::max(l - 1, 0);
            r = std::min(w - 1, r + 1);
            row[t] += size;
            row[b + 1] -= size;
            col[l] += size;
            col[r + 1] -= size;
            twice[t * w + l] += size;
            if (b + 1 < h)
                twice[(b + 1) * w + l] -= size;
            if (r + 1 < w)
                twice[t * w + r + 1] -= size;
            if (b + 1 < h && r + 1 < w)
                twice[(b + 1) * w + r + 1] += size;
        }
    for (int i = 1; i < h; ++i)
        row[i] += row[i - 1];
    for (int j = 1; j < w; ++j)
        col[j] += col[j - 1];
    IslandPaintCross out{-1, {0, 0}};
    for (int i = 0; i < h; ++i) {
        std::int64_t acc = 0;
        for (int j = 0; j < w; ++j) {
            int id = i * w + j;
            acc += twice[id];
            twice[id] = acc + (i ? twice[id - w] : 0);
            auto score = row[i] + col[j] - twice[id] + rz[i] + cz[j] - (p[i][j] == '0');
            if (score > out.area)
                out = {static_cast<int>(score), {i, j}};
        }
    }
    return out;
}
} // namespace eez::daily::board
