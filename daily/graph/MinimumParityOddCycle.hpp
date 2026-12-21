#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/MinimumParityOddCycle.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/MinimumParityOddCycle.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {

struct ParityCycleEdge { int u,v; std::uint64_t weight; bool bit = true; };
struct ParityOddCycle {
    std::uint64_t weight;
    std::vector<int> vertices; // Repeats the initial vertex at the end.
    std::vector<std::size_t> edge_ids;
};

// Minimum lexicographic (weight, length) undirected cycle of edge XOR 1.
inline std::optional<ParityOddCycle> minimum_parity_odd_cycle(
    int n,std::span<const ParityCycleEdge> edges) {
    using W = std::uint64_t;
    using Id = std::size_t;
    using Metric = std::pair<W,int>;
    if (n < 0 || n > std::numeric_limits<int>::max()/2)
        throw std::invalid_argument("invalid parity cycle graph size");
    std::vector<std::vector<std::pair<int,Id>>> graph(n);
    for (Id e = 0; e < edges.size(); ++e) {
        const auto [u,v,w,b] = edges[e];
        if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range("parity cycle endpoint");
        graph[u].emplace_back(v,e); graph[v].emplace_back(u,e);
    }

    std::vector<int> color(n,-1),local(n), component;
    std::optional<Metric> best;
    std::optional<ParityOddCycle> answer;
    for (int r = 0; r < n; ++r) if (color[r] < 0) {
        component.assign(1,r);
        color[r] = 0; local[r] = 0;
        bool conflict = false;
        for (Id i = 0; i < component.size(); ++i) {
            const int u = component[i];
            for (auto [v,e] : graph[u]) {
                const int c = color[u]^edges[e].bit;
                if (color[v] < 0) {
                    color[v] = c;
                    local[v] = static_cast<int>(component.size()); component.push_back(v);
                } else if (color[v] != c) conflict = true;
            }
        }
        if (!conflict) continue;

        std::vector<std::optional<Metric>> dist(2*component.size());
        std::vector<std::pair<int,Id>> prev(dist.size());
        using Item = std::tuple<W,int,int>;
        for (Id s = 0; s < component.size(); ++s) {
            if (best && *best == Metric{0,1}) return answer;
            const int source = static_cast<int>(2*s), target = source+1;
            std::fill(dist.begin(),dist.end(),std::nullopt);
            std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
            dist[source] = Metric{0,0}; q.emplace(0,0,source);
            while (!q.empty()) {
                const auto [d,h,x] = q.top(); q.pop();
                const Metric position{d,h};
                if (best && position >= *best) break;
                if (position != *dist[x]) continue;
                if (x == target) {
                    best = position;
                    ParityOddCycle cycle{d,{component[x/2]},{}};
                    for (int p = x; p != source;) {
                        const auto [before,edge] = prev[p];
                        cycle.edge_ids.push_back(edge);
                        cycle.vertices.push_back(component[before/2]);
                        p = before;
                    }
                    std::reverse(cycle.vertices.begin(),cycle.vertices.end());
                    std::reverse(cycle.edge_ids.begin(),cycle.edge_ids.end());
                    answer = std::move(cycle);
                    break;
                }
                const int u = component[x/2];
                for (auto [v,e] : graph[u]) {
                    const auto w = edges[e].weight;
                    if (w > std::numeric_limits<W>::max()-d) continue;
                    const int y = 2*local[v]+((x&1)^edges[e].bit);
                    const Metric next{d+w,h+1};
                    if ((!best || next < *best) && (!dist[y] || next < *dist[y])) {
                        dist[y] = next; prev[y] = {x,e}; q.emplace(next.first,next.second,y);
                    }
                }
            }
        }
    }
    return answer;
}

} // namespace eez::daily
