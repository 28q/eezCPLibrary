#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EscapeBeforeSpread.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EscapeBeforeSpread.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <queue>
#include <utility>
namespace eez::daily {
struct SpreadEscapePlan {
    bool unbounded;
    int delay;
    std::vector<int> route;
};
// Fire and walker each cross one undirected edge/tick. At the exit ONLY a tie is safe.
inline std::optional<SpreadEscapePlan> escape_before_spread(int n,
                                                            std::span<const std::pair<int, int>> edges,
                                                            std::span<const int> burning, int source,
                                                            int exit) {
    using namespace transport_detail;
    auto valid = [&](int x) { return x >= 0 && x < n; };
    check(valid(source) && valid(exit));
    std::vector<std::vector<int>> adj(n);
    for (auto [u, v] : edges) {
        check(valid(u) && valid(v));
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    std::vector<int> fire(n, -1), wave;
    for (int v : burning) {
        check(valid(v));
        if (fire[v] < 0) {
            fire[v] = 0;
            wave.push_back(v);
        }
    }
    for (std::size_t i = 0; i < wave.size(); ++i) {
        int v = wave[i];
        for (int u : adj[v])
            if (fire[u] < 0) {
                fire[u] = fire[v] + 1;
                wave.push_back(u);
            }
    }
    std::vector<int> nx(n, -1);
    nx[exit] = exit;
    std::vector<int> best(n, -1);
    if (fire[exit] < 0) {
        wave = {exit};
        for (std::size_t i = 0; i < wave.size(); ++i) {
            int u = wave[i];
            for (int v : adj[u])
                if (nx[v] < 0) {
                    nx[v] = u;
                    wave.push_back(v);
                }
        }
    } else {
        best[exit] = fire[exit];
        std::priority_queue<std::pair<int, int>> pq;
        pq.emplace(best[exit], exit);
        while (!pq.empty()) {
            auto [t, v] = pq.top();
            pq.pop();
            if (t != best[v] || !t)
                continue;
            for (int u : adj[v]) {
                int value = std::min(t - 1, fire[u] - 1);
                if (value > best[u]) {
                    best[u] = value;
                    nx[u] = v;
                    pq.emplace(value, u);
                }
            }
        }
    }
    if (nx[source] < 0)
        return std::nullopt;
    SpreadEscapePlan ans{fire[exit] < 0, std::max(best[source], 0), {source}};
    while (ans.route.back() != exit)
        ans.route.push_back(nx[ans.route.back()]);
    return ans;
}
} // namespace eez::daily
