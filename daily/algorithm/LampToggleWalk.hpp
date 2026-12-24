#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LampToggleWalk.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/LampToggleWalk.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
namespace eez::daily {
// Starting at start does not touch a lamp. Every arrival at a neighbor toggles that lamp.
inline std::optional<std::vector<int>> lamp_toggle_walk(const std::vector<std::vector<int>> &g,
                                                        std::span<const int> p, std::span<const int> q,
                                                        int start, int goal,
                                                        std::size_t budget = 5000000) {
    using namespace transport_detail;
    int n = size(g.size());
    check(p.size() == g.size() && q.size() == g.size() && start >= 0 && start < n && goal >= 0 &&
          goal < n);
    bits(p);
    bits(q);
    for (auto &x : g)
        for (int v : x)
            check(v >= 0 && v < n);
    if (n > 20)
        throw std::length_error("lamp walk vertices");
    int mask = 0;
    for (int i = 0; i < n; ++i)
        mask |= (p[i] ^ q[i]) << i;
    if (!mask && start == goal)
        return std::vector<int>{start};
    int S = (1 << n) * n;
    if (std::size_t(S) > budget)
        throw std::length_error("lamp walk state budget");
    std::vector<int> par(S, -2), queue{start};
    par[start] = -1;
    int terminal = mask * n + goal;
    for (std::size_t i = 0; i < queue.size() && par[terminal] == -2; ++i) {
        int s = queue[i];
        for (int v : g[s % n]) {
            int t = ((s / n) ^ (1 << v)) * n + v;
            if (par[t] == -2) {
                par[t] = s;
                queue.push_back(t);
            }
        }
    }
    if (par[terminal] == -2)
        return std::nullopt;
    std::vector<int> out;
    for (int x = terminal; x != -1; x = par[x])
        out.push_back(x % n);
    std::reverse(out.begin(), out.end());
    return out;
}
} // namespace eez::daily
