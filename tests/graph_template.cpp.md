---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':warning:'
    path: daily/graph/BellmanFord.hpp
    title: "\u8CA0\u8FBA\u3092\u542B\u3080\u5358\u4E00\u59CB\u70B9\u6700\u77ED\u8DEF"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteColoring.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u4E8C\u90E8\u5F69\u8272\u30FB\u5947\
      \u9589\u8DEF\u306E\u5FA9\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/graph/EulerTrailCover.hpp
    title: "\u8FBA\u3092\u5168\u3066\u901A\u308B\u30C8\u30EC\u30A4\u30EB\u3078\u306E\
      \u6700\u5C0F\u5206\u89E3"
  - icon: ':warning:'
    path: daily/graph/FloydWarshall.hpp
    title: "\u5168\u70B9\u5BFE\u6700\u77ED\u8DEF\u30FB\u8CA0\u9589\u8DEF\u5224\u5B9A"
  - icon: ':heavy_check_mark:'
    path: daily/graph/Graph.hpp
    title: "\u8FBA ID \u3068\u91CD\u307F\u3092\u4E00\u5143\u7BA1\u7406\u3059\u308B\
      \u30B0\u30E9\u30D5\u30C6\u30F3\u30D7\u30EC\u30FC\u30C8"
  - icon: ':warning:'
    path: daily/graph/GraphAdapters.hpp
    title: "\u5171\u901A\u30B0\u30E9\u30D5\u3092\u8CA0\u8FBA\u6700\u77ED\u8DEF\u30FB\
      \u5168\u70B9\u5BFE\u6700\u77ED\u8DEF\u30FB\u30D5\u30ED\u30FC\u306B\u63A5\u7D9A\
      \u3059\u308B"
  - icon: ':heavy_check_mark:'
    path: daily/graph/GraphAlgorithms.hpp
    title: "\u5171\u901A\u30B0\u30E9\u30D5\u304B\u3089\u63A2\u7D22\u30FB\u7D4C\u8DEF\
      \u5FA9\u5143\u30FB\u9023\u7D50\u6027\u30FB\u5168\u57DF\u68EE\u3092\u6C42\u3081\
      \u308B"
  - icon: ':heavy_check_mark:'
    path: daily/graph/KruskalForest.hpp
    title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
      \u68EE"
  - icon: ':heavy_check_mark:'
    path: daily/graph/Lowlink.hpp
    title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':warning:'
    path: daily/graph/MinCostFlow.hpp
    title: "\u6700\u5C0F\u8CBB\u7528\u6D41\u30FB\u8CBB\u7528\u306E\u6298\u308C\u7DDA"
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/GraphAlgorithms.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/GraphAlgorithms.hpp.html\n\
    #line 2 \"daily/graph/Graph.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/Graph.hpp.html\n\
    #include <cstddef>\n#include <istream>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Each logical edge has one stable ID and one authoritative cost.\n// An undirected\
    \ self-loop has two adjacency entries, both with the same ID.\ntemplate<class\
    \ Cost = long long, bool Directed = false>\nclass Graph {\npublic:\n    using\
    \ cost_type = Cost;\n    static constexpr bool directed = Directed;\n    struct\
    \ Edge { int from, to; Cost cost; int id; };\n    struct Arc { int to, id; };\n\
    \nprivate:\n    std::vector<Edge> edges_;\n    std::vector<std::vector<Arc>> adj_;\n\
    \n    void check(int v) const {\n        if (v < 0 || v >= size()) throw std::out_of_range(\"\
    Graph vertex\");\n    }\n\npublic:\n    explicit Graph(int n = 0) {\n        if\
    \ (n < 0) throw std::invalid_argument(\"negative Graph size\");\n        adj_.resize(n);\n\
    \    }\n    int size() const { return static_cast<int>(adj_.size()); }\n    int\
    \ edge_count() const { return static_cast<int>(edges_.size()); }\n    const std::vector<Arc>&\
    \ operator[](int v) const { check(v); return adj_[v]; }\n    const std::vector<Edge>&\
    \ edges() const { return edges_; }\n    const Edge& edge(int id) const { return\
    \ edges_.at(id); }\n    const Cost& cost(const Arc& a) const { return edge(a.id).cost;\
    \ }\n    void set_cost(int id, const Cost& cost) { edges_.at(id).cost = cost;\
    \ }\n    void reserve_edges(int m) {\n        if (m < 0) throw std::invalid_argument(\"\
    negative edge reservation\");\n        edges_.reserve(m);\n    }\n    int add_vertex()\
    \ {\n        if (size() == std::numeric_limits<int>::max()) throw std::length_error(\"\
    Graph size\");\n        adj_.emplace_back();\n        return size() - 1;\n   \
    \ }\n    int add_edge(int u, int v, const Cost& cost = Cost{1}) {\n        check(u);\
    \ check(v);\n        if (edge_count() == std::numeric_limits<int>::max()) throw\
    \ std::length_error(\"Graph edges\");\n        int id = edge_count();\n      \
    \  // Roll back appended entries if an allocation or a Cost copy throws.\n   \
    \     edges_.push_back({u, v, cost, id});\n        try {\n            adj_[u].push_back({v,\
    \ id});\n            if constexpr (!Directed) {\n                try { adj_[v].push_back({u,\
    \ id}); }\n                catch (...) { adj_[u].pop_back(); throw; }\n      \
    \      }\n        } catch (...) { edges_.pop_back(); throw; }\n        return\
    \ id;\n    }\n    std::vector<std::size_t> out_degrees() const {\n        std::vector<std::size_t>\
    \ d(size());\n        for (int v = 0; v < size(); ++v) d[v] = adj_[v].size();\n\
    \        return d;\n    }\n    std::vector<std::size_t> in_degrees() const {\n\
    \        if constexpr (!Directed) return out_degrees();\n        std::vector<std::size_t>\
    \ d(size());\n        for (const auto& e : edges_) ++d[e.to];\n        return\
    \ d;\n    }\n    std::vector<std::pair<int, int>> endpoints() const {\n      \
    \  std::vector<std::pair<int, int>> result;\n        result.reserve(edges_.size());\n\
    \        for (const auto& e : edges_) result.emplace_back(e.from, e.to);\n   \
    \     return result;\n    }\n    std::vector<std::vector<int>> adjacency() const\
    \ {\n        std::vector<std::vector<int>> result(size());\n        for (int v\
    \ = 0; v < size(); ++v) {\n            result[v].reserve(adj_[v].size());\n  \
    \          for (auto a : adj_[v]) result[v].push_back(a.to);\n        }\n    \
    \    return result;\n    }\n    std::vector<std::vector<std::pair<int, Cost>>>\
    \ weighted_adjacency() const {\n        std::vector<std::vector<std::pair<int,\
    \ Cost>>> result(size());\n        for (int v = 0; v < size(); ++v) {\n      \
    \      result[v].reserve(adj_[v].size());\n            for (auto a : adj_[v])\
    \ result[v].emplace_back(a.to, cost(a));\n        }\n        return result;\n\
    \    }\n    // CSR is an independent snapshot. Iterate csr[v] just like g[v].\n\
    \    struct CSR {\n        std::vector<std::size_t> offsets;\n        std::vector<Arc>\
    \ arcs;\n        int size() const { return static_cast<int>(offsets.size()) -\
    \ 1; }\n        std::span<const Arc> operator[](int v) const {\n            if\
    \ (v < 0 || v >= size()) throw std::out_of_range(\"CSR vertex\");\n          \
    \  return std::span<const Arc>(arcs).subspan(offsets[v], offsets[v+1]-offsets[v]);\n\
    \        }\n    };\n    CSR csr() const {\n        CSR result;\n        result.offsets.push_back(0);\n\
    \        for (const auto& row : adj_) result.offsets.push_back(result.offsets.back()\
    \ + row.size());\n        result.arcs.reserve(result.offsets.back());\n      \
    \  for (const auto& row : adj_) result.arcs.insert(result.arcs.end(), row.begin(),\
    \ row.end());\n        return result;\n    }\n    // Reversal and forgetting directions\
    \ preserve logical edge IDs.\n    Graph reversed() const {\n        if constexpr\
    \ (!Directed) return *this;\n        Graph result(size()); result.reserve_edges(edge_count());\n\
    \        for (const auto& e : edges_) result.add_edge(e.to, e.from, e.cost);\n\
    \        return result;\n    }\n    Graph<Cost, false> as_undirected() const {\n\
    \        Graph<Cost, false> result(size()); result.reserve_edges(edge_count());\n\
    \        for (const auto& e : edges_) result.add_edge(e.from, e.to, e.cost);\n\
    \        return result;\n    }\n    // The new vertex i corresponds to vertices[i].\
    \ New edge i maps to edge_ids[i].\n    // Duplicate vertices are rejected; edge\
    \ order follows the original IDs.\n    Graph induced(std::span<const int> vertices,\
    \ std::vector<int>& edge_ids) const {\n        std::vector<int> index(size(),\
    \ -1), mapping;\n        for (std::size_t i = 0; i < vertices.size(); ++i) {\n\
    \            int v = vertices[i]; check(v);\n            if (index[v] != -1) throw\
    \ std::invalid_argument(\"duplicate induced vertex\");\n            index[v] =\
    \ static_cast<int>(i);\n        }\n        Graph result(static_cast<int>(vertices.size()));\n\
    \        for (const auto& e : edges_) if (index[e.from] >= 0 && index[e.to] >=\
    \ 0) {\n            result.add_edge(index[e.from], index[e.to], e.cost);\n   \
    \         mapping.push_back(e.id);\n        }\n        edge_ids = std::move(mapping);\n\
    \        return result;\n    }\n    // Reads exactly m edges; base is 0 or 1.\
    \ Failure throws, with no partial graph returned.\n    static Graph read(std::istream&\
    \ in, int n, int m, bool weighted = false, int base = 1) {\n        if (m < 0\
    \ || (base != 0 && base != 1)) throw std::invalid_argument(\"Graph input options\"\
    );\n        Graph result(n); result.reserve_edges(m);\n        for (int i = 0;\
    \ i < m; ++i) {\n            long long u, v;\n            Cost w{1};\n       \
    \     if (!(in >> u >> v) || (weighted && !(in >> w))) throw std::runtime_error(\"\
    Graph input\");\n            if (u < base || v < base || u - base >= n || v -\
    \ base >= n)\n                throw std::out_of_range(\"Graph input vertex\");\n\
    \            result.add_edge(static_cast<int>(u - base), static_cast<int>(v -\
    \ base), w);\n        }\n        return result;\n    }\n};\n\ntemplate<class Cost\
    \ = long long> using DirectedGraph = Graph<Cost, true>;\ntemplate<class Cost =\
    \ long long> using UndirectedGraph = Graph<Cost, false>;\n\n} // namespace eez::daily\n\
    #line 2 \"daily/graph/BipartiteColoring.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteColoring.hpp.html\n\
    #include <algorithm>\n#line 9 \"daily/graph/BipartiteColoring.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct BipartiteColoring {\n    std::vector<int> color;    \
    \             // present on success\n    std::vector<int> odd_vertices, odd_edges;\
    \ // cyclic order on failure\n    bool bipartite() const { return odd_edges.empty();\
    \ }\n};\n\ninline BipartiteColoring bipartite_coloring(int n, std::span<const\
    \ std::pair<int,int>> edges) {\n    if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many graph edges\");\n    std::vector<std::vector<std::pair<int,int>>>\
    \ adj(n);\n    for (int id = 0; id < int(edges.size()); ++id) {\n        auto\
    \ [u, v] = edges[id];\n        if (u < 0 || v < 0 || u >= n || v >= n) throw std::out_of_range(\"\
    graph endpoint\");\n        adj[u].push_back({v, id}); adj[v].push_back({u, id});\n\
    \    }\n    BipartiteColoring ans;\n    ans.color.assign(n, -1);\n    std::vector<int>\
    \ parent(n), edge(n), q;\n    for (int s = 0; s < n; ++s) if (ans.color[s] < 0)\
    \ {\n        ans.color[s] = 0; q.assign(1, s);\n        for (std::size_t i = 0;\
    \ i < q.size(); ++i) {\n            int u = q[i];\n            for (auto [v, id]\
    \ : adj[u]) {\n                if (ans.color[v] < 0) {\n                    ans.color[v]\
    \ = ans.color[u] ^ 1;\n                    parent[v] = u; edge[v] = id; q.push_back(v);\n\
    \                } else if (ans.color[v] == ans.color[u]) {\n                \
    \    // Same-colored BFS neighbors are on the same level.\n                  \
    \  std::vector<int> rv, re;\n                    for (; u != v; u = parent[u],\
    \ v = parent[v]) {\n                        ans.odd_vertices.push_back(u); ans.odd_edges.push_back(edge[u]);\n\
    \                        rv.push_back(v); re.push_back(edge[v]);\n           \
    \         }\n                    ans.odd_vertices.push_back(u);\n            \
    \        ans.odd_vertices.insert(ans.odd_vertices.end(), rv.rbegin(), rv.rend());\n\
    \                    ans.odd_edges.insert(ans.odd_edges.end(), re.rbegin(), re.rend());\n\
    \                    ans.odd_edges.push_back(id); ans.color.clear();\n       \
    \             return ans;\n                }\n            }\n        }\n    }\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/graph/EulerTrailCover.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/EulerTrailCover.hpp.html\n\
    #line 9 \"daily/graph/EulerTrailCover.hpp\"\n\nnamespace eez::daily {\n\nenum\
    \ class EulerGraph { directed, undirected };\n\nstruct EulerTrail {\n    std::vector<int>\
    \ vertices;\n    std::vector<std::size_t> edges;\n};\n\ninline std::vector<EulerTrail>\
    \ minimum_euler_trail_cover(\n    int n, std::span<const std::pair<int, int>>\
    \ edges, EulerGraph graph) {\n    using Size = std::size_t;\n    if (n < 0) throw\
    \ std::invalid_argument(\"negative Euler trail graph size\");\n    const int super\
    \ = n;\n    const bool directed = graph == EulerGraph::directed;\n    std::vector<std::vector<Size>>\
    \ adj(Size(n) + 1);\n    std::vector<Size> indegree(directed ? n : 0);\n    for\
    \ (Size id = 0; id < edges.size(); ++id) {\n        const auto [u, v] = edges[id];\n\
    \        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    Euler trail vertex outside graph\");\n        adj[u].push_back(id);\n        if\
    \ (directed) ++indegree[v];\n        else adj[v].push_back(id);\n    }\n    if\
    \ (edges.empty()) return {};\n\n    std::vector<std::pair<int, int>> dummy;\n\
    \    const auto append = [&](int u, int v) {\n        if (dummy.size() >= std::numeric_limits<Size>::max()\
    \ - edges.size())\n            throw std::length_error(\"too many Euler trail\
    \ edges\");\n        const Size id = edges.size() + dummy.size();\n        dummy.emplace_back(u,\
    \ v);\n        adj[u].push_back(id);\n        if (!directed) adj[v].push_back(id);\n\
    \    };\n    for (int v = 0; v < n; ++v) {\n        const Size out = adj[v].size();\n\
    \        if (directed) {\n            if (out > indegree[v])\n               \
    \ for (Size k = indegree[v]; k < out; ++k) append(super, v);\n            else\n\
    \                for (Size k = out; k < indegree[v]; ++k) append(v, super);\n\
    \        } else if (out % 2) append(super, v);\n    }\n    std::vector<Size> cursor(Size(n)\
    \ + 1);\n    std::vector<bool> used(edges.size() + dummy.size());\n    std::vector<EulerTrail>\
    \ result;\n    struct Frame { int vertex; Size incoming; };\n    std::vector<Frame>\
    \ stack, reverse;\n    const auto has_next = [&](int u) {\n        while (cursor[u]\
    \ < adj[u].size() && used[adj[u][cursor[u]]]) ++cursor[u];\n        return cursor[u]\
    \ < adj[u].size();\n    };\n    const auto walk = [&](int start) {\n        stack.push_back({start,\
    \ 0});\n        while (!stack.empty()) {\n            const int u = stack.back().vertex;\n\
    \            if (!has_next(u)) {\n                reverse.push_back(stack.back());\n\
    \                stack.pop_back();\n                continue;\n            }\n\
    \            const Size id = adj[u][cursor[u]++];\n            used[id] = true;\n\
    \            const auto [a, b] = id < edges.size() ? edges[id] : dummy[id - edges.size()];\n\
    \            stack.push_back({a == u ? b : a, id});\n        }\n        EulerTrail\
    \ trail;\n        int prev = start;\n        reverse.pop_back(); // Initial frame\
    \ has no incoming edge.\n        for (auto it = reverse.rbegin(); it != reverse.rend();\
    \ ++it) {\n            if (it->incoming < edges.size()) {\n                if\
    \ (trail.edges.empty()) trail.vertices.push_back(prev);\n                trail.vertices.push_back(it->vertex);\n\
    \                trail.edges.push_back(it->incoming);\n            } else if (!trail.edges.empty())\
    \ {\n                result.push_back(std::move(trail));\n                trail\
    \ = EulerTrail{};\n            }\n            prev = it->vertex;\n        }\n\
    \        if (!trail.edges.empty()) result.push_back(std::move(trail));\n     \
    \   reverse.clear();\n    };\n    if (has_next(super)) walk(super);\n    for (int\
    \ v = 0; v < n; ++v)\n        if (has_next(v)) walk(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/graph/KruskalForest.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html\n#line\
    \ 4 \"daily/graph/KruskalForest.hpp\"\n#include <cstdint>\n#include <functional>\n\
    #line 7 \"daily/graph/KruskalForest.hpp\"\n#include <numeric>\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 12 \"daily/graph/KruskalForest.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct KruskalEdge { int u, v; std::int64_t weight;\
    \ };\nstruct KruskalForest { int components; std::vector<int> edge_ids; };\n\n\
    // Equal-weight edges are considered in input order. Sum only if needed, in\n\
    // a type appropriate for the caller's constraints.\ntemplate<class Compare =\
    \ std::less<>>\nKruskalForest kruskal_forest(int n, std::span<const KruskalEdge>\
    \ edges, Compare before = {}) {\n    if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many graph edges\");\n    for (const auto&\
    \ e : edges)\n        if (e.u < 0 || e.v < 0 || e.u >= n || e.v >= n) throw std::out_of_range(\"\
    graph endpoint\");\n    std::vector<int> ids(edges.size());\n    std::iota(ids.begin(),\
    \ ids.end(), 0);\n    std::sort(ids.begin(), ids.end(), [&](int a, int b) {\n\
    \        if (before(edges[a].weight, edges[b].weight)) return true;\n        if\
    \ (before(edges[b].weight, edges[a].weight)) return false;\n        return a <\
    \ b;\n    });\n    ::UnionFind uf(n);\n    KruskalForest ans{n, {}};\n    for\
    \ (int i : ids) if (uf.merge(edges[i].u, edges[i].v)) {\n        ans.edge_ids.push_back(i);\
    \ --ans.components;\n    }\n    return ans;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"daily/graph/Lowlink.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html\n\
    #line 9 \"daily/graph/Lowlink.hpp\"\n\nnamespace eez::daily {\n\nstruct Lowlink\
    \ {\n    struct Bridge { int from_component, to_component; std::size_t edge_id;\
    \ };\n    std::vector<int> order, low, component;\n    std::vector<bool> articulation,\
    \ is_bridge;\n    std::vector<std::vector<int>> groups;\n    std::vector<Bridge>\
    \ bridge_forest;\n\n    Lowlink(int n, std::span<const std::pair<int, int>> edges)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative graph size\");\n\
    \        using Size = std::size_t;\n        const Size no_edge = edges.size();\n\
    \        std::vector<std::vector<Size>> adj(n);\n        for (Size i = 0; i <\
    \ edges.size(); ++i) {\n            auto [u, v] = edges[i];\n            if (u\
    \ < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"lowlink vertex\"\
    );\n            adj[u].push_back(i); adj[v].push_back(i);\n        }\n       \
    \ const auto other = [&](int v, Size i) {\n            auto [a, b] = edges[i];\n\
    \            return v == a ? b : a;\n        };\n        order.assign(n, -1);\
    \ low.resize(n);\n        articulation.resize(n); is_bridge.resize(edges.size());\n\
    \        struct Frame { int v; Size incoming, next = 0; };\n        std::vector<Frame>\
    \ dfs;\n        int timer = 0;\n        for (int r = 0; r < n; ++r) {\n      \
    \      if (order[r] != -1) continue;\n            dfs.push_back({r, no_edge});\n\
    \            order[r] = low[r] = timer++;\n            int root_children = 0;\n\
    \            while (!dfs.empty()) {\n                auto& f = dfs.back();\n \
    \               int v = f.v;\n                if (f.next < adj[v].size()) {\n\
    \                    Size i = adj[v][f.next++];\n                    if (i ==\
    \ f.incoming) continue;\n                    int w = other(v, i);\n          \
    \          if (order[w] == -1) {\n                        if (v == r) ++root_children;\n\
    \                        order[w] = low[w] = timer++;\n                      \
    \  dfs.push_back({w, i});\n                    } else low[v] = std::min(low[v],\
    \ order[w]);\n                } else {\n                    const Size i = f.incoming;\n\
    \                    dfs.pop_back();\n                    if (i == no_edge) break;\n\
    \                    int p = dfs.back().v;\n                    low[p] = std::min(low[p],\
    \ low[v]);\n                    is_bridge[i] = low[v] > order[p];\n          \
    \          if (p != r && low[v] >= order[p]) articulation[p] = true;\n       \
    \         }\n            }\n            articulation[r] = root_children > 1;\n\
    \        }\n        component.assign(n, -1);\n        for (int r = 0; r < n; ++r)\
    \ {\n            if (component[r] != -1) continue;\n            int c = static_cast<int>(groups.size());\n\
    \            groups.push_back({r}); component[r] = c;\n            auto& group\
    \ = groups.back();\n            for (Size j = 0; j < group.size(); ++j) {\n  \
    \              int v = group[j];\n                for (auto i : adj[v]) {\n  \
    \                  int w = other(v, i);\n                    if (!is_bridge[i]\
    \ && component[w] == -1) {\n                        component[w] = c;\n      \
    \                  group.push_back(w);\n                    }\n              \
    \  }\n            }\n        }\n        for (Size i = 0; i < edges.size(); ++i)\
    \ {\n            if (!is_bridge[i]) continue;\n            auto [u, v] = edges[i];\n\
    \            bridge_forest.push_back({component[u], component[v], i});\n     \
    \   }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\nnamespace eez::daily\
    \ {\n// Vertices are 0..n-1. IDs increase along every edge between distinct SCCs.\n\
    struct SCCIds { int count; std::vector<int> id; };\n\ninline SCCIds scc_ids(const\
    \ std::vector<std::vector<int>>& g) {\n    const int n = static_cast<int>(g.size());\n\
    \    std::vector<std::vector<int>> rev(n);\n    for (int v = 0; v < n; ++v) for\
    \ (int u : g[v]) rev.at(u).push_back(v);\n    std::vector<int> order, stack, id(n,\
    \ -1);\n    std::vector<unsigned char> seen(n);\n    std::vector<std::size_t>\
    \ next(n);\n    for (int s = 0; s < n; ++s) if (!seen[s]) {\n        seen[s] =\
    \ 1; stack.push_back(s);\n        while (!stack.empty()) {\n            int v\
    \ = stack.back();\n            if (next[v] == g[v].size()) { order.push_back(v);\
    \ stack.pop_back(); }\n            else if (int u = g[v][next[v]++]; !seen[u])\
    \ {\n                seen[u] = 1; stack.push_back(u);\n            }\n       \
    \ }\n    }\n    int k = 0;\n    std::reverse(order.begin(), order.end());\n  \
    \  for (int s : order) if (id[s] < 0) {\n        id[s] = k; stack.push_back(s);\n\
    \        while (!stack.empty()) {\n            int v = stack.back(); stack.pop_back();\n\
    \            for (int u : rev[v]) if (id[u] < 0) { id[u] = k; stack.push_back(u);\
    \ }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n}\n\nstruct\
    \ SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 2 \"daily/graph/TopologicalSort.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n#line\
    \ 6 \"daily/graph/TopologicalSort.hpp\"\n#include <queue>\n#line 8 \"daily/graph/TopologicalSort.hpp\"\
    \n\nnamespace eez::daily {\nstruct TopologicalOrder {\n    std::vector<int> order,\
    \ cycle; // cycle omits the repeated closing vertex\n    bool unique; // false\
    \ if the graph is cyclic\n    bool acyclic() const { return cycle.empty(); }\n\
    };\n\ninline TopologicalOrder topological_sort(const std::vector<std::vector<int>>&\
    \ g,\n                                         bool lexicographic = false) {\n\
    \    int n = static_cast<int>(g.size());\n    std::vector<std::size_t> deg(n);\n\
    \    for (const auto& row : g) for (int v : row) ++deg.at(v);\n    TopologicalOrder\
    \ r{ {}, {}, true };\n    auto kahn = [&](auto& q, auto top) {\n        for (int\
    \ v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n        while (!q.empty()) {\n \
    \           r.unique &= q.size() == 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n\
    \            for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n\
    \    if (lexicographic) {\n        std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ q;\n        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 11 \"daily/graph/GraphAlgorithms.hpp\"\n#include\
    \ <cmath>\n#include <deque>\n#line 16 \"daily/graph/GraphAlgorithms.hpp\"\n#include\
    \ <optional>\n#line 18 \"daily/graph/GraphAlgorithms.hpp\"\n#include <type_traits>\n\
    \nnamespace eez::daily {\n\ntemplate<class Distance>\nstruct GraphPaths {\n  \
    \  std::vector<std::optional<Distance>> dist;\n    std::vector<int> parent, parent_edge,\
    \ root;\n    std::vector<int> path(int v) const {\n        if (!dist.at(v)) return\
    \ {};\n        std::vector<int> result;\n        for (; v != -1; v = parent[v])\
    \ result.push_back(v);\n        std::reverse(result.begin(), result.end()); return\
    \ result;\n    }\n    std::vector<int> edge_path(int v) const {\n        if (!dist.at(v))\
    \ return {};\n        std::vector<int> result;\n        for (; parent[v] != -1;\
    \ v = parent[v]) result.push_back(parent_edge[v]);\n        std::reverse(result.begin(),\
    \ result.end()); return result;\n    }\n};\n\nnamespace graph_detail {\ntemplate<class\
    \ D> GraphPaths<D> paths(int n) {\n    return {std::vector<std::optional<D>>(n),\
    \ std::vector<int>(n, -1),\n            std::vector<int>(n, -1), std::vector<int>(n,\
    \ -1)};\n}\ntemplate<class C, bool D, class Push, class Pop, class Empty>\nGraphPaths<C>\
    \ search(const Graph<C,D>& g, const std::vector<int>& sources,\n             \
    \        bool binary, Push push, Pop pop, Empty empty) {\n    static_assert(std::is_arithmetic_v<C>\
    \ && !std::is_same_v<C,bool>, \"numeric edge costs required\");\n    for (const\
    \ auto& e : g.edges()) {\n        if constexpr (std::is_floating_point_v<C>)\n\
    \            if (!std::isfinite(e.cost)) throw std::invalid_argument(\"nonfinite\
    \ Graph cost\");\n        if (e.cost < C{0} || (binary && e.cost != C{0} && e.cost\
    \ != C{1}))\n            throw std::invalid_argument(\"Graph shortest path cost\"\
    );\n    }\n    auto r = paths<C>(g.size());\n    for (int s : sources) if (!r.dist.at(s))\
    \ {\n        r.dist[s] = C{0}; r.root[s] = s; push(std::pair<C,int>{C{0}, s},\
    \ C{0});\n    }\n    while (!empty()) {\n        auto [d, v] = pop();\n      \
    \  if (d != *r.dist[v]) continue;\n        for (auto a : g[v]) {\n           \
    \ C c = g.cost(a);\n            if (c > std::numeric_limits<C>::max() - d) continue;\n\
    \            C next = d + c;\n            if constexpr (std::is_floating_point_v<C>)\
    \ if (!std::isfinite(next)) continue;\n            if (!r.dist[a.to] || next <\
    \ *r.dist[a.to]) {\n                r.dist[a.to] = next; r.parent[a.to] = v; r.parent_edge[a.to]\
    \ = a.id;\n                r.root[a.to] = r.root[v]; push(std::pair<C,int>{next,\
    \ a.to}, c);\n            }\n        }\n    }\n    return r;\n}\n} // namespace\
    \ graph_detail\n\n// BFS counts arcs, ignoring stored costs. Sources may be empty\
    \ or repeated.\ntemplate<class C, bool D>\nGraphPaths<int> bfs(const Graph<C,D>&\
    \ g, const std::vector<int>& sources) {\n    auto r = graph_detail::paths<int>(g.size());\n\
    \    std::vector<int> q;\n    for (int s : sources) if (!r.dist.at(s)) {\n   \
    \     r.dist[s] = 0; r.root[s] = s; q.push_back(s);\n    }\n    for (std::size_t\
    \ i = 0; i < q.size(); ++i) {\n        int v = q[i];\n        for (auto a : g[v])\
    \ if (!r.dist[a.to]) {\n            r.dist[a.to] = *r.dist[v] + 1; r.parent[a.to]\
    \ = v;\n            r.parent_edge[a.to] = a.id; r.root[a.to] = r.root[v]; q.push_back(a.to);\n\
    \        }\n    }\n    return r;\n}\ntemplate<class C, bool D> GraphPaths<int>\
    \ bfs(const Graph<C,D>& g, int s) {\n    return bfs(g, std::vector<int>{s});\n\
    }\ntemplate<class C, bool D>\nGraphPaths<C> dijkstra(const Graph<C,D>& g, const\
    \ std::vector<int>& sources) {\n    using Item = std::pair<C,int>;\n    std::priority_queue<Item,\
    \ std::vector<Item>, std::greater<Item>> q;\n    return graph_detail::search(g,\
    \ sources, false, [&](Item x, C){ q.push(x); },\n        [&]{ auto x = q.top();\
    \ q.pop(); return x; }, [&]{ return q.empty(); });\n}\ntemplate<class C, bool\
    \ D> GraphPaths<C> dijkstra(const Graph<C,D>& g, int s) {\n    return dijkstra(g,\
    \ std::vector<int>{s});\n}\ntemplate<class C, bool D>\nGraphPaths<C> zero_one_bfs(const\
    \ Graph<C,D>& g, const std::vector<int>& sources) {\n    using Item = std::pair<C,int>;\n\
    \    std::deque<Item> q;\n    return graph_detail::search(g, sources, true, [&](Item\
    \ x, C c){\n        if (c == C{0}) q.push_front(x); else q.push_back(x);\n   \
    \ }, [&]{ auto x = q.front(); q.pop_front(); return x; }, [&]{ return q.empty();\
    \ });\n}\ntemplate<class C, bool D> GraphPaths<C> zero_one_bfs(const Graph<C,D>&\
    \ g, int s) {\n    return zero_one_bfs(g, std::vector<int>{s});\n}\n\nstruct GraphDFS\
    \ {\n    std::vector<int> preorder, postorder, parent, parent_edge, root, depth,\
    \ tin, tout;\n};\n// Visits specified roots first, then every remaining vertex\
    \ in increasing order.\n// The DFS subtree is preorder[tin[v]..tout[v]); no recursive\
    \ calls are used.\ntemplate<class C, bool D>\nGraphDFS dfs_forest(const Graph<C,D>&\
    \ g, const std::vector<int>& roots = {}) {\n    const int n = g.size();\n    GraphDFS\
    \ r;\n    r.parent.assign(n, -1); r.parent_edge.assign(n, -1); r.root.assign(n,\
    \ -1);\n    r.depth.resize(n); r.tin.resize(n); r.tout.resize(n);\n    std::vector<int>\
    \ starts = roots;\n    for (int s : roots) if (s < 0 || s >= n) throw std::out_of_range(\"\
    DFS root\");\n    for (int v = 0; v < n; ++v) starts.push_back(v);\n    struct\
    \ Frame { int v; std::size_t next; };\n    std::vector<Frame> stack;\n    auto\
    \ enter = [&](int v, int root) {\n        r.root[v] = root; r.tin[v] = static_cast<int>(r.preorder.size());\n\
    \        r.preorder.push_back(v); stack.push_back({v, 0});\n    };\n    for (int\
    \ s : starts) if (r.root[s] == -1) {\n        enter(s, s);\n        while (!stack.empty())\
    \ {\n            auto& f = stack.back(); int v = f.v;\n            if (f.next\
    \ == g[v].size()) {\n                r.tout[v] = static_cast<int>(r.preorder.size());\n\
    \                r.postorder.push_back(v); stack.pop_back();\n            } else\
    \ {\n                auto a = g[v][f.next++];\n                if (r.root[a.to]\
    \ != -1) continue;\n                r.parent[a.to] = v; r.parent_edge[a.to] =\
    \ a.id; r.depth[a.to] = r.depth[v] + 1;\n                enter(a.to, s);\n   \
    \         }\n        }\n    }\n    return r;\n}\n\n// Weak components for directed\
    \ graphs, ordinary components for undirected ones.\ntemplate<class C, bool D>\n\
    std::vector<std::vector<int>> connected_components(const Graph<C,D>& g) {\n  \
    \  UnionFind uf(g.size());\n    for (const auto& e : g.edges()) uf.merge(e.from,\
    \ e.to);\n    auto groups = uf.groups();\n    return {groups.begin(), groups.end()};\n\
    }\ntemplate<class C, bool D> SCCIds scc_ids(const Graph<C,D>& g) {\n    return\
    \ scc_ids(g.adjacency());\n}\ntemplate<class C, bool D> SCCDecomposition strongly_connected_components(const\
    \ Graph<C,D>& g) {\n    return strongly_connected_components(g.adjacency());\n\
    }\ntemplate<class C> TopologicalOrder topological_sort(const Graph<C,true>& g,\
    \ bool lexicographic = false) {\n    return topological_sort(g.adjacency(), lexicographic);\n\
    }\ntemplate<class C> Lowlink lowlink(const Graph<C,false>& g) {\n    const auto\
    \ edges = g.endpoints(); return Lowlink(g.size(), edges);\n}\ntemplate<class C,\
    \ bool D> BipartiteColoring bipartite_coloring(const Graph<C,D>& g) {\n    const\
    \ auto edges = g.endpoints(); return bipartite_coloring(g.size(), edges);\n}\n\
    // Generic costs, stable ties by ID. No cost sum is formed (avoids sum overflow).\n\
    template<class C, class Compare = std::less<>>\nKruskalForest kruskal_forest(const\
    \ Graph<C,false>& g, Compare before = {}) {\n    if constexpr (std::is_floating_point_v<C>)\n\
    \        for (const auto& e : g.edges())\n            if (!std::isfinite(e.cost))\
    \ throw std::invalid_argument(\"nonfinite Graph cost\");\n    std::vector<int>\
    \ ids(g.edge_count()); std::iota(ids.begin(), ids.end(), 0);\n    std::sort(ids.begin(),\
    \ ids.end(), [&](int a, int b) {\n        const auto &x = g.edge(a).cost, &y =\
    \ g.edge(b).cost;\n        if (before(x, y)) return true;\n        if (before(y,\
    \ x)) return false;\n        return a < b;\n    });\n    UnionFind uf(g.size());\
    \ KruskalForest r{g.size(), {}};\n    for (int id : ids) {\n        const auto&\
    \ e = g.edge(id);\n        if (uf.merge(e.from, e.to)) { --r.components; r.edge_ids.push_back(id);\
    \ }\n    }\n    return r;\n}\ntemplate<class C, bool D> std::vector<EulerTrail>\
    \ minimum_euler_trail_cover(const Graph<C,D>& g) {\n    const auto edges = g.endpoints();\n\
    \    return minimum_euler_trail_cover(g.size(), edges, D ? EulerGraph::directed\
    \ : EulerGraph::undirected);\n}\n\n} // namespace eez::daily\n#line 2 \"daily/graph/GraphAdapters.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/GraphAdapters.hpp.html\n#line\
    \ 2 \"daily/graph/BellmanFord.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BellmanFord.hpp.html\n\
    #line 9 \"daily/graph/BellmanFord.hpp\"\n\nnamespace eez::daily {\n\nstruct BellmanFordEdge\
    \ { int from, to; long long cost; };\n\nstruct BellmanFordResult {\n    enum class\
    \ State { unreachable, finite, negative_infinity };\n    int source;\n    std::vector<State>\
    \ state;\n    std::vector<long long> distance;\n    std::vector<int> parent;\n\
    \    std::vector<std::size_t> parent_edge;\n\n    // Empty for a nonfinite target\
    \ or the empty path to the source.\n    std::vector<std::size_t> edge_path(int\
    \ target) const {\n        if (state.at(target) != State::finite) return {};\n\
    \        std::vector<std::size_t> p;\n        for (int v = target; v != source;\
    \ v = parent[v]) p.push_back(parent_edge[v]);\n        std::reverse(p.begin(),\
    \ p.end());\n        return p;\n    }\n};\n\ninline BellmanFordResult bellman_ford(int\
    \ n, std::span<const BellmanFordEdge> edges, int source) {\n    using State =\
    \ BellmanFordResult::State;\n    if (n < 0 || source < 0 || source >= n) throw\
    \ std::invalid_argument(\"invalid graph size or source\");\n    const auto check\
    \ = [&](int v) {\n        if (v < 0 || v >= n) throw std::out_of_range(\"Bellman-Ford\
    \ vertex\");\n    };\n    std::vector<std::vector<int>> adj(n);\n    for (auto\
    \ [u, v, w] : edges) {\n        check(u); check(v);\n        adj[u].push_back(v);\n\
    \    }\n    BellmanFordResult res{source, std::vector<State>(n), std::vector<long\
    \ long>(n),\n                          std::vector<int>(n, -1), std::vector<std::size_t>(n,\
    \ edges.size())};\n    res.state[source] = State::finite;\n    std::vector<int>\
    \ affected;\n    for (int k = 0; k < n; ++k) {\n        bool changed = false;\n\
    \        for (std::size_t i = 0; i < edges.size(); ++i) {\n            auto [u,\
    \ v, w] = edges[i];\n            if (res.state[u] != State::finite || res.state[v]\
    \ == State::negative_infinity) continue;\n            auto d = res.distance[u];\n\
    \            if ((w > 0 && d > std::numeric_limits<long long>::max() - w) ||\n\
    \                (w < 0 && d < std::numeric_limits<long long>::min() - w))\n \
    \               throw std::overflow_error(\"Bellman-Ford relaxation overflow\"\
    );\n            d += w;\n            if (res.state[v] == State::unreachable ||\
    \ d < res.distance[v]) {\n                changed = true;\n                if\
    \ (k == n - 1) {\n                    // Mark on enqueue, including during this\
    \ scan, so a\n                    // vertex with many relaxable incoming edges\
    \ is visited once.\n                    res.state[v] = State::negative_infinity;\n\
    \                    affected.push_back(v);\n                } else {\n      \
    \              res.state[v] = State::finite;\n                    res.distance[v]\
    \ = d; res.parent[v] = u; res.parent_edge[v] = i;\n                }\n       \
    \     }\n        }\n        if (!changed) return res;\n    }\n    for (std::size_t\
    \ i = 0; i < affected.size(); ++i)\n        for (int v : adj[affected[i]])\n \
    \           if (res.state[v] != State::negative_infinity) {\n                res.state[v]\
    \ = State::negative_infinity;\n                affected.push_back(v);\n      \
    \      }\n    return res;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/graph/FloydWarshall.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/FloydWarshall.hpp.html\n#line\
    \ 9 \"daily/graph/FloydWarshall.hpp\"\n\nnamespace eez::daily {\n\nclass FloydWarshall\
    \ {\npublic:\n    struct Edge { int from, to; long long cost; };\n    enum class\
    \ State { unreachable, finite, negative_infinity };\n\nprivate:\n    std::vector<std::vector<std::optional<long\
    \ long>>> dist_;\n    std::vector<std::vector<int>> next_;\n    void check(int\
    \ u, int v) const {\n        if (u < 0 || v < 0 || u >= size() || v >= size())\n\
    \            throw std::out_of_range(\"Floyd-Warshall vertex\");\n    }\n    static\
    \ long long add(long long x,long long y) {\n        if ((y > 0 && x > std::numeric_limits<long\
    \ long>::max()-y) ||\n            (y < 0 && x < std::numeric_limits<long long>::min()-y))\n\
    \            throw std::overflow_error(\"Floyd-Warshall distance overflow\");\n\
    \        return x+y;\n    }\n\npublic:\n    FloydWarshall(int n, std::span<const\
    \ Edge> edges) {\n        if (n < 0) throw std::invalid_argument(\"negative graph\
    \ size\");\n        dist_.assign(n, std::vector<std::optional<long long>>(n));\n\
    \        next_.assign(n, std::vector<int>(n,-1));\n        for (int i=0;i<n;++i)\
    \ { dist_[i][i]=0; next_[i][i]=i; }\n        for (auto [u,v,w]:edges) {\n    \
    \        check(u,v);\n            if (!dist_[u][v] || w < *dist_[u][v]) {\n  \
    \              dist_[u][v]=w; next_[u][v]=v;\n            }\n        }\n     \
    \   std::vector<std::vector<int>> adj(n), rev(n);\n        for (int u=0;u<n;++u)\
    \ for (int v=0;v<n;++v) if (u!=v && dist_[u][v]) {\n            adj[u].push_back(v);\
    \ rev[v].push_back(u);\n        }\n        std::vector<int> bad;\n        for\
    \ (int k=0;k<n;++k) {\n            // Do not use a negative closed walk as an\
    \ intermediate pivot:\n            // repeatedly reusing it would amplify distances\
    \ spuriously.\n            if (*dist_[k][k]<0) { bad.push_back(k); continue; }\n\
    \            for (int u=0;u<n;++u) if (dist_[u][k]) {\n                const auto\
    \ a=*dist_[u][k];\n                for (int v=0;v<n;++v) if (dist_[k][v]) {\n\
    \                    auto d=add(a,*dist_[k][v]);\n                    if (!dist_[u][v]\
    \ || d < *dist_[u][v]) {\n                        dist_[u][v]=d; next_[u][v]=next_[u][k];\n\
    \                    }\n                }\n            }\n        }\n        const\
    \ auto reachable=[&](int s,const auto& g) {\n            std::vector<bool> seen(n);\n\
    \            std::vector<int> queue{s};\n            seen[s]=true;\n         \
    \   for (std::size_t i=0;i<queue.size();++i)\n                for (int v:g[queue[i]])\
    \ if (!seen[v]) {\n                    seen[v]=true; queue.push_back(v);\n   \
    \             }\n            return seen;\n        };\n        for (int k:bad)\
    \ {\n            auto from=reachable(k,adj), to=reachable(k,rev);\n          \
    \  for (int u=0;u<n;++u) if (to[u])\n                for (int v=0;v<n;++v) if\
    \ (from[v]) next_[u][v]=-2;\n        }\n    }\n\n    int size() const { return\
    \ int(dist_.size()); }\n\n    State state(int u,int v) const {\n        check(u,v);\n\
    \        return next_[u][v]==-2 ? State::negative_infinity :\n               next_[u][v]==-1\
    \ ? State::unreachable : State::finite;\n    }\n\n    std::optional<long long>\
    \ distance(int u,int v) const {\n        return state(u,v)==State::finite ? dist_[u][v]\
    \ : std::nullopt;\n    }\n\n    std::vector<int> path(int u,int v) const {\n \
    \       if (state(u,v)!=State::finite) return {};\n        std::vector<int> p{u};\n\
    \        while (u!=v) { u=next_[u][v]; p.push_back(u); }\n        return p;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/graph/MaxFlow.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n#line 9 \"\
    daily/graph/MaxFlow.hpp\"\n\nnamespace eez::daily {\n\n// Dinic's algorithm with\
    \ an explicit DFS stack.\nclass MaxFlow {\n    struct Arc { int to; long long\
    \ cap; };\n    std::vector<std::vector<std::size_t>> adj_;\n    std::vector<Arc>\
    \ arcs_;\n\n    void check(int v) const {\n        if (v < 0 || static_cast<std::size_t>(v)\
    \ >= adj_.size())\n            throw std::out_of_range(\"max-flow vertex\");\n\
    \    }\n\npublic:\n    struct Edge { int from, to; long long capacity, flow; };\n\
    \n    explicit MaxFlow(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative graph size\");\n        adj_.resize(n);\n    }\n\n    std::size_t add_edge(int\
    \ u, int v, long long cap) {\n        check(u); check(v);\n        if (cap < 0)\
    \ throw std::invalid_argument(\"negative capacity\");\n        const auto i =\
    \ arcs_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i + 1);\n   \
    \     arcs_.push_back({v, cap}); arcs_.push_back({u, 0});\n        return i /\
    \ 2;\n    }\n\n    std::size_t edge_count() const { return arcs_.size() / 2; }\n\
    \    Edge edge(std::size_t i) const {\n        if (i >= edge_count()) throw std::out_of_range(\"\
    max-flow edge\");\n        const auto &a = arcs_[2 * i], &b = arcs_[2 * i + 1];\n\
    \        return {b.to, a.to, a.cap + b.cap, b.cap};\n    }\n\n    // Returns the\
    \ additional flow, up to limit, in the current residual network.\n    long long\
    \ flow(int s, int t, long long limit = std::numeric_limits<long long>::max())\
    \ {\n        check(s); check(t);\n        if (s == t || limit < 0) throw std::invalid_argument(\"\
    invalid max-flow terminals or limit\");\n        std::vector<int> level(adj_.size());\n\
    \        std::vector<std::size_t> next(adj_.size()), path;\n        std::vector<long\
    \ long> cap;\n        long long sent = 0;\n        while (sent < limit) {\n  \
    \          std::fill(level.begin(), level.end(), -1);\n            std::queue<int>\
    \ q;\n            q.push(s); level[s] = 0;\n            while (!q.empty()) {\n\
    \                const int u = q.front(); q.pop();\n                for (auto\
    \ i : adj_[u]) {\n                    auto [v, c] = arcs_[i];\n              \
    \      if (c > 0 && level[v] == -1) {\n                        level[v] = level[u]\
    \ + 1;\n                        q.push(v);\n                    }\n          \
    \      }\n            }\n            if (level[t] == -1) break;\n            std::fill(next.begin(),\
    \ next.end(), 0);\n            while (sent < limit) {\n                path.clear();\
    \ cap.clear(); cap.push_back(limit - sent);\n                int u = s;\n    \
    \            while (u != t) {\n                    auto& p = next[u];\n      \
    \              while (p < adj_[u].size()) {\n                        auto [v,\
    \ c] = arcs_[adj_[u][p]];\n                        if (c > 0 && level[v] == level[u]\
    \ + 1) break;\n                        ++p;\n                    }\n         \
    \           if (p == adj_[u].size()) {\n                        if (path.empty())\
    \ break;\n                        u = arcs_[path.back() ^ 1].to;\n           \
    \             path.pop_back(); cap.pop_back();\n                        ++next[u];\n\
    \                    } else {\n                        auto i = adj_[u][p];\n\
    \                        path.push_back(i);\n                        cap.push_back(std::min(cap.back(),\
    \ arcs_[i].cap));\n                        u = arcs_[i].to;\n                \
    \    }\n                }\n                if (u != t) break;\n              \
    \  const auto f = cap.back();\n                for (auto i : path) {\n       \
    \             arcs_[i].cap -= f;\n                    arcs_[i ^ 1].cap += f;\n\
    \                }\n                sent += f;\n            }\n        }\n   \
    \     return sent;\n    }\n\n    // Source-side reachability in the current residual\
    \ graph.\n    std::vector<bool> min_cut(int s) const {\n        check(s);\n  \
    \      std::vector<bool> reachable(adj_.size());\n        std::queue<int> q;\n\
    \        q.push(s); reachable[s] = true;\n        while (!q.empty()) {\n     \
    \       int u = q.front(); q.pop();\n            for (auto i : adj_[u]) {\n  \
    \              auto [v, c] = arcs_[i];\n                if (c > 0 && !reachable[v])\
    \ {\n                    reachable[v] = true;\n                    q.push(v);\n\
    \                }\n            }\n        }\n        return reachable;\n    }\n\
    };\n\n} // namespace eez::daily\n#line 2 \"daily/graph/MinCostFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinCostFlow.hpp.html\n\
    #line 12 \"daily/graph/MinCostFlow.hpp\"\n\nnamespace eez::daily {\n\nclass MinCostFlow\
    \ {\n    using Int = long long;\n    using Id = std::size_t;\n    static constexpr\
    \ Int lo=std::numeric_limits<Int>::min(), hi=std::numeric_limits<Int>::max();\n\
    \    struct Arc { int to; Int cap,cost; };\n    std::vector<std::vector<Id>> adj_;\n\
    \    std::vector<Arc> arc_;\n\n    void check(int v) const {\n        if (v<0\
    \ || Id(v)>=adj_.size()) throw std::out_of_range(\"min-cost flow vertex\");\n\
    \    }\n    static Int add(Int a,Int b) {\n        if ((b>0 && a>hi-b) || (b<0\
    \ && a<lo-b))\n            throw std::overflow_error(\"min-cost flow addition\
    \ overflow\");\n        return a+b;\n    }\n    static Int subtract(Int a,Int\
    \ b) {\n        if ((b>0 && a<lo+b) || (b<0 && a>hi+b))\n            throw std::overflow_error(\"\
    min-cost flow difference overflow\");\n        return a-b;\n    }\n    // Evaluate\
    \ a+b-c without rejecting cancellable intermediate overflow.\n    static Int reweight(Int\
    \ a,Int b,Int c) {\n        if ((a<0)==(b<0) && (a<0)==(c<0))\n            return\
    \ add(subtract(a,c),b);\n        return subtract(add(a,b),c);\n    }\n    static\
    \ Int product(Int d,Int n) {\n        if (d<lo/n || d>hi/n) throw std::overflow_error(\"\
    min-cost flow product overflow\");\n        return d*n;\n    }\n\npublic:\n  \
    \  struct Edge { int from,to; Int capacity,flow,cost; };\n    struct Point { Int\
    \ flow,cost; };\n\n    explicit MinCostFlow(int n) {\n        if (n<0) throw std::invalid_argument(\"\
    negative graph size\");\n        adj_.resize(n);\n    }\n\n    Id add_edge(int\
    \ u,int v,Int cap,Int cost) {\n        check(u); check(v);\n        if (cap<0\
    \ || cost==lo) throw std::invalid_argument(\"invalid capacity or cost\");\n  \
    \      Id i=arc_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i+1);\n\
    \        arc_.push_back({v,cap,cost}); arc_.push_back({u,0,-cost});\n        return\
    \ i/2;\n    }\n\n    Id edge_count() const { return arc_.size()/2; }\n    Edge\
    \ edge(Id i) const {\n        if (i>=edge_count()) throw std::out_of_range(\"\
    min-cost flow edge\");\n        const auto& a=arc_[2*i]; const auto& b=arc_[2*i+1];\n\
    \        return {b.to,a.to,a.cap+b.cap,b.cap,a.cost};\n    }\n\n    // Additional\
    \ flow/cost from the current residual graph. Consecutive\n    // augmentations\
    \ of equal marginal cost are coalesced into one segment.\n    std::vector<Point>\
    \ slope(int s,int t,Int limit) {\n        check(s); check(t);\n        if (s==t\
    \ || limit<0) throw std::invalid_argument(\"invalid terminals or limit\");\n \
    \       std::vector<Point> curve{{0,0}};\n        if (limit==0) return curve;\n\
    \        const int n=int(adj_.size());\n        std::vector<Int> h(n);\n     \
    \   if (std::any_of(arc_.begin(),arc_.end(),[](Arc a) { return a.cap>0 && a.cost<0;\
    \ })) {\n            // Shortest distances from an implicit super-source to all\
    \ vertices.\n            for (int step=0;step<n;++step) {\n                bool\
    \ changed=false;\n                for (Id i=0;i<arc_.size();++i) {\n         \
    \           int u=arc_[i^1].to;\n                    auto [v,c,w]=arc_[i];\n \
    \                   if (c==0) continue;\n                    Int candidate=add(h[u],w);\n\
    \                    if (candidate<h[v]) {\n                        if (step==n-1)\
    \ throw std::invalid_argument(\"negative residual cycle\");\n                \
    \        h[v]=candidate; changed=true;\n                    }\n              \
    \  }\n                if (!changed) break;\n            }\n        }\n       \
    \ std::vector<std::optional<Int>> d(n);\n        std::vector<Id> prev(n);\n  \
    \      std::optional<Int> last;\n        Int f=0,cost=0;\n        while (f<limit)\
    \ {\n            std::fill(d.begin(),d.end(),std::nullopt);\n            using\
    \ Node=std::pair<Int,int>;\n            std::priority_queue<Node,std::vector<Node>,std::greater<Node>>\
    \ q;\n            d[s]=0; q.emplace(0,s);\n            while (!q.empty()) {\n\
    \                auto [du,u]=q.top(); q.pop();\n                if (du!=*d[u])\
    \ continue;\n                for (Id i:adj_[u]) {\n                    auto [v,c,w]=arc_[i];\n\
    \                    if (c==0) continue;\n                    Int nd=add(du,reweight(w,h[u],h[v]));\n\
    \                    if (!d[v] || nd<*d[v]) { d[v]=nd; prev[v]=i; q.emplace(nd,v);\
    \ }\n                }\n            }\n            if (!d[t]) break;\n       \
    \     for (int v=0;v<n;++v) if (d[v]) h[v]=add(h[v],*d[v]);\n            Int send=limit-f;\n\
    \            for (int v=t;v!=s;v=arc_[prev[v]^1].to) send=std::min(send,arc_[prev[v]].cap);\n\
    \            Int marginal=subtract(h[t],h[s]);\n            cost=add(cost,product(marginal,send));\n\
    \            for (int v=t;v!=s;v=arc_[prev[v]^1].to) {\n                arc_[prev[v]].cap-=send;\
    \ arc_[prev[v]^1].cap+=send;\n            }\n            f+=send;\n          \
    \  if (last && *last==marginal) curve.pop_back();\n            curve.push_back({f,cost});\n\
    \            last=marginal;\n        }\n        return curve;\n    }\n\n    Point\
    \ flow(int s,int t,Int limit) { return slope(s,t,limit).back(); }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"daily/graph/ShortestPath.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n\
    #line 14 \"daily/graph/ShortestPath.hpp\"\n\nnamespace eez::daily {\nstruct WeightedArc\
    \ { int to; std::int64_t cost; };\nusing WeightedDigraph = std::vector<std::vector<WeightedArc>>;\n\
    struct ShortestPaths {\n    std::vector<std::optional<std::int64_t>> dist;\n \
    \   std::vector<int> parent; // -1 at sources and unreachable vertices\n    std::vector<int>\
    \ path(int to) const {\n        if (!dist.at(to)) return {};\n        std::vector<int>\
    \ vs;\n        for (int v = to; v != -1; v = parent[v]) vs.push_back(v);\n   \
    \     std::reverse(vs.begin(), vs.end()); return vs;\n    }\n};\n\ninline ShortestPaths\
    \ bfs(const std::vector<std::vector<int>>& g, const std::vector<int>& sources)\
    \ {\n    ShortestPaths r; r.dist.resize(g.size()); r.parent.assign(g.size(), -1);\n\
    \    std::queue<int> q;\n    for (int s : sources) if (!r.dist.at(s)) { r.dist[s]\
    \ = 0; q.push(s); }\n    while (!q.empty()) {\n        int v = q.front(); q.pop();\n\
    \        for (int u : g[v]) if (!r.dist.at(u)) {\n            r.dist[u] = *r.dist[v]+1;\
    \ r.parent[u] = v; q.push(u);\n        }\n    }\n    return r;\n}\ninline ShortestPaths\
    \ bfs(const std::vector<std::vector<int>>& g, int source) {\n    return bfs(g,\
    \ std::vector<int>{source});\n}\n\nnamespace shortest_path_detail {\nusing Item\
    \ = std::pair<std::int64_t,int>;\ntemplate<class Push, class Pop, class Empty>\n\
    ShortestPaths search(const WeightedDigraph& g, const std::vector<int>& sources,\n\
    \                     bool binary, Push push, Pop pop, Empty empty) {\n    ShortestPaths\
    \ r; r.dist.resize(g.size()); r.parent.assign(g.size(), -1);\n    for (int s :\
    \ sources) if (!r.dist.at(s)) { r.dist[s] = 0; push(Item{0,s}, 0); }\n    while\
    \ (!empty()) {\n        auto [d,v] = pop();\n        if (d != *r.dist[v]) continue;\n\
    \        for (auto [w,c] : g[v]) {\n            auto& best = r.dist.at(w);\n \
    \           if (c < 0 || (binary && c > 1)) throw std::invalid_argument(\"edge\
    \ cost\");\n            if (c > std::numeric_limits<std::int64_t>::max() - d)\
    \ continue;\n            if (!best || d+c < *best) {\n                best = d+c;\
    \ r.parent[w] = v; push(Item{*best,w}, c);\n            }\n        }\n    }\n\
    \    return r;\n}\n} // namespace shortest_path_detail\n\ninline ShortestPaths\
    \ dijkstra(const WeightedDigraph& g, const std::vector<int>& sources) {\n    using\
    \ namespace shortest_path_detail;\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n    return search(g, sources, false, [&](Item x, auto){q.push(x);},\n  \
    \                [&]{auto x = q.top(); q.pop(); return x;}, [&]{return q.empty();});\n\
    }\ninline ShortestPaths dijkstra(const WeightedDigraph& g, int source) {\n   \
    \ return dijkstra(g, std::vector<int>{source});\n}\ninline ShortestPaths zero_one_bfs(const\
    \ WeightedDigraph& g, const std::vector<int>& sources) {\n    using namespace\
    \ shortest_path_detail;\n    std::deque<Item> q;\n    return search(g, sources,\
    \ true, [&](Item x, auto c){if (c) q.push_back(x); else q.push_front(x);},\n \
    \                 [&]{auto x = q.front(); q.pop_front(); return x;}, [&]{return\
    \ q.empty();});\n}\ninline ShortestPaths zero_one_bfs(const WeightedDigraph& g,\
    \ int source) {\n    return zero_one_bfs(g, std::vector<int>{source});\n}\n} //\
    \ namespace eez::daily\n#line 9 \"daily/graph/GraphAdapters.hpp\"\n#include <concepts>\n\
    #line 12 \"daily/graph/GraphAdapters.hpp\"\n\nnamespace eez::daily {\n\nnamespace\
    \ graph_detail {\ntemplate<std::integral C> long long int64_cost(C c) {\n    static_assert(!std::is_same_v<C,bool>,\
    \ \"integer costs required\");\n    if (!std::in_range<long long>(c)) throw std::overflow_error(\"\
    Graph cost exceeds int64\");\n    return static_cast<long long>(c);\n}\ntemplate<class\
    \ E, std::integral C, bool D>\nstd::vector<E> weighted_edges(const Graph<C,D>&\
    \ g) {\n    std::vector<E> edges;\n    for (const auto& e : g.edges()) {\n   \
    \     auto w = int64_cost(e.cost);\n        edges.push_back({e.from, e.to, w});\n\
    \        if constexpr (!D) edges.push_back({e.to, e.from, w});\n    }\n    return\
    \ edges;\n}\n} // namespace graph_detail\n\n// Lossless adapters for existing\
    \ signed-64-bit graph algorithms.\ntemplate<std::integral C, bool D> WeightedDigraph\
    \ weighted_digraph(const Graph<C,D>& g) {\n    WeightedDigraph result(g.size());\n\
    \    for (int v = 0; v < g.size(); ++v) {\n        result[v].reserve(g[v].size());\n\
    \        for (auto a : g[v]) result[v].push_back({a.to, graph_detail::int64_cost(g.cost(a))});\n\
    \    }\n    return result;\n}\ntemplate<std::integral C, bool D>\nBellmanFordResult\
    \ bellman_ford(const Graph<C,D>& g, int source) {\n    auto edges = graph_detail::weighted_edges<BellmanFordEdge>(g);\n\
    \    auto r = bellman_ford(g.size(), edges, source);\n    // Restore logical IDs,\
    \ including the reverse arcs of undirected edges.\n    for (auto& id : r.parent_edge)\
    \ {\n        if (id == edges.size()) id = g.edge_count();\n        else if constexpr\
    \ (!D) id /= 2;\n    }\n    return r;\n}\ntemplate<std::integral C, bool D> FloydWarshall\
    \ floyd_warshall(const Graph<C,D>& g) {\n    auto edges = graph_detail::weighted_edges<FloydWarshall::Edge>(g);\n\
    \    return FloydWarshall(g.size(), edges);\n}\n// Each directed edge cost is\
    \ its capacity; IDs are preserved in the network.\ntemplate<std::integral C> MaxFlow\
    \ max_flow_network(const Graph<C,true>& g) {\n    MaxFlow result(g.size());\n\
    \    for (const auto& e : g.edges()) result.add_edge(e.from, e.to, graph_detail::int64_cost(e.cost));\n\
    \    return result;\n}\n// cost is the per-unit cost; capacity(edge_id) supplies\
    \ an integral capacity.\ntemplate<std::integral C, class Capacity>\nMinCostFlow\
    \ min_cost_flow_network(const Graph<C,true>& g, Capacity capacity) {\n    MinCostFlow\
    \ result(g.size());\n    for (const auto& e : g.edges())\n        result.add_edge(e.from,\
    \ e.to, graph_detail::int64_cost(capacity(e.id)),\n                        graph_detail::int64_cost(e.cost));\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 3 \"tests/graph_template.cpp\"\
    \n#include <cassert>\n#include <climits>\n#line 6 \"tests/graph_template.cpp\"\
    \n#include <random>\n#include <sstream>\n#include <string>\n\nusing namespace\
    \ eez::daily;\nusing ll = long long;\nstd::mt19937 rng(981723);\nint pick(int\
    \ n) { return static_cast<int>(rng() % n); }\n\ntemplate<class Exception, class\
    \ F> void throws(F f) {\n    bool caught = false;\n    try { f(); } catch (const\
    \ Exception&) { caught = true; }\n    assert(caught);\n}\n\ntemplate<class C,\
    \ bool D> void check_storage(const Graph<C,D>& g) {\n    const auto csr = g.csr();\n\
    \    auto adj = g.adjacency(); auto weighted = g.weighted_adjacency();\n    auto\
    \ indeg = g.in_degrees(), outdeg = g.out_degrees();\n    std::vector<int> count(g.edge_count()),\
    \ in(g.size());\n    assert(csr.size() == g.size() && g.endpoints().size() ==\
    \ g.edges().size());\n    for (int v = 0; v < g.size(); ++v) {\n        assert(csr[v].size()\
    \ == g[v].size() && outdeg[v] == g[v].size());\n        for (std::size_t i = 0;\
    \ i < g[v].size(); ++i) {\n            auto a = g[v][i]; const auto& e = g.edge(a.id);\n\
    \            assert(e.id == a.id);\n            assert((e.from == v && e.to ==\
    \ a.to) || (!D && e.to == v && e.from == a.to));\n            assert(csr[v][i].to\
    \ == a.to && csr[v][i].id == a.id);\n            assert(adj[v][i] == a.to && weighted[v][i].first\
    \ == a.to);\n            assert(weighted[v][i].second == e.cost);\n          \
    \  ++count[a.id]; ++in[a.to];\n        }\n    }\n    for (int c : count) assert(c\
    \ == (D ? 1 : 2));\n    for (int v = 0; v < g.size(); ++v) assert(indeg[v] ==\
    \ static_cast<std::size_t>(in[v]));\n}\n\ntemplate<class C, bool D, class T>\n\
    void check_path(const Graph<C,D>& g, const GraphPaths<T>& r, int v, bool hops\
    \ = false) {\n    auto vs = r.path(v), es = r.edge_path(v);\n    if (!r.dist[v])\
    \ { assert(vs.empty() && es.empty() && r.root[v] == -1); return; }\n    assert(vs.size()\
    \ == es.size() + 1 && vs.back() == v && vs.front() == r.root[v]);\n    assert(es.size()\
    \ < static_cast<std::size_t>(g.size()));\n    T distance = 0;\n    for (std::size_t\
    \ i = 0; i < es.size(); ++i) {\n        const auto& e = g.edge(es[i]);\n     \
    \   assert((e.from == vs[i] && e.to == vs[i+1]) ||\n               (!D && e.to\
    \ == vs[i] && e.from == vs[i+1]));\n        distance += hops ? T{1} : static_cast<T>(e.cost);\n\
    \    }\n    assert(distance == *r.dist[v]);\n}\n\nvoid boundaries() {\n    UndirectedGraph<>\
    \ g(3);\n    assert(g.add_edge(0, 1, 7) == 0 && g.add_edge(0, 1, 2) == 1);\n \
    \   assert(g.add_edge(1, 1, 0) == 2);\n    g.set_cost(0, 9); check_storage(g);\n\
    \    assert(g.cost(g[1][0]) == 9);\n    assert(g.add_vertex() == 3 && g.size()\
    \ == 4);\n    auto snapshot = g.csr();\n    g.add_edge(2, 3); assert(snapshot[2].empty());\n\
    \    throws<std::invalid_argument>([]{ Graph<> bad(-1); });\n    throws<std::invalid_argument>([&]{\
    \ g.reserve_edges(-1); });\n    throws<std::out_of_range>([&]{ g.add_edge(4, 0);\
    \ });\n    assert(g.edge_count() == 4);\n    throws<std::out_of_range>([&]{ (void)g[-1];\
    \ });\n    throws<std::out_of_range>([&]{ (void)g.edge(-1); });\n    throws<std::out_of_range>([&]{\
    \ (void)snapshot[-1]; });\n    throws<std::out_of_range>([&]{ (void)bfs(g, -1);\
    \ });\n    throws<std::out_of_range>([&]{ (void)dfs_forest(g, {4}); });\n    std::vector<int>\
    \ ids{77}, vertices{1, 0};\n    auto sub = g.induced(vertices, ids);\n    assert((ids\
    \ == std::vector<int>{0, 1, 2}) && sub.edge(0).from == 1);\n    check_storage(sub);\n\
    \    vertices = {1, 1};\n    throws<std::invalid_argument>([&]{ (void)g.induced(vertices,\
    \ ids); });\n    assert((ids == std::vector<int>{0, 1, 2}));\n    vertices = {};\n\
    \    assert(g.induced(vertices, ids).size() == 0 && ids.empty());\n    assert(bfs(g,\
    \ std::vector<int>{}).path(0).empty());\n    assert(bfs(g, std::vector<int>{0,\
    \ 0}).dist[1] == 1);\n    assert(zero_one_bfs(DirectedGraph<>(1), 0).edge_path(0).empty());\n\
    \    Graph<> empty;\n    check_storage(empty);\n    assert(dfs_forest(empty).preorder.empty()\
    \ && connected_components(empty).empty());\n    assert(scc_ids(empty).count ==\
    \ 0 && lowlink(empty).groups.empty());\n    assert(kruskal_forest(empty).components\
    \ == 0 && bipartite_coloring(empty).bipartite());\n    assert(minimum_euler_trail_cover(empty).empty());\n\
    \    assert(topological_sort(DirectedGraph<>(0)).acyclic());\n\n    std::istringstream\
    \ input(\"1 2 8 2 2 -3\");\n    auto read = DirectedGraph<>::read(input, 2, 2,\
    \ true);\n    assert(read.edge(0).cost == 8 && read.edge(1).cost == -3); check_storage(read);\n\
    \    std::istringstream unweighted(\"0 1 1 1\");\n    assert(Graph<int>::read(unweighted,\
    \ 2, 2, false, 0).edge(1).cost == 1);\n    for (const std::string text : {\"1\"\
    , \"1 2 x\", \"-9223372036854775808 1 0\", \"3 1 0\"}) {\n        std::istringstream\
    \ bad(text);\n        throws<std::exception>([&]{ (void)Graph<>::read(bad, 2,\
    \ 1, true); });\n    }\n    throws<std::invalid_argument>([&]{ (void)Graph<>::read(input,\
    \ 2, -1); });\n    throws<std::invalid_argument>([&]{ (void)Graph<>::read(input,\
    \ 2, 0, false, 2); });\n\n    DirectedGraph<> large(4);\n    large.add_edge(0,\
    \ 1, LLONG_MAX); large.add_edge(1, 2, 1); large.add_edge(1, 3, 0);\n    auto r\
    \ = dijkstra(large, 0);\n    assert(r.dist[1] == LLONG_MAX && !r.dist[2] && r.dist[3]\
    \ == LLONG_MAX);\n    check_path(large, r, 3);\n    large.add_edge(2, 2, -1);\n\
    \    throws<std::invalid_argument>([&]{ (void)dijkstra(large, 0); }); // Unreachable\
    \ negative edge.\n    throws<std::invalid_argument>([&]{ (void)zero_one_bfs(g,\
    \ 0); });\n    DirectedGraph<unsigned long long> wide(2); wide.add_edge(0, 1,\
    \ ULLONG_MAX);\n    assert(dijkstra(wide, 0).dist[1] == ULLONG_MAX);\n    throws<std::overflow_error>([&]{\
    \ (void)weighted_digraph(wide); });\n    DirectedGraph<double> real(3);\n    real.add_edge(0,\
    \ 1, 0.5); real.add_edge(1, 2, 0.25);\n    assert(dijkstra(real, 0).dist[2] ==\
    \ 0.75);\n    real.set_cost(0, std::numeric_limits<double>::quiet_NaN());\n  \
    \  throws<std::invalid_argument>([&]{ (void)dijkstra(real, 0); });\n    Graph<double>\
    \ nan(2); nan.add_edge(0, 1, std::numeric_limits<double>::infinity());\n    throws<std::invalid_argument>([&]{\
    \ (void)kruskal_forest(nan); });\n}\n\ntemplate<bool D> void random_graphs() {\n\
    \    for (int z = 0; z < 700; ++z) {\n        int n = 1 + pick(8), m = pick(23);\n\
    \        Graph<ll,D> g(n);\n        for (int i = 0; i < m; ++i) g.add_edge(pick(n),\
    \ pick(n), pick(2));\n        check_storage(g); check_storage(g.reversed()); check_storage(g.as_undirected());\n\
    \        for (int i = 0; i < m; ++i) {\n            const auto& e = g.edge(i);\
    \ auto rev = g.reversed().edge(i);\n            assert(rev.from == (D ? e.to :\
    \ e.from) && rev.to == (D ? e.from : e.to));\n            assert(rev.cost == e.cost\
    \ && rev.id == e.id);\n        }\n        constexpr int inf = 10000;\n       \
    \ std::vector<std::vector<int>> d(n, std::vector<int>(n, inf)), hop = d;\n   \
    \     for (int v = 0; v < n; ++v) d[v][v] = hop[v][v] = 0;\n        for (int v\
    \ = 0; v < n; ++v) for (auto a : g[v]) {\n            d[v][a.to] = std::min(d[v][a.to],\
    \ static_cast<int>(g.cost(a)));\n            hop[v][a.to] = std::min(hop[v][a.to],\
    \ 1);\n        }\n        for (int k = 0; k < n; ++k) for (int u = 0; u < n; ++u)\
    \ for (int v = 0; v < n; ++v) {\n            d[u][v] = std::min(d[u][v], d[u][k]\
    \ + d[k][v]);\n            hop[u][v] = std::min(hop[u][v], hop[u][k] + hop[k][v]);\n\
    \        }\n        std::vector<int> sources;\n        for (int i = pick(n + 2);\
    \ i > 0; --i) sources.push_back(pick(n));\n        auto a = bfs(g, sources); auto\
    \ b = dijkstra(g, sources); auto c = zero_one_bfs(g, sources);\n        for (int\
    \ v = 0; v < n; ++v) {\n            int best = inf, steps = inf;\n           \
    \ for (int s : sources) { best = std::min(best, d[s][v]); steps = std::min(steps,\
    \ hop[s][v]); }\n            assert(b.dist[v] == c.dist[v]);\n            assert((best\
    \ == inf) == !b.dist[v]);\n            if (b.dist[v]) assert(*b.dist[v] == best);\n\
    \            assert((steps == inf) == !a.dist[v]);\n            if (a.dist[v])\
    \ assert(*a.dist[v] == steps);\n            check_path(g, a, v, true); check_path(g,\
    \ b, v); check_path(g, c, v);\n        }\n        auto dfs = dfs_forest(g, {n-1,\
    \ n-1});\n        assert(static_cast<int>(dfs.preorder.size()) == n && static_cast<int>(dfs.postorder.size())\
    \ == n);\n        std::vector<int> pos(n);\n        for (int i = 0; i < n; ++i)\
    \ pos[dfs.postorder[i]] = i;\n        for (int v = 0; v < n; ++v) {\n        \
    \    assert(dfs.preorder[dfs.tin[v]] == v && dfs.tout[v] > dfs.tin[v]);\n    \
    \        if (int p = dfs.parent[v]; p != -1) {\n                assert(dfs.tin[p]\
    \ < dfs.tin[v] && dfs.tout[v] <= dfs.tout[p]);\n                assert(pos[v]\
    \ < pos[p] && dfs.depth[v] == dfs.depth[p] + 1);\n                const auto&\
    \ e = g.edge(dfs.parent_edge[v]);\n                assert((e.from == p && e.to\
    \ == v) || (!D && e.from == v && e.to == p));\n            }\n        }\n    \
    \    auto scc = strongly_connected_components(g);\n        for (int u = 0; u <\
    \ n; ++u) for (int v = 0; v < n; ++v)\n            assert((scc.id[u] == scc.id[v])\
    \ == (d[u][v] != inf && d[v][u] != inf));\n        auto groups = connected_components(g);\n\
    \        auto weak = g.as_undirected();\n        std::vector<int> component(n);\n\
    \        for (std::size_t i = 0; i < groups.size(); ++i) for (int v : groups[i])\
    \ component[v] = static_cast<int>(i);\n        for (int s = 0; s < n; ++s) {\n\
    \            auto reachable = bfs(weak, s);\n            for (int v = 0; v < n;\
    \ ++v) assert((component[s] == component[v]) == reachable.dist[v].has_value());\n\
    \        }\n        auto trails = minimum_euler_trail_cover(g);\n        std::vector<int>\
    \ used(m);\n        for (const auto& trail : trails) {\n            assert(trail.vertices.size()\
    \ == trail.edges.size() + 1);\n            for (std::size_t i = 0; i < trail.edges.size();\
    \ ++i) {\n                int id = static_cast<int>(trail.edges[i]); ++used.at(id);\n\
    \                const auto& e = g.edge(id); int u = trail.vertices[i], v = trail.vertices[i+1];\n\
    \                assert((e.from == u && e.to == v) || (!D && e.from == v && e.to\
    \ == u));\n            }\n        }\n        for (int use : used) assert(use ==\
    \ 1);\n        auto coloring = bipartite_coloring(g);\n        bool possible =\
    \ false;\n        for (int mask = 0; mask < (1 << n); ++mask) {\n            bool\
    \ valid = true;\n            for (const auto& e : g.edges()) valid &= ((mask >>\
    \ e.from) & 1) != ((mask >> e.to) & 1);\n            possible |= valid;\n    \
    \    }\n        assert(coloring.bipartite() == possible);\n        if constexpr\
    \ (D) {\n            auto topo = topological_sort(g, true);\n            bool\
    \ cyclic = false;\n            for (const auto& e : g.edges()) cyclic |= d[e.to][e.from]\
    \ != inf;\n            assert(topo.acyclic() == !cyclic);\n            if (!cyclic)\
    \ {\n                for (int i = 0; i < n; ++i) pos[topo.order[i]] = i;\n   \
    \             for (const auto& e : g.edges()) assert(pos[e.from] < pos[e.to]);\n\
    \            }\n        } else {\n            auto low = lowlink(g);\n       \
    \     for (int removed = 0; removed < m; ++removed) {\n                Graph<>\
    \ h(n);\n                for (const auto& e : g.edges()) if (e.id != removed)\
    \ h.add_edge(e.from, e.to);\n                assert(low.is_bridge[removed] ==\
    \ (connected_components(h).size() > groups.size()));\n            }\n        }\n\
    \    }\n}\n\nvoid spanning_forests() {\n    for (int z = 0; z < 400; ++z) {\n\
    \        int n = 1 + pick(6), m = pick(11);\n        Graph<int> g(n);\n      \
    \  for (int i = 0; i < m; ++i) g.add_edge(pick(n), pick(n), pick(15) - 7);\n \
    \       auto verify = [&](auto comparator, bool maximum) {\n            auto r\
    \ = kruskal_forest(g, comparator);\n            int components = static_cast<int>(connected_components(g).size());\n\
    \            assert(r.components == components && static_cast<int>(r.edge_ids.size())\
    \ == n - components);\n            int cost = 0; for (int id : r.edge_ids) cost\
    \ += g.edge(id).cost;\n            int best = maximum ? INT_MIN : INT_MAX;\n \
    \           for (int mask = 0; mask < (1 << m); ++mask) {\n                UnionFind\
    \ uf(n); int sum = 0; bool forest = true;\n                for (int i = 0; i <\
    \ m; ++i) if ((mask >> i) & 1) {\n                    const auto& e = g.edge(i);\
    \ forest &= uf.merge(e.from, e.to); sum += e.cost;\n                }\n      \
    \          if (forest && static_cast<int>(uf.component_count()) == components)\n\
    \                    best = maximum ? std::max(best, sum) : std::min(best, sum);\n\
    \            }\n            assert(cost == best);\n        };\n        verify(std::less<>{},\
    \ false); verify(std::greater<>{}, true);\n    }\n    Graph<> ties(3); ties.add_edge(0,\
    \ 1); ties.add_edge(1, 2); ties.add_edge(0, 2);\n    assert((kruskal_forest(ties).edge_ids\
    \ == std::vector<int>{0, 1}));\n}\n\nvoid adapters() {\n    for (int z = 0; z\
    \ < 300; ++z) {\n        int n = 1 + pick(8);\n        DirectedGraph<> g(n);\n\
    \        for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v)\n       \
    \     if (pick(3) == 0) g.add_edge(u, v, pick(19) - 9); // A DAG with negative\
    \ edges.\n        auto all = floyd_warshall(g);\n        for (int s = 0; s < n;\
    \ ++s) {\n            std::vector<std::optional<ll>> want(n); want[s] = 0;\n \
    \           for (int u = 0; u < n; ++u) if (want[u]) for (auto a : g[u]) {\n \
    \               ll next = *want[u] + g.cost(a);\n                if (!want[a.to]\
    \ || next < *want[a.to]) want[a.to] = next;\n            }\n            auto one\
    \ = bellman_ford(g, s);\n            for (int v = 0; v < n; ++v) {\n         \
    \       assert(all.distance(s, v) == want[v]);\n                assert((one.state[v]\
    \ == BellmanFordResult::State::finite) == want[v].has_value());\n            \
    \    if (want[v]) {\n                    assert(one.distance[v] == *want[v]);\
    \ ll total = 0; int u = s;\n                    for (auto id : one.edge_path(v))\
    \ { const auto& e = g.edge(static_cast<int>(id)); assert(e.from == u); u = e.to;\
    \ total += e.cost; }\n                    assert(u == v && total == *want[v]);\n\
    \                }\n            }\n        }\n    }\n    Graph<> undirected(3);\
    \ undirected.add_edge(1, 0, 2); undirected.add_edge(2, 1, 3);\n    assert((bellman_ford(undirected,\
    \ 0).edge_path(2) == std::vector<std::size_t>{0, 1}));\n    assert(floyd_warshall(undirected).distance(0,\
    \ 2) == 5);\n    auto wg = weighted_digraph(undirected);\n    assert(eez::daily::dijkstra(wg,\
    \ 0).dist[2] == 5);\n    DirectedGraph<> negative(4); negative.add_edge(0, 1,\
    \ 1); negative.add_edge(1, 2, -2);\n    negative.add_edge(2, 1, 1); negative.add_edge(2,\
    \ 3, 0);\n    assert(bellman_ford(negative, 0).state[3] == BellmanFordResult::State::negative_infinity);\n\
    \    assert(floyd_warshall(negative).state(0, 3) == FloydWarshall::State::negative_infinity);\n\
    \    DirectedGraph<> capacities(4);\n    capacities.add_edge(0, 1, 3); capacities.add_edge(0,\
    \ 2, 2); capacities.add_edge(1, 3, 2);\n    capacities.add_edge(2, 3, 4); capacities.add_edge(1,\
    \ 2, 1);\n    auto network = max_flow_network(capacities);\n    assert(network.flow(0,\
    \ 3) == 5 && network.edge(4).from == 1);\n    DirectedGraph<> costs(3); costs.add_edge(0,\
    \ 1, 2); costs.add_edge(1, 2, -1); costs.add_edge(0, 2, 5);\n    std::vector<int>\
    \ cap{2, 2, 1};\n    auto mincost = min_cost_flow_network(costs, [&](int id){\
    \ return cap[id]; });\n    auto result = mincost.flow(0, 2, 3);\n    assert(result.flow\
    \ == 3 && result.cost == 7);\n}\n\nvoid deep_graph() {\n    constexpr int n =\
    \ 200000;\n    DirectedGraph<int> g(n); g.reserve_edges(n - 1);\n    for (int\
    \ i = 1; i < n; ++i) g.add_edge(i-1, i);\n    auto r = dfs_forest(g);\n    assert(r.depth.back()\
    \ == n-1 && r.tout[0] == n);\n    assert(dijkstra(g, 0).dist.back() == n-1 &&\
    \ scc_ids(g).count == n);\n}\n\nint main() {\n    boundaries(); random_graphs<false>();\
    \ random_graphs<true>();\n    spanning_forests(); adapters(); deep_graph();\n\
    }\n"
  code: "#include \"../daily/graph/GraphAlgorithms.hpp\"\n#include \"../daily/graph/GraphAdapters.hpp\"\
    \n#include <cassert>\n#include <climits>\n#include <cstdint>\n#include <random>\n\
    #include <sstream>\n#include <string>\n\nusing namespace eez::daily;\nusing ll\
    \ = long long;\nstd::mt19937 rng(981723);\nint pick(int n) { return static_cast<int>(rng()\
    \ % n); }\n\ntemplate<class Exception, class F> void throws(F f) {\n    bool caught\
    \ = false;\n    try { f(); } catch (const Exception&) { caught = true; }\n   \
    \ assert(caught);\n}\n\ntemplate<class C, bool D> void check_storage(const Graph<C,D>&\
    \ g) {\n    const auto csr = g.csr();\n    auto adj = g.adjacency(); auto weighted\
    \ = g.weighted_adjacency();\n    auto indeg = g.in_degrees(), outdeg = g.out_degrees();\n\
    \    std::vector<int> count(g.edge_count()), in(g.size());\n    assert(csr.size()\
    \ == g.size() && g.endpoints().size() == g.edges().size());\n    for (int v =\
    \ 0; v < g.size(); ++v) {\n        assert(csr[v].size() == g[v].size() && outdeg[v]\
    \ == g[v].size());\n        for (std::size_t i = 0; i < g[v].size(); ++i) {\n\
    \            auto a = g[v][i]; const auto& e = g.edge(a.id);\n            assert(e.id\
    \ == a.id);\n            assert((e.from == v && e.to == a.to) || (!D && e.to ==\
    \ v && e.from == a.to));\n            assert(csr[v][i].to == a.to && csr[v][i].id\
    \ == a.id);\n            assert(adj[v][i] == a.to && weighted[v][i].first == a.to);\n\
    \            assert(weighted[v][i].second == e.cost);\n            ++count[a.id];\
    \ ++in[a.to];\n        }\n    }\n    for (int c : count) assert(c == (D ? 1 :\
    \ 2));\n    for (int v = 0; v < g.size(); ++v) assert(indeg[v] == static_cast<std::size_t>(in[v]));\n\
    }\n\ntemplate<class C, bool D, class T>\nvoid check_path(const Graph<C,D>& g,\
    \ const GraphPaths<T>& r, int v, bool hops = false) {\n    auto vs = r.path(v),\
    \ es = r.edge_path(v);\n    if (!r.dist[v]) { assert(vs.empty() && es.empty()\
    \ && r.root[v] == -1); return; }\n    assert(vs.size() == es.size() + 1 && vs.back()\
    \ == v && vs.front() == r.root[v]);\n    assert(es.size() < static_cast<std::size_t>(g.size()));\n\
    \    T distance = 0;\n    for (std::size_t i = 0; i < es.size(); ++i) {\n    \
    \    const auto& e = g.edge(es[i]);\n        assert((e.from == vs[i] && e.to ==\
    \ vs[i+1]) ||\n               (!D && e.to == vs[i] && e.from == vs[i+1]));\n \
    \       distance += hops ? T{1} : static_cast<T>(e.cost);\n    }\n    assert(distance\
    \ == *r.dist[v]);\n}\n\nvoid boundaries() {\n    UndirectedGraph<> g(3);\n   \
    \ assert(g.add_edge(0, 1, 7) == 0 && g.add_edge(0, 1, 2) == 1);\n    assert(g.add_edge(1,\
    \ 1, 0) == 2);\n    g.set_cost(0, 9); check_storage(g);\n    assert(g.cost(g[1][0])\
    \ == 9);\n    assert(g.add_vertex() == 3 && g.size() == 4);\n    auto snapshot\
    \ = g.csr();\n    g.add_edge(2, 3); assert(snapshot[2].empty());\n    throws<std::invalid_argument>([]{\
    \ Graph<> bad(-1); });\n    throws<std::invalid_argument>([&]{ g.reserve_edges(-1);\
    \ });\n    throws<std::out_of_range>([&]{ g.add_edge(4, 0); });\n    assert(g.edge_count()\
    \ == 4);\n    throws<std::out_of_range>([&]{ (void)g[-1]; });\n    throws<std::out_of_range>([&]{\
    \ (void)g.edge(-1); });\n    throws<std::out_of_range>([&]{ (void)snapshot[-1];\
    \ });\n    throws<std::out_of_range>([&]{ (void)bfs(g, -1); });\n    throws<std::out_of_range>([&]{\
    \ (void)dfs_forest(g, {4}); });\n    std::vector<int> ids{77}, vertices{1, 0};\n\
    \    auto sub = g.induced(vertices, ids);\n    assert((ids == std::vector<int>{0,\
    \ 1, 2}) && sub.edge(0).from == 1);\n    check_storage(sub);\n    vertices = {1,\
    \ 1};\n    throws<std::invalid_argument>([&]{ (void)g.induced(vertices, ids);\
    \ });\n    assert((ids == std::vector<int>{0, 1, 2}));\n    vertices = {};\n \
    \   assert(g.induced(vertices, ids).size() == 0 && ids.empty());\n    assert(bfs(g,\
    \ std::vector<int>{}).path(0).empty());\n    assert(bfs(g, std::vector<int>{0,\
    \ 0}).dist[1] == 1);\n    assert(zero_one_bfs(DirectedGraph<>(1), 0).edge_path(0).empty());\n\
    \    Graph<> empty;\n    check_storage(empty);\n    assert(dfs_forest(empty).preorder.empty()\
    \ && connected_components(empty).empty());\n    assert(scc_ids(empty).count ==\
    \ 0 && lowlink(empty).groups.empty());\n    assert(kruskal_forest(empty).components\
    \ == 0 && bipartite_coloring(empty).bipartite());\n    assert(minimum_euler_trail_cover(empty).empty());\n\
    \    assert(topological_sort(DirectedGraph<>(0)).acyclic());\n\n    std::istringstream\
    \ input(\"1 2 8 2 2 -3\");\n    auto read = DirectedGraph<>::read(input, 2, 2,\
    \ true);\n    assert(read.edge(0).cost == 8 && read.edge(1).cost == -3); check_storage(read);\n\
    \    std::istringstream unweighted(\"0 1 1 1\");\n    assert(Graph<int>::read(unweighted,\
    \ 2, 2, false, 0).edge(1).cost == 1);\n    for (const std::string text : {\"1\"\
    , \"1 2 x\", \"-9223372036854775808 1 0\", \"3 1 0\"}) {\n        std::istringstream\
    \ bad(text);\n        throws<std::exception>([&]{ (void)Graph<>::read(bad, 2,\
    \ 1, true); });\n    }\n    throws<std::invalid_argument>([&]{ (void)Graph<>::read(input,\
    \ 2, -1); });\n    throws<std::invalid_argument>([&]{ (void)Graph<>::read(input,\
    \ 2, 0, false, 2); });\n\n    DirectedGraph<> large(4);\n    large.add_edge(0,\
    \ 1, LLONG_MAX); large.add_edge(1, 2, 1); large.add_edge(1, 3, 0);\n    auto r\
    \ = dijkstra(large, 0);\n    assert(r.dist[1] == LLONG_MAX && !r.dist[2] && r.dist[3]\
    \ == LLONG_MAX);\n    check_path(large, r, 3);\n    large.add_edge(2, 2, -1);\n\
    \    throws<std::invalid_argument>([&]{ (void)dijkstra(large, 0); }); // Unreachable\
    \ negative edge.\n    throws<std::invalid_argument>([&]{ (void)zero_one_bfs(g,\
    \ 0); });\n    DirectedGraph<unsigned long long> wide(2); wide.add_edge(0, 1,\
    \ ULLONG_MAX);\n    assert(dijkstra(wide, 0).dist[1] == ULLONG_MAX);\n    throws<std::overflow_error>([&]{\
    \ (void)weighted_digraph(wide); });\n    DirectedGraph<double> real(3);\n    real.add_edge(0,\
    \ 1, 0.5); real.add_edge(1, 2, 0.25);\n    assert(dijkstra(real, 0).dist[2] ==\
    \ 0.75);\n    real.set_cost(0, std::numeric_limits<double>::quiet_NaN());\n  \
    \  throws<std::invalid_argument>([&]{ (void)dijkstra(real, 0); });\n    Graph<double>\
    \ nan(2); nan.add_edge(0, 1, std::numeric_limits<double>::infinity());\n    throws<std::invalid_argument>([&]{\
    \ (void)kruskal_forest(nan); });\n}\n\ntemplate<bool D> void random_graphs() {\n\
    \    for (int z = 0; z < 700; ++z) {\n        int n = 1 + pick(8), m = pick(23);\n\
    \        Graph<ll,D> g(n);\n        for (int i = 0; i < m; ++i) g.add_edge(pick(n),\
    \ pick(n), pick(2));\n        check_storage(g); check_storage(g.reversed()); check_storage(g.as_undirected());\n\
    \        for (int i = 0; i < m; ++i) {\n            const auto& e = g.edge(i);\
    \ auto rev = g.reversed().edge(i);\n            assert(rev.from == (D ? e.to :\
    \ e.from) && rev.to == (D ? e.from : e.to));\n            assert(rev.cost == e.cost\
    \ && rev.id == e.id);\n        }\n        constexpr int inf = 10000;\n       \
    \ std::vector<std::vector<int>> d(n, std::vector<int>(n, inf)), hop = d;\n   \
    \     for (int v = 0; v < n; ++v) d[v][v] = hop[v][v] = 0;\n        for (int v\
    \ = 0; v < n; ++v) for (auto a : g[v]) {\n            d[v][a.to] = std::min(d[v][a.to],\
    \ static_cast<int>(g.cost(a)));\n            hop[v][a.to] = std::min(hop[v][a.to],\
    \ 1);\n        }\n        for (int k = 0; k < n; ++k) for (int u = 0; u < n; ++u)\
    \ for (int v = 0; v < n; ++v) {\n            d[u][v] = std::min(d[u][v], d[u][k]\
    \ + d[k][v]);\n            hop[u][v] = std::min(hop[u][v], hop[u][k] + hop[k][v]);\n\
    \        }\n        std::vector<int> sources;\n        for (int i = pick(n + 2);\
    \ i > 0; --i) sources.push_back(pick(n));\n        auto a = bfs(g, sources); auto\
    \ b = dijkstra(g, sources); auto c = zero_one_bfs(g, sources);\n        for (int\
    \ v = 0; v < n; ++v) {\n            int best = inf, steps = inf;\n           \
    \ for (int s : sources) { best = std::min(best, d[s][v]); steps = std::min(steps,\
    \ hop[s][v]); }\n            assert(b.dist[v] == c.dist[v]);\n            assert((best\
    \ == inf) == !b.dist[v]);\n            if (b.dist[v]) assert(*b.dist[v] == best);\n\
    \            assert((steps == inf) == !a.dist[v]);\n            if (a.dist[v])\
    \ assert(*a.dist[v] == steps);\n            check_path(g, a, v, true); check_path(g,\
    \ b, v); check_path(g, c, v);\n        }\n        auto dfs = dfs_forest(g, {n-1,\
    \ n-1});\n        assert(static_cast<int>(dfs.preorder.size()) == n && static_cast<int>(dfs.postorder.size())\
    \ == n);\n        std::vector<int> pos(n);\n        for (int i = 0; i < n; ++i)\
    \ pos[dfs.postorder[i]] = i;\n        for (int v = 0; v < n; ++v) {\n        \
    \    assert(dfs.preorder[dfs.tin[v]] == v && dfs.tout[v] > dfs.tin[v]);\n    \
    \        if (int p = dfs.parent[v]; p != -1) {\n                assert(dfs.tin[p]\
    \ < dfs.tin[v] && dfs.tout[v] <= dfs.tout[p]);\n                assert(pos[v]\
    \ < pos[p] && dfs.depth[v] == dfs.depth[p] + 1);\n                const auto&\
    \ e = g.edge(dfs.parent_edge[v]);\n                assert((e.from == p && e.to\
    \ == v) || (!D && e.from == v && e.to == p));\n            }\n        }\n    \
    \    auto scc = strongly_connected_components(g);\n        for (int u = 0; u <\
    \ n; ++u) for (int v = 0; v < n; ++v)\n            assert((scc.id[u] == scc.id[v])\
    \ == (d[u][v] != inf && d[v][u] != inf));\n        auto groups = connected_components(g);\n\
    \        auto weak = g.as_undirected();\n        std::vector<int> component(n);\n\
    \        for (std::size_t i = 0; i < groups.size(); ++i) for (int v : groups[i])\
    \ component[v] = static_cast<int>(i);\n        for (int s = 0; s < n; ++s) {\n\
    \            auto reachable = bfs(weak, s);\n            for (int v = 0; v < n;\
    \ ++v) assert((component[s] == component[v]) == reachable.dist[v].has_value());\n\
    \        }\n        auto trails = minimum_euler_trail_cover(g);\n        std::vector<int>\
    \ used(m);\n        for (const auto& trail : trails) {\n            assert(trail.vertices.size()\
    \ == trail.edges.size() + 1);\n            for (std::size_t i = 0; i < trail.edges.size();\
    \ ++i) {\n                int id = static_cast<int>(trail.edges[i]); ++used.at(id);\n\
    \                const auto& e = g.edge(id); int u = trail.vertices[i], v = trail.vertices[i+1];\n\
    \                assert((e.from == u && e.to == v) || (!D && e.from == v && e.to\
    \ == u));\n            }\n        }\n        for (int use : used) assert(use ==\
    \ 1);\n        auto coloring = bipartite_coloring(g);\n        bool possible =\
    \ false;\n        for (int mask = 0; mask < (1 << n); ++mask) {\n            bool\
    \ valid = true;\n            for (const auto& e : g.edges()) valid &= ((mask >>\
    \ e.from) & 1) != ((mask >> e.to) & 1);\n            possible |= valid;\n    \
    \    }\n        assert(coloring.bipartite() == possible);\n        if constexpr\
    \ (D) {\n            auto topo = topological_sort(g, true);\n            bool\
    \ cyclic = false;\n            for (const auto& e : g.edges()) cyclic |= d[e.to][e.from]\
    \ != inf;\n            assert(topo.acyclic() == !cyclic);\n            if (!cyclic)\
    \ {\n                for (int i = 0; i < n; ++i) pos[topo.order[i]] = i;\n   \
    \             for (const auto& e : g.edges()) assert(pos[e.from] < pos[e.to]);\n\
    \            }\n        } else {\n            auto low = lowlink(g);\n       \
    \     for (int removed = 0; removed < m; ++removed) {\n                Graph<>\
    \ h(n);\n                for (const auto& e : g.edges()) if (e.id != removed)\
    \ h.add_edge(e.from, e.to);\n                assert(low.is_bridge[removed] ==\
    \ (connected_components(h).size() > groups.size()));\n            }\n        }\n\
    \    }\n}\n\nvoid spanning_forests() {\n    for (int z = 0; z < 400; ++z) {\n\
    \        int n = 1 + pick(6), m = pick(11);\n        Graph<int> g(n);\n      \
    \  for (int i = 0; i < m; ++i) g.add_edge(pick(n), pick(n), pick(15) - 7);\n \
    \       auto verify = [&](auto comparator, bool maximum) {\n            auto r\
    \ = kruskal_forest(g, comparator);\n            int components = static_cast<int>(connected_components(g).size());\n\
    \            assert(r.components == components && static_cast<int>(r.edge_ids.size())\
    \ == n - components);\n            int cost = 0; for (int id : r.edge_ids) cost\
    \ += g.edge(id).cost;\n            int best = maximum ? INT_MIN : INT_MAX;\n \
    \           for (int mask = 0; mask < (1 << m); ++mask) {\n                UnionFind\
    \ uf(n); int sum = 0; bool forest = true;\n                for (int i = 0; i <\
    \ m; ++i) if ((mask >> i) & 1) {\n                    const auto& e = g.edge(i);\
    \ forest &= uf.merge(e.from, e.to); sum += e.cost;\n                }\n      \
    \          if (forest && static_cast<int>(uf.component_count()) == components)\n\
    \                    best = maximum ? std::max(best, sum) : std::min(best, sum);\n\
    \            }\n            assert(cost == best);\n        };\n        verify(std::less<>{},\
    \ false); verify(std::greater<>{}, true);\n    }\n    Graph<> ties(3); ties.add_edge(0,\
    \ 1); ties.add_edge(1, 2); ties.add_edge(0, 2);\n    assert((kruskal_forest(ties).edge_ids\
    \ == std::vector<int>{0, 1}));\n}\n\nvoid adapters() {\n    for (int z = 0; z\
    \ < 300; ++z) {\n        int n = 1 + pick(8);\n        DirectedGraph<> g(n);\n\
    \        for (int u = 0; u < n; ++u) for (int v = u + 1; v < n; ++v)\n       \
    \     if (pick(3) == 0) g.add_edge(u, v, pick(19) - 9); // A DAG with negative\
    \ edges.\n        auto all = floyd_warshall(g);\n        for (int s = 0; s < n;\
    \ ++s) {\n            std::vector<std::optional<ll>> want(n); want[s] = 0;\n \
    \           for (int u = 0; u < n; ++u) if (want[u]) for (auto a : g[u]) {\n \
    \               ll next = *want[u] + g.cost(a);\n                if (!want[a.to]\
    \ || next < *want[a.to]) want[a.to] = next;\n            }\n            auto one\
    \ = bellman_ford(g, s);\n            for (int v = 0; v < n; ++v) {\n         \
    \       assert(all.distance(s, v) == want[v]);\n                assert((one.state[v]\
    \ == BellmanFordResult::State::finite) == want[v].has_value());\n            \
    \    if (want[v]) {\n                    assert(one.distance[v] == *want[v]);\
    \ ll total = 0; int u = s;\n                    for (auto id : one.edge_path(v))\
    \ { const auto& e = g.edge(static_cast<int>(id)); assert(e.from == u); u = e.to;\
    \ total += e.cost; }\n                    assert(u == v && total == *want[v]);\n\
    \                }\n            }\n        }\n    }\n    Graph<> undirected(3);\
    \ undirected.add_edge(1, 0, 2); undirected.add_edge(2, 1, 3);\n    assert((bellman_ford(undirected,\
    \ 0).edge_path(2) == std::vector<std::size_t>{0, 1}));\n    assert(floyd_warshall(undirected).distance(0,\
    \ 2) == 5);\n    auto wg = weighted_digraph(undirected);\n    assert(eez::daily::dijkstra(wg,\
    \ 0).dist[2] == 5);\n    DirectedGraph<> negative(4); negative.add_edge(0, 1,\
    \ 1); negative.add_edge(1, 2, -2);\n    negative.add_edge(2, 1, 1); negative.add_edge(2,\
    \ 3, 0);\n    assert(bellman_ford(negative, 0).state[3] == BellmanFordResult::State::negative_infinity);\n\
    \    assert(floyd_warshall(negative).state(0, 3) == FloydWarshall::State::negative_infinity);\n\
    \    DirectedGraph<> capacities(4);\n    capacities.add_edge(0, 1, 3); capacities.add_edge(0,\
    \ 2, 2); capacities.add_edge(1, 3, 2);\n    capacities.add_edge(2, 3, 4); capacities.add_edge(1,\
    \ 2, 1);\n    auto network = max_flow_network(capacities);\n    assert(network.flow(0,\
    \ 3) == 5 && network.edge(4).from == 1);\n    DirectedGraph<> costs(3); costs.add_edge(0,\
    \ 1, 2); costs.add_edge(1, 2, -1); costs.add_edge(0, 2, 5);\n    std::vector<int>\
    \ cap{2, 2, 1};\n    auto mincost = min_cost_flow_network(costs, [&](int id){\
    \ return cap[id]; });\n    auto result = mincost.flow(0, 2, 3);\n    assert(result.flow\
    \ == 3 && result.cost == 7);\n}\n\nvoid deep_graph() {\n    constexpr int n =\
    \ 200000;\n    DirectedGraph<int> g(n); g.reserve_edges(n - 1);\n    for (int\
    \ i = 1; i < n; ++i) g.add_edge(i-1, i);\n    auto r = dfs_forest(g);\n    assert(r.depth.back()\
    \ == n-1 && r.tout[0] == n);\n    assert(dijkstra(g, 0).dist.back() == n-1 &&\
    \ scc_ids(g).count == n);\n}\n\nint main() {\n    boundaries(); random_graphs<false>();\
    \ random_graphs<true>();\n    spanning_forests(); adapters(); deep_graph();\n\
    }\n"
  dependsOn:
  - daily/graph/GraphAlgorithms.hpp
  - daily/graph/Graph.hpp
  - daily/graph/BipartiteColoring.hpp
  - daily/graph/EulerTrailCover.hpp
  - daily/graph/KruskalForest.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/graph/Lowlink.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  - daily/graph/TopologicalSort.hpp
  - daily/graph/GraphAdapters.hpp
  - daily/graph/BellmanFord.hpp
  - daily/graph/FloydWarshall.hpp
  - daily/graph/MaxFlow.hpp
  - daily/graph/MinCostFlow.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: tests/graph_template.cpp
  requiredBy: []
  timestamp: '2026-12-27 01:42:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/graph_template.cpp
layout: document
redirect_from:
- /library/tests/graph_template.cpp
- /library/tests/graph_template.cpp.html
title: tests/graph_template.cpp
---
