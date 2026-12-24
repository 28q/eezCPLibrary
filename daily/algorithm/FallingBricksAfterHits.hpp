#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingBricksAfterHits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FallingBricksAfterHits.hpp.html
#include "detail/grid_operation_base.inc"
#include <numeric>
namespace eez::daily::board {
struct BrickHitResult {
    std::vector<int> fell;
    Bits final;
};
// Only bricks attached to the top edge through 4-neighbours stay. Initial grid must already be stable.
inline BrickHitResult falling_bricks_after_hits(const Bits &p, const std::vector<Cell> &hits) {
    auto [h, w] = detail::bits(p);
    int N = h * w, roof = N;
    Bits v = p;
    std::vector<bool> restore;
    restore.reserve(hits.size());
    for (auto c : hits) {
        if (c.r < 0 || c.c < 0 || c.r >= h || c.c >= w)
            throw std::invalid_argument("hit outside grid");
        restore.push_back(v[c.r][c.c] == '1');
        v[c.r][c.c] = '0';
    }
    std::vector<int> par(N + 1), sz(N + 1, 1);
    std::iota(par.begin(), par.end(), 0);
    auto root = [&](int x) {
        while (x != par[x]) {
            par[x] = par[par[x]];
            x = par[x];
        }
        return x;
    };
    auto join = [&](int x, int y) {
        x = root(x);
        y = root(y);
        if (x == y)
            return;
        if (sz[x] < sz[y])
            std::swap(x, y);
        par[y] = x;
        sz[x] += sz[y];
    };
    auto add = [&](int i, int j) {
        int k = i * w + j;
        if (!i)
            join(k, roof);
        for (int d = 0; d < 4; ++d) {
            int y = i + detail::dr[d], x = j + detail::dc[d];
            if (y >= 0 && x >= 0 && y < h && x < w && v[y][x] == '1')
                join(k, y * w + x);
        }
    };
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (v[i][j] == '1')
                add(i, j);
    BrickHitResult out{std::vector<int>(hits.size()), v};
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (v[i][j] == '1' && root(i * w + j) != root(roof))
                out.final[i][j] = '0';
    for (std::size_t z = hits.size(); z-- > 0;)
        if (restore[z]) {
            auto c = hits[z];
            int before = sz[root(roof)];
            v[c.r][c.c] = '1';
            add(c.r, c.c);
            int gain = sz[root(roof)] - before;
            out.fell[z] = std::max(0, gain - 1);
        }
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (v[i][j] == '1' && root(i * w + j) != root(roof))
                throw std::invalid_argument("initial board has unsupported bricks");
    return out;
}
} // namespace eez::daily::board
