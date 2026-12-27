#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborSignMaximum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborSignMaximum.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct SignPair {
    Cell first, second;
};
struct NeighborSignPlan {
    std::int64_t sum;
    std::vector<SignPair> steps;
};
inline NeighborSignPlan neighbor_sign_maximum(const Matrix &g) {
    auto [h, w] = detail::shape(g);
    if (!h || !w)
        return {0, {}};
    int parity = 0, least = 0;
    std::int64_t total = 0, minimum = std::numeric_limits<std::int64_t>::max();
    std::vector<char> need(h * w);
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            std::int64_t x = g[i][j], m = x < 0 ? -x : x;
            total += m;
            int v = i * w + j;
            need[v] = x < 0;
            parity ^= need[v];
            if (m < minimum) {
                minimum = m;
                least = v;
            }
        }
    if (parity) {
        need[least] ^= 1;
        total -= 2 * minimum;
    }
    NeighborSignPlan z{total, {}};
    for (int v = h * w - 1; v; --v)
        if (need[v]) {
            int u = v % w ? v - 1 : v - w;
            z.steps.push_back({{v / w, v % w}, {u / w, u % w}});
            need[u] ^= 1;
        }
    return z;
}
} // namespace eez::daily::board
