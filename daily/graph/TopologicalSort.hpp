#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/TopologicalSort.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html
#include <algorithm>
#include <cstddef>
#include <functional>
#include <queue>
#include <vector>

namespace eez::daily {
struct TopologicalOrder {
    std::vector<int> order, cycle; // cycle omits the repeated closing vertex
    bool unique; // false if the graph is cyclic
    bool acyclic() const { return cycle.empty(); }
};

inline TopologicalOrder topological_sort(const std::vector<std::vector<int>>& g,
                                         bool lexicographic = false) {
    int n = static_cast<int>(g.size());
    std::vector<std::size_t> deg(n);
    for (const auto& row : g) for (int v : row) ++deg.at(v);
    TopologicalOrder r{ {}, {}, true };
    auto kahn = [&](auto& q, auto top) {
        for (int v = 0; v < n; ++v) if (!deg[v]) q.push(v);
        while (!q.empty()) {
            r.unique &= q.size() == 1;
            int v = top(q); q.pop(); r.order.push_back(v);
            for (int w : g[v]) if (!--deg[w]) q.push(w);
        }
    };
    if (lexicographic) {
        std::priority_queue<int,std::vector<int>,std::greater<int>> q;
        kahn(q, [](auto& h){return h.top();});
    } else {
        std::queue<int> q;
        kahn(q, [](auto& h){return h.front();});
    }
    if (static_cast<int>(r.order.size()) != n) {
        r.unique = false;
        // Every remaining vertex has a remaining predecessor. Follow them to a cycle.
        std::vector<int> pred(n, -1), seen(n, -1);
        int v = -1;
        for (int u = 0; u < n; ++u) if (deg[u]) {
            v = u;
            for (int w : g[u]) if (deg[w]) pred[w] = u;
        }
        while (seen[v] < 0) {
            seen[v] = static_cast<int>(r.cycle.size());
            r.cycle.push_back(v); v = pred[v];
        }
        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);
        std::reverse(r.cycle.begin(), r.cycle.end());
    }
    return r;
}
} // namespace eez::daily
