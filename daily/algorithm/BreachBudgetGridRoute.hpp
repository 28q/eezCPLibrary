#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BreachBudgetGridRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BreachBudgetGridRoute.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct BreachRoute {
    std::vector<Cell> path, removed;
};
// Shortest four-neighbour route after permanently removing up to k wall cells. Endpoints initially open.
inline std::optional<BreachRoute> breach_budget_grid_route(const Bits &p, Cell s, Cell t, int k) {
    auto [h, w] = detail::bits(p);
    auto in = [&](Cell c) { return c.r >= 0 && c.c >= 0 && c.r < h && c.c < w; };
    if (k < 0 || !in(s) || !in(t) || p[s.r][s.c] != '0' || p[t.r][t.c] != '0')
        throw std::invalid_argument("wall budget or endpoints");
    k = std::min(k, h * w);
    struct Node {
        Cell x;
        int left;
        std::size_t par;
    };
    std::vector<Node> q{{s, k, 0}};
    std::vector<int> best(h * w, -1);
    best[s.r * w + s.c] = k;
    for (std::size_t i = 0; i < q.size(); ++i) {
        auto u = q[i];
        if (u.x == t) {
            BreachRoute out;
            for (std::size_t z = i;; z = q[z].par) {
                auto c = q[z].x;
                out.path.push_back(c);
                if (p[c.r][c.c] == '1')
                    out.removed.push_back(c);
                if (!z)
                    break;
            }
            std::reverse(out.path.begin(), out.path.end());
            std::reverse(out.removed.begin(), out.removed.end());
            return out;
        }
        for (int d = 0; d < 4; ++d) {
            Cell v{u.x.r + detail::dr[d], u.x.c + detail::dc[d]};
            if (!in(v))
                continue;
            int r = u.left - (p[v.r][v.c] - '0'), id = v.r * w + v.c;
            if (r <= best[id])
                continue;
            best[id] = r;
            q.push_back({v, r, i});
        }
    }
    return {};
}
} // namespace eez::daily::board
