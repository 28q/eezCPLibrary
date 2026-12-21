#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/Lowlink.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct Lowlink {
    struct Bridge { int from_component, to_component; std::size_t edge_id; };
    std::vector<int> order, low, component;
    std::vector<bool> articulation, is_bridge;
    std::vector<std::vector<int>> groups;
    std::vector<Bridge> bridge_forest;

    Lowlink(int n, std::span<const std::pair<int, int>> edges) {
        if (n < 0) throw std::invalid_argument("negative graph size");
        using Size = std::size_t;
        const Size no_edge = edges.size();
        std::vector<std::vector<Size>> adj(n);
        for (Size i = 0; i < edges.size(); ++i) {
            auto [u, v] = edges[i];
            if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range("lowlink vertex");
            adj[u].push_back(i); adj[v].push_back(i);
        }
        const auto other = [&](int v, Size i) {
            auto [a, b] = edges[i];
            return v == a ? b : a;
        };
        order.assign(n, -1); low.resize(n);
        articulation.resize(n); is_bridge.resize(edges.size());
        struct Frame { int v; Size incoming, next = 0; };
        std::vector<Frame> dfs;
        int timer = 0;
        for (int r = 0; r < n; ++r) {
            if (order[r] != -1) continue;
            dfs.push_back({r, no_edge});
            order[r] = low[r] = timer++;
            int root_children = 0;
            while (!dfs.empty()) {
                auto& f = dfs.back();
                int v = f.v;
                if (f.next < adj[v].size()) {
                    Size i = adj[v][f.next++];
                    if (i == f.incoming) continue;
                    int w = other(v, i);
                    if (order[w] == -1) {
                        if (v == r) ++root_children;
                        order[w] = low[w] = timer++;
                        dfs.push_back({w, i});
                    } else low[v] = std::min(low[v], order[w]);
                } else {
                    const Size i = f.incoming;
                    dfs.pop_back();
                    if (i == no_edge) break;
                    int p = dfs.back().v;
                    low[p] = std::min(low[p], low[v]);
                    is_bridge[i] = low[v] > order[p];
                    if (p != r && low[v] >= order[p]) articulation[p] = true;
                }
            }
            articulation[r] = root_children > 1;
        }
        component.assign(n, -1);
        for (int r = 0; r < n; ++r) {
            if (component[r] != -1) continue;
            int c = static_cast<int>(groups.size());
            groups.push_back({r}); component[r] = c;
            auto& group = groups.back();
            for (Size j = 0; j < group.size(); ++j) {
                int v = group[j];
                for (auto i : adj[v]) {
                    int w = other(v, i);
                    if (!is_bridge[i] && component[w] == -1) {
                        component[w] = c;
                        group.push_back(w);
                    }
                }
            }
        }
        for (Size i = 0; i < edges.size(); ++i) {
            if (!is_bridge[i]) continue;
            auto [u, v] = edges[i];
            bridge_forest.push_back({component[u], component[v], i});
        }
    }
};

} // namespace eez::daily
