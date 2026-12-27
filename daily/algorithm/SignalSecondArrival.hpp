#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignalSecondArrival.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/SignalSecondArrival.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
// Directed adjacency accepted. A nonempty walk may revisit either endpoint.
inline std::optional<std::uint64_t> signal_second_arrival(const std::vector<std::vector<int>> &g,
                                                          int start, int goal, std::uint64_t travel,
                                                          std::uint64_t phase) {
    using namespace transport_detail;
    int n = size(g.size());
    check(0 <= start && start < n && 0 <= goal && goal < n && travel && phase);
    for (auto &x : g)
        for (int v : x)
            check(0 <= v && v < n);
    std::vector<U> a(n, ~U(0)), b = a;
    std::vector<std::pair<int, U>> queue{{start, 0}};
    a[start] = 0;
    for (std::size_t i = 0; i < queue.size(); ++i) {
        auto [u, h] = queue[i];
        if (u == goal && h == b[u]) {
            U t = 0;
            for (U j = 0; j < h; ++j) {
                if ((t / phase) % 2)
                    t = add(t, phase - t % phase);
                t = add(t, travel);
            }
            return t;
        }
        for (int v : g[u]) {
            U d = h + 1;
            if (d < a[v]) {
                a[v] = d;
                queue.emplace_back(v, d);
            } else if (d != a[v] && d < b[v]) {
                b[v] = d;
                queue.emplace_back(v, d);
            }
        }
    }
    return std::nullopt;
}
} // namespace eez::daily
