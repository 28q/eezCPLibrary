#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/UndirectedShortestCycles.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/UndirectedShortestCycles.hpp.html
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

struct UndirectedCycleEdge { int u,v; std::uint64_t weight; };
struct MinimumUndirectedCycle {
    std::uint64_t weight;
    std::vector<int> vertices; // Starts and ends at the requested vertex.
    std::vector<std::size_t> edge_ids;
};

class UndirectedShortestCycles {
    using W = std::uint64_t;
    using Id = std::size_t;
    using Label = std::tuple<W,Id,Id>; // distance, edge count, first incident edge ID
    std::vector<UndirectedCycleEdge> edges;
    std::vector<std::vector<Id>> graph;

    static std::size_t checked(int n) {
        if (n < 0) throw std::invalid_argument("negative undirected shortest cycle graph size");
        return n;
    }
    void check(int v) const {
        if (v < 0 || static_cast<Id>(v) >= graph.size()) throw std::out_of_range("cycle vertex");
    }
    int other(Id e,int v) const {
        const auto a = edges[e];
        return v == a.u ? a.v : a.u;
    }

public:
    UndirectedShortestCycles(int n,std::span<const UndirectedCycleEdge> input)
        : edges(input.begin(),input.end()),graph(checked(n)) {
        for (Id e = 0; e < edges.size(); ++e) {
            const auto [u,v,w] = edges[e];
            check(u); check(v);
            graph[u].push_back(e);
            if (u != v) graph[v].push_back(e);
        }
    }

    std::optional<MinimumUndirectedCycle> through(int source) const {
        check(source);
        constexpr W max = std::numeric_limits<W>::max();
        using Item = std::tuple<Label,int,Id>;
        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;
        std::vector<std::optional<Label>> dist(graph.size());
        std::vector<Id> pred(graph.size());
        std::optional<std::pair<W,Id>> best;
        int a = source,b = source;
        Id middle = 0;
        auto consider = [&](W cost,Id length,int u,int v,Id e) {
            const auto m = std::pair{cost,length};
            if (!best || m < *best) { best = m; a = u; b = v; middle = e; }
        };
        for (Id e : graph[source]) {
            const int v = other(e,source);
            if (v == source) consider(edges[e].weight,1,source,source,e);
            else q.emplace(Label{edges[e].weight,1,e},v,e);
        }
        // Think of every incident edge as ending in a distinct virtual leaf
        // at the removed source. Only the best-colored label is propagated.
        while (!q.empty()) {
            const auto [label,u,edge] = q.top(); q.pop();
            if (dist[u]) continue;
            dist[u] = label; pred[u] = edge;
            const auto [d,h,color] = label;
            for (Id e : graph[u]) {
                const int v = other(e,u);
                const W w = edges[e].weight;
                if (v != source && !dist[v] && w <= max-d)
                    q.emplace(Label{d+w,h+1,color},v,e);
            }
        }
        for (Id e = 0; e < edges.size(); ++e) {
            const auto [u,v,w] = edges[e];
            if (u == source || v == source) {
                const int x = other(e,source);
                if (!dist[x]) continue;
                const auto [d,h,c] = *dist[x];
                if (c != e && w <= max-d) consider(d+w,h+1,x,source,e);
            } else if (dist[u] && dist[v]) {
                const auto [du,hu,cu] = *dist[u];
                const auto [dv,hv,cv] = *dist[v];
                if (cu != cv && w <= max-du && dv <= max-du-w)
                    consider(du+w+dv,hu+1+hv,u,v,e);
            }
        }
        if (!best) return std::nullopt;
        MinimumUndirectedCycle result{best->first,{source},{}};
        // Different colors have disjoint predecessor paths, so the
        // concatenation through their boundary edge is a simple cycle.
        while (a != source) {
            const Id e = pred[a];
            result.edge_ids.push_back(e); a = other(e,a);
        }
        std::reverse(result.edge_ids.begin(),result.edge_ids.end());
        result.edge_ids.push_back(middle);
        while (b != source) {
            const Id e = pred[b];
            result.edge_ids.push_back(e); b = other(e,b);
        }
        for (Id e : result.edge_ids) result.vertices.push_back(other(e,result.vertices.back()));
        return result;
    }
};

} // namespace eez::daily
