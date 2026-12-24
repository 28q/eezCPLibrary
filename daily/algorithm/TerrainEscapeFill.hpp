#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TerrainEscapeFill.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TerrainEscapeFill.hpp.html
#include "detail/grid_operation_base.inc"
#include <tuple>
namespace eez::daily::board {
struct TerrainFill {
    Matrix level;
    std::int64_t volume;
};
// Minimal raises that let water drain to the outside on a path of nonincreasing heights.
inline TerrainFill terrain_escape_fill(const Matrix &z) {
    auto [h, w] = detail::shape(z);
    TerrainFill out{z, 0};
    if (!h || !w)
        return out;
    using Q = std::tuple<std::int32_t, int, int>;
    std::priority_queue<Q, std::vector<Q>, std::greater<Q>> q;
    std::vector<bool> seen(h * w);
    auto push = [&](int i, int j, std::int32_t flood) {
        if (seen[i * w + j])
            return;
        seen[i * w + j] = true;
        auto v = std::max(z[i][j], flood);
        out.level[i][j] = v;
        out.volume += std::int64_t(v) - z[i][j];
        q.emplace(v, i, j);
    };
    for (int i = 0; i < h; ++i) {
        push(i, 0, z[i][0]);
        push(i, w - 1, z[i][w - 1]);
    }
    for (int j = 0; j < w; ++j) {
        push(0, j, z[0][j]);
        push(h - 1, j, z[h - 1][j]);
    }
    while (!q.empty()) {
        auto [v, i, j] = q.top();
        q.pop();
        for (int d = 0; d < 4; ++d) {
            int r = i + detail::dr[d], c = j + detail::dc[d];
            if (r >= 0 && c >= 0 && r < h && c < w)
                push(r, c, v);
        }
    }
    return out;
}
} // namespace eez::daily::board
