#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WhiteMonotoneRectangleRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WhiteMonotoneRectangleRoute.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
#include <deque>
namespace eez::daily::board {
struct WhiteRouteFlip {
    Cell first, last;
};
struct WhiteRoutePlan {
    std::vector<Cell> path;
    std::vector<WhiteRouteFlip> flips;
};
inline WhiteRoutePlan white_monotone_rectangle_route(const Bits &g) {
    auto [h, w] = detail::bits(g);
    detail::positive(h, w);
    std::vector<int> dp(h * w), prev(h * w, -1);
    dp[0] = g[0][0] == '1';
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            int v = i * w + j;
            if (!v)
                continue;
            dp[v] = std::numeric_limits<int>::max();
            for (int u : {i ? v - w : -1, j ? v - 1 : -1})
                if (u >= 0) {
                    int cost = dp[u] + (g[u / w][u % w] == '0' && g[i][j] == '1');
                    if (cost < dp[v]) {
                        dp[v] = cost;
                        prev[v] = u;
                    }
                }
        }
    WhiteRoutePlan p;
    for (int v = h * w - 1; v >= 0; v = prev[v])
        p.path.push_back({v / w, v % w});
    std::reverse(p.path.begin(), p.path.end());
    bool active = false;
    for (auto x : p.path) {
        if (g[x.r][x.c] == '1') {
            if (!active)
                p.flips.push_back({x, x});
            else
                p.flips.back().last = x;
            active = true;
        } else
            active = false;
    }
    return p;
}
} // namespace eez::daily::board
