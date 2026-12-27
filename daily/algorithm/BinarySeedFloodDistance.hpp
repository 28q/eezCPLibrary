#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BinarySeedFloodDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BinarySeedFloodDistance.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
#include <deque>
namespace eez::daily::board {
struct BinarySeedFlood {
    int moves;
    std::vector<int> annexed;
};
inline BinarySeedFlood binary_seed_flood_distance(const Bits &g, Cell p) {
    auto [h, w] = detail::bits(g);
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w)
        throw std::invalid_argument("invalid seed");
    int st = p.r * w + p.c;
    std::deque<std::pair<int, int>> q{{0, st}};
    std::vector<int> d(h * w, std::numeric_limits<int>::max());
    d[st] = 0;
    int last = 0;
    while (!q.empty()) {
        auto [x, u] = q.front();
        q.pop_front();
        if (x != d[u])
            continue;
        last = std::max(last, x);
        for (int i = 0; i < 4; ++i) {
            int r = u / w + detail::dr[i], c = u % w + detail::dc[i];
            if (r < 0 || r >= h || c < 0 || c >= w)
                continue;
            bool flip = g[r][c] != g[u / w][u % w];
            int v = r * w + c;
            if (x + flip < d[v]) {
                d[v] = x + flip;
                if (flip)
                    q.push_back({x + 1, v});
                else
                    q.push_front({x, v});
            }
        }
    }
    std::vector<int> hist(last + 1);
    for (int t : d)
        ++hist[t];
    return {last, hist};
}
} // namespace eez::daily::board
