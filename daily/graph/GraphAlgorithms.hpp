#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GraphAlgorithms.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/GraphAlgorithms.hpp.html
#include "Graph.hpp"
#include "BipartiteColoring.hpp"
#include "EulerTrailCover.hpp"
#include "KruskalForest.hpp"
#include "Lowlink.hpp"
#include "StronglyConnectedComponents.hpp"
#include "TopologicalSort.hpp"
#include <algorithm>
#include <cmath>
#include <deque>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <queue>
#include <type_traits>

namespace eez::daily {

template<class Distance>
struct GraphPaths {
    std::vector<std::optional<Distance>> dist;
    std::vector<int> parent, parent_edge, root;
    std::vector<int> path(int v) const {
        if (!dist.at(v)) return {};
        std::vector<int> result;
        for (; v != -1; v = parent[v]) result.push_back(v);
        std::reverse(result.begin(), result.end()); return result;
    }
    std::vector<int> edge_path(int v) const {
        if (!dist.at(v)) return {};
        std::vector<int> result;
        for (; parent[v] != -1; v = parent[v]) result.push_back(parent_edge[v]);
        std::reverse(result.begin(), result.end()); return result;
    }
};

namespace graph_detail {
template<class D> GraphPaths<D> paths(int n) {
    return {std::vector<std::optional<D>>(n), std::vector<int>(n, -1),
            std::vector<int>(n, -1), std::vector<int>(n, -1)};
}
template<class C, bool D, class Push, class Pop, class Empty>
GraphPaths<C> search(const Graph<C,D>& g, const std::vector<int>& sources,
                     bool binary, Push push, Pop pop, Empty empty) {
    static_assert(std::is_arithmetic_v<C> && !std::is_same_v<C,bool>, "numeric edge costs required");
    for (const auto& e : g.edges()) {
        if constexpr (std::is_floating_point_v<C>)
            if (!std::isfinite(e.cost)) throw std::invalid_argument("nonfinite Graph cost");
        if (e.cost < C{0} || (binary && e.cost != C{0} && e.cost != C{1}))
            throw std::invalid_argument("Graph shortest path cost");
    }
    auto r = paths<C>(g.size());
    for (int s : sources) if (!r.dist.at(s)) {
        r.dist[s] = C{0}; r.root[s] = s; push(std::pair<C,int>{C{0}, s}, C{0});
    }
    while (!empty()) {
        auto [d, v] = pop();
        if (d != *r.dist[v]) continue;
        for (auto a : g[v]) {
            C c = g.cost(a);
            if (c > std::numeric_limits<C>::max() - d) continue;
            C next = d + c;
            if constexpr (std::is_floating_point_v<C>) if (!std::isfinite(next)) continue;
            if (!r.dist[a.to] || next < *r.dist[a.to]) {
                r.dist[a.to] = next; r.parent[a.to] = v; r.parent_edge[a.to] = a.id;
                r.root[a.to] = r.root[v]; push(std::pair<C,int>{next, a.to}, c);
            }
        }
    }
    return r;
}
} // namespace graph_detail

// BFS counts arcs, ignoring stored costs. Sources may be empty or repeated.
template<class C, bool D>
GraphPaths<int> bfs(const Graph<C,D>& g, const std::vector<int>& sources) {
    auto r = graph_detail::paths<int>(g.size());
    std::vector<int> q;
    for (int s : sources) if (!r.dist.at(s)) {
        r.dist[s] = 0; r.root[s] = s; q.push_back(s);
    }
    for (std::size_t i = 0; i < q.size(); ++i) {
        int v = q[i];
        for (auto a : g[v]) if (!r.dist[a.to]) {
            r.dist[a.to] = *r.dist[v] + 1; r.parent[a.to] = v;
            r.parent_edge[a.to] = a.id; r.root[a.to] = r.root[v]; q.push_back(a.to);
        }
    }
    return r;
}
template<class C, bool D> GraphPaths<int> bfs(const Graph<C,D>& g, int s) {
    return bfs(g, std::vector<int>{s});
}
template<class C, bool D>
GraphPaths<C> dijkstra(const Graph<C,D>& g, const std::vector<int>& sources) {
    using Item = std::pair<C,int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> q;
    return graph_detail::search(g, sources, false, [&](Item x, C){ q.push(x); },
        [&]{ auto x = q.top(); q.pop(); return x; }, [&]{ return q.empty(); });
}
template<class C, bool D> GraphPaths<C> dijkstra(const Graph<C,D>& g, int s) {
    return dijkstra(g, std::vector<int>{s});
}
template<class C, bool D>
GraphPaths<C> zero_one_bfs(const Graph<C,D>& g, const std::vector<int>& sources) {
    using Item = std::pair<C,int>;
    std::deque<Item> q;
    return graph_detail::search(g, sources, true, [&](Item x, C c){
        if (c == C{0}) q.push_front(x); else q.push_back(x);
    }, [&]{ auto x = q.front(); q.pop_front(); return x; }, [&]{ return q.empty(); });
}
template<class C, bool D> GraphPaths<C> zero_one_bfs(const Graph<C,D>& g, int s) {
    return zero_one_bfs(g, std::vector<int>{s});
}

struct GraphDFS {
    std::vector<int> preorder, postorder, parent, parent_edge, root, depth, tin, tout;
};
// Visits specified roots first, then every remaining vertex in increasing order.
// The DFS subtree is preorder[tin[v]..tout[v]); no recursive calls are used.
template<class C, bool D>
GraphDFS dfs_forest(const Graph<C,D>& g, const std::vector<int>& roots = {}) {
    const int n = g.size();
    GraphDFS r;
    r.parent.assign(n, -1); r.parent_edge.assign(n, -1); r.root.assign(n, -1);
    r.depth.resize(n); r.tin.resize(n); r.tout.resize(n);
    std::vector<int> starts = roots;
    for (int s : roots) if (s < 0 || s >= n) throw std::out_of_range("DFS root");
    for (int v = 0; v < n; ++v) starts.push_back(v);
    struct Frame { int v; std::size_t next; };
    std::vector<Frame> stack;
    auto enter = [&](int v, int root) {
        r.root[v] = root; r.tin[v] = static_cast<int>(r.preorder.size());
        r.preorder.push_back(v); stack.push_back({v, 0});
    };
    for (int s : starts) if (r.root[s] == -1) {
        enter(s, s);
        while (!stack.empty()) {
            auto& f = stack.back(); int v = f.v;
            if (f.next == g[v].size()) {
                r.tout[v] = static_cast<int>(r.preorder.size());
                r.postorder.push_back(v); stack.pop_back();
            } else {
                auto a = g[v][f.next++];
                if (r.root[a.to] != -1) continue;
                r.parent[a.to] = v; r.parent_edge[a.to] = a.id; r.depth[a.to] = r.depth[v] + 1;
                enter(a.to, s);
            }
        }
    }
    return r;
}

// Weak components for directed graphs, ordinary components for undirected ones.
template<class C, bool D>
std::vector<std::vector<int>> connected_components(const Graph<C,D>& g) {
    UnionFind uf(g.size());
    for (const auto& e : g.edges()) uf.merge(e.from, e.to);
    auto groups = uf.groups();
    return {groups.begin(), groups.end()};
}
template<class C, bool D> SCCIds scc_ids(const Graph<C,D>& g) {
    return scc_ids(g.adjacency());
}
template<class C, bool D> SCCDecomposition strongly_connected_components(const Graph<C,D>& g) {
    return strongly_connected_components(g.adjacency());
}
template<class C> TopologicalOrder topological_sort(const Graph<C,true>& g, bool lexicographic = false) {
    return topological_sort(g.adjacency(), lexicographic);
}
template<class C> Lowlink lowlink(const Graph<C,false>& g) {
    const auto edges = g.endpoints(); return Lowlink(g.size(), edges);
}
template<class C, bool D> BipartiteColoring bipartite_coloring(const Graph<C,D>& g) {
    const auto edges = g.endpoints(); return bipartite_coloring(g.size(), edges);
}
// Generic costs, stable ties by ID. No cost sum is formed (avoids sum overflow).
template<class C, class Compare = std::less<>>
KruskalForest kruskal_forest(const Graph<C,false>& g, Compare before = {}) {
    if constexpr (std::is_floating_point_v<C>)
        for (const auto& e : g.edges())
            if (!std::isfinite(e.cost)) throw std::invalid_argument("nonfinite Graph cost");
    std::vector<int> ids(g.edge_count()); std::iota(ids.begin(), ids.end(), 0);
    std::sort(ids.begin(), ids.end(), [&](int a, int b) {
        const auto &x = g.edge(a).cost, &y = g.edge(b).cost;
        if (before(x, y)) return true;
        if (before(y, x)) return false;
        return a < b;
    });
    UnionFind uf(g.size()); KruskalForest r{g.size(), {}};
    for (int id : ids) {
        const auto& e = g.edge(id);
        if (uf.merge(e.from, e.to)) { --r.components; r.edge_ids.push_back(id); }
    }
    return r;
}
template<class C, bool D> std::vector<EulerTrail> minimum_euler_trail_cover(const Graph<C,D>& g) {
    const auto edges = g.endpoints();
    return minimum_euler_trail_cover(g.size(), edges, D ? EulerGraph::directed : EulerGraph::undirected);
}

} // namespace eez::daily
