#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PortalDieRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PortalDieRoute.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <numeric>
namespace eez::daily {
// Choose a roll 1..die, do not overshoot, then follow all forced portals. Cyclic landings are traps.
inline std::optional<std::vector<int>> portal_die_route(std::span<const int> portal, int die) {
    using namespace transport_detail;
    int n = size(portal.size());
    check(n > 0 && die >= 0 && portal[n - 1] == -1);
    if (n == std::numeric_limits<int>::max())
        throw std::length_error("portal board");
    for (int j : portal)
        check(j >= -1 && j < n);
    std::vector<char> color(n);
    std::vector<int> stop(n, -1), next(std::size_t(n) + 1);
    std::iota(next.begin(), next.end(), 0);
    auto find = [&](int v) {
        while (v != next[v]) {
            next[v] = next[next[v]];
            v = next[v];
        }
        return v;
    };
    for (int i = 0; i < n; ++i)
        if (!color[i]) {
            int v = i;
            std::vector<int> chain;
            while (!color[v]) {
                color[v] = 1;
                chain.push_back(v);
                if (portal[v] < 0)
                    break;
                v = portal[v];
            }
            int goal = portal[v] < 0 ? v : color[v] == 2 ? stop[v] : -1;
            for (int u : chain) {
                stop[u] = goal;
                color[u] = 2;
            }
        }
    std::vector<int> queue{0}, par(n, -1), roll(n);
    par[0] = 0;
    for (std::size_t z = 0; z < queue.size() && par[n - 1] < 0; ++z) {
        int u = queue[z];
        const int end = u + std::min(die, n - 1 - u);
        for (int raw = find(u + 1); raw <= end; raw = find(raw)) {
            int v = stop[raw];
            next[raw] = find(raw + 1);
            if (v >= 0 && par[v] < 0) {
                par[v] = u;
                roll[v] = raw - u;
                queue.push_back(v);
            }
        }
    }
    if (par[n - 1] < 0)
        return std::nullopt;
    std::vector<int> ans;
    for (int z = n - 1; z; z = par[z])
        ans.push_back(roll[z]);
    std::reverse(ans.begin(), ans.end());
    return ans;
}
} // namespace eez::daily
