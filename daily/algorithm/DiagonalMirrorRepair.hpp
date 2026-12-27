#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiagonalMirrorRepair.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DiagonalMirrorRepair.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
#include <deque>
namespace eez::daily::board {
struct MirrorRepair {
    std::vector<Cell> changed, vertices;
};
inline std::optional<MirrorRepair> diagonal_mirror_repair(const Bits &g, Cell a, Cell b) {
    auto [h, w] = detail::shape(g);
    for (auto &row : g)
        for (char c : row)
            if (c != '/' && c != '\\')
                throw std::invalid_argument("bad mirror");
    if ((std::int64_t(h) + 1) * (w + 1) > std::numeric_limits<int>::max() - 1)
        throw std::length_error("vertex grid");
    auto id = [&](Cell x) {
        if (x.r < 0 || x.r > h || x.c < 0 || x.c > w)
            throw std::invalid_argument("outside corner");
        return x.r * (w + 1) + x.c;
    };
    int st = id(a), dest = id(b), n = (h + 1) * (w + 1);
    std::vector<int> d(n, std::numeric_limits<int>::max()), par(n, -1);
    std::deque<std::pair<int, int>> q{{0, st}};
    d[st] = 0;
    while (!q.empty()) {
        auto [cost, u] = q.front();
        q.pop_front();
        if (d[u] != cost)
            continue;
        int r = u / (w + 1), c = u % (w + 1);
        for (int i : {-1, 1})
            for (int j : {-1, 1}) {
                int v = r + i, t = c + j;
                if (v < 0 || t < 0 || v > h || t > w)
                    continue;
                int to = v * (w + 1) + t;
                int flip = g[std::min(r, v)][std::min(c, t)] != (i == j ? '\\' : '/');
                if (cost + flip < d[to]) {
                    d[to] = cost + flip;
                    par[to] = u;
                    if (flip)
                        q.push_back({d[to], to});
                    else
                        q.push_front({d[to], to});
                }
            }
    }
    if (d[dest] == std::numeric_limits<int>::max())
        return std::nullopt;
    MirrorRepair out;
    for (int v = dest; v >= 0; v = par[v]) {
        out.vertices.push_back({v / (w + 1), v % (w + 1)});
        if (par[v] >= 0 && d[v] > d[par[v]])
            out.changed.push_back(
                {std::min(v / (w + 1), par[v] / (w + 1)), std::min(v % (w + 1), par[v] % (w + 1))});
    }
    std::reverse(out.vertices.begin(), out.vertices.end());
    return out;
}
} // namespace eez::daily::board
