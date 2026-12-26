#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GraphAdapters.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/GraphAdapters.hpp.html
#include "Graph.hpp"
#include "BellmanFord.hpp"
#include "FloydWarshall.hpp"
#include "MaxFlow.hpp"
#include "MinCostFlow.hpp"
#include "ShortestPath.hpp"
#include <concepts>
#include <type_traits>
#include <utility>

namespace eez::daily {

namespace graph_detail {
template<std::integral C> long long int64_cost(C c) {
    static_assert(!std::is_same_v<C,bool>, "integer costs required");
    if (!std::in_range<long long>(c)) throw std::overflow_error("Graph cost exceeds int64");
    return static_cast<long long>(c);
}
template<class E, std::integral C, bool D>
std::vector<E> weighted_edges(const Graph<C,D>& g) {
    std::vector<E> edges;
    for (const auto& e : g.edges()) {
        auto w = int64_cost(e.cost);
        edges.push_back({e.from, e.to, w});
        if constexpr (!D) edges.push_back({e.to, e.from, w});
    }
    return edges;
}
} // namespace graph_detail

// Lossless adapters for existing signed-64-bit graph algorithms.
template<std::integral C, bool D> WeightedDigraph weighted_digraph(const Graph<C,D>& g) {
    WeightedDigraph result(g.size());
    for (int v = 0; v < g.size(); ++v) {
        result[v].reserve(g[v].size());
        for (auto a : g[v]) result[v].push_back({a.to, graph_detail::int64_cost(g.cost(a))});
    }
    return result;
}
template<std::integral C, bool D>
BellmanFordResult bellman_ford(const Graph<C,D>& g, int source) {
    auto edges = graph_detail::weighted_edges<BellmanFordEdge>(g);
    auto r = bellman_ford(g.size(), edges, source);
    // Restore logical IDs, including the reverse arcs of undirected edges.
    for (auto& id : r.parent_edge) {
        if (id == edges.size()) id = g.edge_count();
        else if constexpr (!D) id /= 2;
    }
    return r;
}
template<std::integral C, bool D> FloydWarshall floyd_warshall(const Graph<C,D>& g) {
    auto edges = graph_detail::weighted_edges<FloydWarshall::Edge>(g);
    return FloydWarshall(g.size(), edges);
}
// Each directed edge cost is its capacity; IDs are preserved in the network.
template<std::integral C> MaxFlow max_flow_network(const Graph<C,true>& g) {
    MaxFlow result(g.size());
    for (const auto& e : g.edges()) result.add_edge(e.from, e.to, graph_detail::int64_cost(e.cost));
    return result;
}
// cost is the per-unit cost; capacity(edge_id) supplies an integral capacity.
template<std::integral C, class Capacity>
MinCostFlow min_cost_flow_network(const Graph<C,true>& g, Capacity capacity) {
    MinCostFlow result(g.size());
    for (const auto& e : g.edges())
        result.add_edge(e.from, e.to, graph_detail::int64_cost(capacity(e.id)),
                        graph_detail::int64_cost(e.cost));
    return result;
}

} // namespace eez::daily
