#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastDryCrossing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LastDryCrossing.hpp.html
#include "detail/grid_operation_base.inc"
#include <numeric>
namespace eez::daily::board {
struct DryCrossing {
    std::size_t prefix;
    std::vector<Cell> path;
};
// Initially dry. Flood (possibly repeated) cells; last prefix allowing top-to-bottom travel.
inline DryCrossing last_dry_crossing(int h, int w, const std::vector<Cell> &flood) {
    if (h <= 0 || w <= 0 || std::int64_t(h) * w > INT32_MAX - 2)
        throw std::invalid_argument("invalid crossing bounds");
    int n = h * w, s = n, t = n + 1;
    std::vector<bool> dry(n, true), first(flood.size());
    for (std::size_t k = 0; k < flood.size(); ++k) {
        auto c = flood[k];
        if (c.r < 0 || c.c < 0 || c.r >= h || c.c >= w)
            throw std::out_of_range("flood coordinate");
        int u = c.r * w + c.c;
        first[k] = dry[u];
        dry[u] = false;
    }
    std::vector<int> par(n + 2), sz(n + 2, 1);
    std::iota(par.begin(), par.end(), 0);
    auto root = [&](int i) {
        while (par[i] != i) {
            par[i] = par[par[i]];
            i = par[i];
        }
        return i;
    };
    auto join = [&](int a, int b) {
        a = root(a);
        b = root(b);
        if (a == b)
            return;
        if (sz[a] < sz[b])
            std::swap(a, b);
        sz[a] += sz[b];
        par[b] = a;
    };
    auto nbr = [&](int u, auto f) {
        int i = u / w, j = u % w;
        for (int d = 0; d < 4; ++d) {
            int r = i + detail::dr[d], c = j + detail::dc[d];
            if (r >= 0 && c >= 0 && r < h && c < w && dry[r * w + c])
                f(r * w + c);
        }
    };
    auto add = [&](int u) {
        if (u < w)
            join(u, s);
        if (u >= n - w)
            join(u, t);
        nbr(u, [&](int v) { join(u, v); });
    };
    for (int i = 0; i < n; ++i)
        if (dry[i])
            add(i);
    std::size_t day = flood.size();
    while (root(s) != root(t)) {
        if (!day)
            throw std::logic_error("empty flood should be passable");
        --day;
        if (first[day]) {
            auto c = flood[day];
            int u = c.r * w + c.c;
            dry[u] = true;
            add(u);
        }
    }
    std::vector<int> prev(n, -1), q;
    for (int j = 0; j < w; ++j)
        if (dry[j]) {
            prev[j] = j;
            q.push_back(j);
        }
    int last = -1;
    for (std::size_t k = 0; k < q.size(); ++k) {
        auto u = q[k];
        if (u >= n - w) {
            last = u;
            break;
        }
        nbr(u, [&](int v) {
            if (prev[v] < 0) {
                prev[v] = u;
                q.push_back(v);
            }
        });
    }
    DryCrossing out{day, {}};
    for (int x = last;; x = prev[x]) {
        out.path.push_back({x / w, x % w});
        if (x == prev[x])
            break;
    }
    std::reverse(out.path.begin(), out.path.end());
    return out;
}
} // namespace eez::daily::board
