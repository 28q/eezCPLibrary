#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IslandBridgeFill.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IslandBridgeFill.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
// Exactly two four-connected islands. Flip a minimum number of sea cells to connect them.
inline std::vector<Cell> island_bridge_fill(const Bits &p) {
    auto [h, w] = detail::bits(p);
    std::vector<int> land(h * w, -1);
    int groups = 0;
    std::vector<int> q;
    auto nbr = [&](int x, auto f) {
        int i = x / w, j = x % w;
        for (int d = 0; d < 4; ++d) {
            int r = i + detail::dr[d], c = j + detail::dc[d];
            if (r >= 0 && c >= 0 && r < h && c < w)
                f(r * w + c);
        }
    };
    for (int x = 0; x < h * w; ++x)
        if (p[x / w][x % w] == '1' && land[x] < 0) {
            int g = groups++;
            std::vector<int> v{x};
            land[x] = g;
            for (std::size_t i = 0; i < v.size(); ++i)
                nbr(v[i], [&](int y) {
                    if (p[y / w][y % w] == '1' && land[y] < 0) {
                        land[y] = g;
                        v.push_back(y);
                    }
                });
            if (!g)
                q = std::move(v);
        }
    if (groups != 2)
        throw std::invalid_argument("bridge requires exactly two islands");
    std::vector<int> par(h * w, -1);
    for (int x : q)
        par[x] = x;
    int end = -1;
    for (std::size_t i = 0; i < q.size() && end < 0; ++i) {
        int x = q[i];
        nbr(x, [&](int y) {
            if (land[y] == 1) {
                end = x;
                return;
            }
            if (par[y] < 0) {
                par[y] = x;
                q.push_back(y);
            }
        });
    }
    std::vector<Cell> ans;
    for (int v = end; land[v] != 0; v = par[v])
        ans.push_back({v / w, v % w});
    std::reverse(ans.begin(), ans.end());
    return ans;
}
} // namespace eez::daily::board
