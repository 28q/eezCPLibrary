#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CastleWallMerge.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CastleWallMerge.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct CastleMerge {
    int rooms, largest_before, largest_after;
    std::optional<std::pair<Cell, Cell>> removed;
};
// Wall mask bits W=1,N=2,E=4,S=8; at most one internal wall may be removed.
inline CastleMerge castle_wall_merge(const Matrix &wall) {
    auto [h, w] = detail::shape(wall);
    constexpr int flag[] = {2, 4, 8, 1};
    auto in = [&](int y, int x) { return y >= 0 && x >= 0 && y < h && x < w; };
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            if (wall[i][j] < 0 || wall[i][j] > 15)
                throw std::invalid_argument("bad wall mask");
            for (int d = 0; d < 4; ++d) {
                int r = i + detail::dr[d], c = j + detail::dc[d];
                if (in(r, c) && bool(wall[i][j] & flag[d]) != bool(wall[r][c] & flag[d ^ 2]))
                    throw std::invalid_argument("asymmetric wall");
            }
        }
    std::vector<int> comp(h * w, -1), size;
    CastleMerge out{0, 0, 0, {}};
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (comp[i * w + j] < 0) {
                int k = out.rooms++;
                std::vector<Cell> q{{i, j}};
                comp[i * w + j] = k;
                for (std::size_t z = 0; z < q.size(); ++z) {
                    auto x = q[z];
                    for (int d = 0; d < 4; ++d) {
                        int r = x.r + detail::dr[d], c = x.c + detail::dc[d];
                        if (in(r, c) && !(wall[x.r][x.c] & flag[d]) && comp[r * w + c] < 0) {
                            comp[r * w + c] = k;
                            q.push_back({r, c});
                        }
                    }
                }
                size.push_back(static_cast<int>(q.size()));
                out.largest_before = std::max(out.largest_before, size.back());
            }
    out.largest_after = out.largest_before;
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            for (int d : {1, 2}) {
                int r = i + detail::dr[d], c = j + detail::dc[d];
                if (!in(r, c))
                    continue;
                int a = comp[i * w + j], b = comp[r * w + c];
                if (a != b && size[a] + size[b] > out.largest_after) {
                    out.largest_after = size[a] + size[b];
                    out.removed = std::pair{Cell{i, j}, Cell{r, c}};
                }
            }
    return out;
}
} // namespace eez::daily::board
