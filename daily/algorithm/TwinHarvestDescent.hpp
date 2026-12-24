#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwinHarvestDescent.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwinHarvestDescent.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct TwinHarvest {
    std::int64_t sum;
    std::vector<std::pair<int, int>> col_pairs;
};
inline TwinHarvest twin_harvest_descent(const Matrix &g, int start1, int start2,
                                        std::size_t max_states = 5000000) {
    auto [h, w] = detail::shape(g);
    if (!h || start1 < 0 || start2 < 0 || start1 >= w || start2 >= w)
        throw std::invalid_argument("invalid starting column");
    if (std::size_t(h) * w > max_states / static_cast<std::size_t>(w) ||
        1LL * w * w > std::numeric_limits<int>::max() - 1)
        throw std::length_error("harvest state budget");
    int n = w * w;
    std::vector<signed char> path(std::size_t(h) * n, -1);
    std::vector<std::int64_t> dp(n), next(n);
    auto gain = [&](int i, int a, int b) -> std::int64_t {
        return std::int64_t(g[i][a]) + (a == b ? 0 : g[i][b]);
    };
    for (int a = 0; a < w; ++a)
        for (int b = 0; b < w; ++b)
            dp[a * w + b] = gain(h - 1, a, b);
    for (int i = h - 1; i--;) {
        for (int a = 0; a < w; ++a)
            for (int b = 0; b < w; ++b) {
                int u = a * w + b;
                std::int64_t best = std::numeric_limits<std::int64_t>::min();
                for (int x = std::max(0, a - 1); x <= std::min(w - 1, a + 1); ++x)
                    for (int y = std::max(0, b - 1); y <= std::min(w - 1, b + 1); ++y)
                        if (dp[x * w + y] > best) {
                            best = dp[x * w + y];
                            path[std::size_t(i) * n + u] = 3 * (x - a + 1) + (y - b + 1);
                        }
                next[u] = best + gain(i, a, b);
            }
        dp.swap(next);
    }
    int a = start1, b = start2;
    TwinHarvest out{dp[a * w + b], {}};
    for (int i = 0; i < h; ++i) {
        out.col_pairs.emplace_back(a, b);
        if (i + 1 < h) {
            int d = path[std::size_t(i) * n + a * w + b];
            a += d / 3 - 1;
            b += d % 3 - 1;
        }
    }
    return out;
}
} // namespace eez::daily::board
