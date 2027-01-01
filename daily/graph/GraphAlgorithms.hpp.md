---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteColoring.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u4E8C\u90E8\u5F69\u8272\u30FB\u5947\
      \u9589\u8DEF\u306E\u5FA9\u5143"
  - icon: ':heavy_check_mark:'
    path: daily/graph/EulerTrailCover.hpp
    title: "\u8FBA\u3092\u5168\u3066\u901A\u308B\u30C8\u30EC\u30A4\u30EB\u3078\u306E\
      \u6700\u5C0F\u5206\u89E3"
  - icon: ':heavy_check_mark:'
    path: daily/graph/Graph.hpp
    title: "\u8FBA ID \u3068\u91CD\u307F\u3092\u4E00\u5143\u7BA1\u7406\u3059\u308B\
      \u30B0\u30E9\u30D5\u30C6\u30F3\u30D7\u30EC\u30FC\u30C8"
  - icon: ':heavy_check_mark:'
    path: daily/graph/KruskalForest.hpp
    title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
      \u68EE"
  - icon: ':heavy_check_mark:'
    path: daily/graph/Lowlink.hpp
    title: "\u6A4B\u30FB\u95A2\u7BC0\u70B9\u30FB\u4E8C\u8FBA\u9023\u7D50\u6210\u5206"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/graph_template.cpp
    title: tests/graph_template.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
    title: verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/GraphAlgorithms.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GraphAlgorithms.hpp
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
    \ : EulerGraph::undirected);\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GraphAlgorithms.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/GraphAlgorithms.hpp.html\n#include\
    \ \"Graph.hpp\"\n#include \"BipartiteColoring.hpp\"\n#include \"EulerTrailCover.hpp\"\
    \n#include \"KruskalForest.hpp\"\n#include \"Lowlink.hpp\"\n#include \"StronglyConnectedComponents.hpp\"\
    \n#include \"TopologicalSort.hpp\"\n#include <algorithm>\n#include <cmath>\n#include\
    \ <deque>\n#include <functional>\n#include <limits>\n#include <numeric>\n#include\
    \ <optional>\n#include <queue>\n#include <type_traits>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class Distance>\nstruct GraphPaths {\n    std::vector<std::optional<Distance>>\
    \ dist;\n    std::vector<int> parent, parent_edge, root;\n    std::vector<int>\
    \ path(int v) const {\n        if (!dist.at(v)) return {};\n        std::vector<int>\
    \ result;\n        for (; v != -1; v = parent[v]) result.push_back(v);\n     \
    \   std::reverse(result.begin(), result.end()); return result;\n    }\n    std::vector<int>\
    \ edge_path(int v) const {\n        if (!dist.at(v)) return {};\n        std::vector<int>\
    \ result;\n        for (; parent[v] != -1; v = parent[v]) result.push_back(parent_edge[v]);\n\
    \        std::reverse(result.begin(), result.end()); return result;\n    }\n};\n\
    \nnamespace graph_detail {\ntemplate<class D> GraphPaths<D> paths(int n) {\n \
    \   return {std::vector<std::optional<D>>(n), std::vector<int>(n, -1),\n     \
    \       std::vector<int>(n, -1), std::vector<int>(n, -1)};\n}\ntemplate<class\
    \ C, bool D, class Push, class Pop, class Empty>\nGraphPaths<C> search(const Graph<C,D>&\
    \ g, const std::vector<int>& sources,\n                     bool binary, Push\
    \ push, Pop pop, Empty empty) {\n    static_assert(std::is_arithmetic_v<C> &&\
    \ !std::is_same_v<C,bool>, \"numeric edge costs required\");\n    for (const auto&\
    \ e : g.edges()) {\n        if constexpr (std::is_floating_point_v<C>)\n     \
    \       if (!std::isfinite(e.cost)) throw std::invalid_argument(\"nonfinite Graph\
    \ cost\");\n        if (e.cost < C{0} || (binary && e.cost != C{0} && e.cost !=\
    \ C{1}))\n            throw std::invalid_argument(\"Graph shortest path cost\"\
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
    \ : EulerGraph::undirected);\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/Graph.hpp
  - daily/graph/BipartiteColoring.hpp
  - daily/graph/EulerTrailCover.hpp
  - daily/graph/KruskalForest.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/graph/Lowlink.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: daily/graph/GraphAlgorithms.hpp
  requiredBy:
  - tests/graph_template.cpp
  timestamp: '2026-12-27 01:42:57+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-graph-template-minimum-spanning-tree.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-shortest-path.test.cpp
  - verify/verify-yosupo-graph/yosupo-graph-template-scc.test.cpp
documentation_of: daily/graph/GraphAlgorithms.hpp
layout: document
title: "\u5171\u901A\u30B0\u30E9\u30D5\u306E\u63A2\u7D22\u30FB\u7D4C\u8DEF\u5FA9\u5143\
  \u30FB\u9023\u7D50\u6210\u5206\u30FB\u5168\u57DF\u68EE"
---

`Graph` に対して探索・最短路・連結成分・橋・関節点・二部判定・全域森・オイラー路分解を呼ぶ。
元の入力辺 ID を返すため、平行辺がある場合も使用した辺を一意に特定できる。
`GraphAlgorithms.hpp` は `Graph.hpp` と必要な普段使いの実装を含む。C++20、追加フラグ不要。

## 最短路と復元

| API | 条件 | 時間 |
| --- | --- | --- |
| `bfs(g,sources)` | 重みに関係なく各辺を 1 歩と数える | O(S+N+M) |
| `zero_one_bfs(g,sources)` | 全辺の重みが厳密に 0 または 1 | O(S+N+M) |
| `dijkstra(g,sources)` | 全辺の重みが非負・有限 | O(S+(N+M) log(N+M+2)) |

`sources` は 1 頂点または `vector<int>`。空・重複を許す。
BFS の結果は `GraphPaths<int>`、重み付きの結果は `GraphPaths<Cost>`。
重み付き探索は `bool` を除く標準の整数型・浮動小数点型を受け取る。
重み条件は到達不能な辺を含め全辺を検査し、不正なら `invalid_argument`。
範囲外の始点は `out_of_range`。

- `r.dist[v]`：`optional<Distance>`。到達不能・距離が型の最大値を超える場合は `nullopt`。最大値ちょうども有効。
- `r.parent[v]` / `r.parent_edge[v]`：親頂点・入力の辺 ID。始点と未到達では -1。
- `r.root[v]`：選ばれた始点。未到達では -1。
- `r.path(v)`：始点から v までの頂点列。始点自身なら 1 頂点、未到達なら空。
- `r.edge_path(v)`：同じ経路の辺 ID 列。始点自身と未到達は空。

同距離の候補では先に得た経路を保つ。特定の始点・辞書順の経路を優先する保証はない。
浮動小数点は通常の丸めと厳密な大小比較を使う。epsilon 比較は行わない。
結果の配列は読み取り用として扱う。
補助領域は O(N+M+S)、復元は経路長に比例する。

## DFS と構造

`dfs_forest(g, roots={})` は指定した根を先に処理し、その後は未訪問頂点を番号順に根にする。
全頂点を訪問するため、指定した根から到達しない頂点も結果に含む。
再帰を使わず O(S+N+M) 時間・領域。

返り値 `GraphDFS` の配列は次のとおり。

- `preorder` / `postorder`：進入順・退出順の頂点列。
- `parent` / `parent_edge`：DFS 森の親頂点・辺 ID。根では -1。
- `root` / `depth`：DFS 木の根と、根からの木上の深さ。
- `tin` / `tout`：v の DFS 部分木は `preorder[tin[v]..tout[v])`。

| API | 意味・結果 | 時間 |
| --- | --- | --- |
| `connected_components(g)` | 頂点集合の列。有向グラフでは向きを無視した弱連結成分。 | O(N+M alpha(N)) |
| `scc_ids(g)` | 強連結成分の個数と頂点ごとの ID。成分間の辺に沿って ID が増加。 | O(N+M) |
| `strongly_connected_components(g)` | ID・頂点集合・重複を除いた縮約 DAG。 | O(N+M) |
| `topological_sort(g,lexicographic=false)` | 有向専用。順序・一意性・閉路の頂点列。 | O(N+M)、辞書順なら O(M+N log N) |
| `lowlink(g)` | 無向専用。橋・関節点・二辺連結成分・橋の森。 | O(N+M) |
| `bipartite_coloring(g)` | 向きを無視した二部彩色、または奇閉路の頂点・辺 ID。 | O(N+M) |
| `kruskal_forest(g,before={})` | 無向専用。全域森の辺 ID と連結成分数。 | O(N+M log(M+2)) |
| `minimum_euler_trail_cover(g)` | 全辺を一度ずつ使う最少本数のオイラー路分解。 | O(N+M) |

各構造の詳しいフィールドと条件は元の
[SCC](https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html)、[トポロジカルソート](https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html)、
[Lowlink](https://28q.github.io/eezCPLibrary/daily/graph/Lowlink.hpp.html)、[二部彩色](https://28q.github.io/eezCPLibrary/daily/graph/BipartiteColoring.hpp.html)、[Kruskal](https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html)、
[オイラー路分解](https://28q.github.io/eezCPLibrary/daily/graph/EulerTrailCover.hpp.html) と同じ。
無向専用・有向専用の API を異なる種類のグラフに呼ぶとコンパイルできない。

Kruskal の重み型は比較可能ならよい。浮動小数点の非有限値は拒否する。
同重みでは入力 ID の小さい辺を優先する。
`std::greater<>{}` を渡すと最大全域森。重みの総和は返さず、利用者が適切な型で足す。
負辺・平行辺・自己ループ・非連結グラフにも対応する。

## 使用例

```cpp
#include "daily/graph/GraphAlgorithms.hpp"
#include <cassert>
using namespace eez::daily;
int main() {
    UndirectedGraph<> g(5);
    g.add_edge(0, 1, 4); // ID 0
    g.add_edge(0, 1, 1); // ID 1: 平行辺
    g.add_edge(1, 2, 0); // ID 2
    g.add_edge(2, 3, 2); // ID 3
    auto r = dijkstra(g, 0);
    assert(r.dist[3] == 3 && !r.dist[4]);
    assert((r.edge_path(3) == std::vector<int>{1, 2, 3}));
    assert((r.path(3) == std::vector<int>{0, 1, 2, 3}));
    auto low = lowlink(g);
    assert(!low.is_bridge[0] && !low.is_bridge[1] && low.is_bridge[2]);
    auto forest = kruskal_forest(g);
    assert(forest.components == 2 && forest.edge_ids.size() == 3);
    auto dfs = dfs_forest(g, {0});
    assert(dfs.tout[0] - dfs.tin[0] == 4);
    DirectedGraph<int> dag(3);
    dag.add_edge(0, 2); dag.add_edge(1, 2);
    assert((topological_sort(dag, true).order == std::vector<int>{0, 1, 2}));
}
```
