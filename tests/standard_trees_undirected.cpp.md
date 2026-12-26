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
    path: daily/graph/KruskalForest.hpp
    title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
      \u68EE"
  - icon: ':warning:'
    path: daily/tree/CentroidDecomposition.hpp
    title: "\u91CD\u5FC3\u5206\u89E3\uFF08\u91CD\u5FC3\u6728\u30FB\u91CD\u5FC3\u7956\
      \u5148\u307E\u3067\u306E\u8DDD\u96E2\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"tests/standard_trees_undirected.cpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstdint>\n#include <iostream>\n\
    #include <limits>\n#include <numeric>\n#include <random>\n#line 2 \"daily/tree/TreeDiameter.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html\n#line\
    \ 6 \"daily/tree/TreeDiameter.hpp\"\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct TreeLengthEdge\
    \ { int u, v; std::int64_t length = 1; };\nstruct TreeDiameter {\n    std::int64_t\
    \ length = 0, radius = 0;\n    std::vector<int> path, centers;\n    std::vector<std::int64_t>\
    \ eccentricity;\n};\n\n// Nonnegative lengths. A zero-edge path is allowed; centers\
    \ are vertices.\ninline TreeDiameter tree_diameter(int n, std::span<const TreeLengthEdge>\
    \ edges) {\n    if (n < 0 || edges.size() != (n ? std::size_t(n - 1) : 0))\n \
    \       throw std::invalid_argument(\"expected a tree\");\n    if (!n) return\
    \ {};\n    std::vector<std::vector<std::pair<int, std::int64_t>>> adj(n);\n  \
    \  for (auto [u, v, w] : edges) {\n        if (u < 0 || u >= n || v < 0 || v >=\
    \ n) throw std::out_of_range(\"tree endpoint\");\n        if (w < 0) throw std::invalid_argument(\"\
    negative tree length\");\n        adj[u].push_back({v, w}); adj[v].push_back({u,\
    \ w});\n    }\n    std::vector<int> parent(n), order;\n    auto sweep = [&](int\
    \ s, std::vector<std::int64_t>& d) {\n        std::fill(parent.begin(), parent.end(),\
    \ -2);\n        parent[s] = -1; d[s] = 0; order.assign(1, s);\n        int far\
    \ = s;\n        for (std::size_t i = 0; i < order.size(); ++i) {\n           \
    \ int u = order[i];\n            if (d[u] > d[far]) far = u;\n            for\
    \ (auto [v, w] : adj[u]) if (parent[v] == -2) {\n                if (d[u] > std::numeric_limits<std::int64_t>::max()\
    \ - w)\n                    throw std::overflow_error(\"tree distance exceeds\
    \ int64\");\n                parent[v] = u; d[v] = d[u] + w; order.push_back(v);\n\
    \            }\n        }\n        if (int(order.size()) != n) throw std::invalid_argument(\"\
    tree disconnected\");\n        return far;\n    };\n    TreeDiameter ans;\n  \
    \  auto& da = ans.eccentricity;\n    da.resize(n);\n    int a = sweep(0, da),\
    \ b = sweep(a, da);\n    ans.length = da[b];\n    for (int u = b; u != -1; u =\
    \ parent[u]) ans.path.push_back(u);\n    std::reverse(ans.path.begin(), ans.path.end());\n\
    \    std::vector<std::int64_t> db(n);\n    sweep(b, db);\n    for (int u = 0;\
    \ u < n; ++u) da[u] = std::max(da[u], db[u]);\n    ans.radius = *std::min_element(da.begin(),\
    \ da.end());\n    for (int u = 0; u < n; ++u) if (da[u] == ans.radius) ans.centers.push_back(u);\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/tree/CentroidDecomposition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/CentroidDecomposition.hpp.html\n\
    #line 8 \"daily/tree/CentroidDecomposition.hpp\"\n\nnamespace eez::daily {\n\n\
    // Unweighted forest. dist[v][i] is the original-tree distance to the\n// centroid\
    \ ancestor at depth i (if distances were requested).\nstruct CentroidDecomposition\
    \ {\n    std::vector<int> parent, level;\n    std::vector<std::vector<int>> dist;\n\
    \n    CentroidDecomposition(int n, std::span<const std::pair<int,int>> edges,\n\
    \                          bool store_distances = false) {\n        if (n < 0\
    \ || edges.size() > (n ? std::size_t(n - 1) : 0))\n            throw std::invalid_argument(\"\
    expected a forest\");\n        std::vector<std::vector<int>> adj(n);\n       \
    \ for (auto [u, v] : edges) {\n            if (u < 0 || v < 0 || u >= n || v >=\
    \ n) throw std::out_of_range(\"forest endpoint\");\n            adj[u].push_back(v);\
    \ adj[v].push_back(u);\n        }\n        parent.assign(n, -1); level.assign(n,\
    \ -1);\n        if (store_distances) dist.resize(n);\n        std::vector<int>\
    \ tree_parent(n), sub(n), seen(n, -1), order;\n        std::vector<std::pair<int,int>>\
    \ todo;\n        int epoch = 0;\n        for (int root = 0; root < n; ++root)\
    \ if (level[root] < 0) {\n            todo.emplace_back(root, -1);\n         \
    \   while (!todo.empty()) {\n                auto [s, p] = todo.back(); todo.pop_back();\n\
    \                order.assign(1, s); tree_parent[s] = -1; seen[s] = epoch;\n \
    \               for (std::size_t k = 0; k < order.size(); ++k) {\n           \
    \         int u = order[k]; sub[u] = 1;\n                    for (int v : adj[u])\
    \ if (level[v] < 0 && v != tree_parent[u]) {\n                        if (seen[v]\
    \ == epoch) throw std::invalid_argument(\"forest has a cycle\");\n           \
    \             seen[v] = epoch; tree_parent[v] = u; order.push_back(v);\n     \
    \               }\n                }\n                ++epoch;\n             \
    \   const int count = int(order.size());\n                // Follow the only child\
    \ whose subtree exceeds half, if it exists.\n                int c = s;\n    \
    \            for (auto it = order.rbegin(); it != order.rend(); ++it) {\n    \
    \                int u = *it;\n                    if (tree_parent[u] >= 0) sub[tree_parent[u]]\
    \ += sub[u];\n                    if (sub[u] > count / 2 && c == s) c = u;\n \
    \               }\n                parent[c] = p; level[c] = p == -1 ? 0 : level[p]\
    \ + 1;\n                if (store_distances) {\n                    order.assign(1,\
    \ c); tree_parent[c] = -1; dist[c].push_back(0);\n                    for (std::size_t\
    \ k = 0; k < order.size(); ++k) {\n                        int u = order[k];\n\
    \                        for (int v : adj[u]) if (level[v] < 0 && v != tree_parent[u])\
    \ {\n                            tree_parent[v] = u; dist[v].push_back(dist[u].back()\
    \ + 1);\n                            order.push_back(v);\n                   \
    \     }\n                    }\n                }\n                for (int v\
    \ : adj[c]) if (level[v] < 0) todo.emplace_back(v, c);\n            }\n      \
    \  }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/graph/BipartiteColoring.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteColoring.hpp.html\n\
    #line 9 \"daily/graph/BipartiteColoring.hpp\"\n\nnamespace eez::daily {\n\nstruct\
    \ BipartiteColoring {\n    std::vector<int> color;                 // present\
    \ on success\n    std::vector<int> odd_vertices, odd_edges; // cyclic order on\
    \ failure\n    bool bipartite() const { return odd_edges.empty(); }\n};\n\ninline\
    \ BipartiteColoring bipartite_coloring(int n, std::span<const std::pair<int,int>>\
    \ edges) {\n    if (n < 0) throw std::invalid_argument(\"negative graph size\"\
    );\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n   \
    \     throw std::length_error(\"too many graph edges\");\n    std::vector<std::vector<std::pair<int,int>>>\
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
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/graph/KruskalForest.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html\n#line\
    \ 5 \"daily/graph/KruskalForest.hpp\"\n#include <functional>\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind\
    \ {\n    explicit UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n)\
    \ {}\n\n    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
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
    #line 13 \"tests/standard_trees_undirected.cpp\"\nusing namespace eez::daily;\n\
    using Pair = std::pair<int,int>;\nusing Edges = std::vector<Pair>;\nusing i64\
    \ = std::int64_t;\nstd::mt19937 g(20261218);\nint pick(int n) { return int(g()\
    \ % unsigned(n)); }\ntemplate<class E, class F> void throws(F f) {\n    bool caught\
    \ = false; try { f(); } catch (const E&) { caught = true; } assert(caught);\n\
    }\n\n// All pairs, independent of sweeps and of the centroid tree.\nstd::vector<std::vector<i64>>\
    \ distances(int n, const std::vector<TreeLengthEdge>& e) {\n    std::vector d(n,\
    \ std::vector<i64>(n, 1LL << 40));\n    for (int i = 0; i < n; ++i) d[i][i] =\
    \ 0;\n    for (auto [u,v,w] : e) d[u][v] = d[v][u] = w;\n    for (int k = 0; k\
    \ < n; ++k) for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j)\n        d[i][j]\
    \ = std::min(d[i][j], d[i][k] + d[k][j]);\n    return d;\n}\nvoid test_diameter(int\
    \ n, const std::vector<TreeLengthEdge>& e) {\n    auto r = tree_diameter(n, e);\n\
    \    if (n == 0) { assert(r.path.empty() && r.centers.empty() && r.length == 0\
    \ && r.radius == 0); return; }\n    auto d = distances(n, e);\n    std::vector<i64>\
    \ ecc(n);\n    for (int i = 0; i < n; ++i) ecc[i] = *std::max_element(d[i].begin(),\
    \ d[i].end());\n    assert(ecc == r.eccentricity && *std::min_element(ecc.begin(),\
    \ ecc.end()) == r.radius);\n    assert(*std::max_element(ecc.begin(), ecc.end())\
    \ == r.length);\n    std::vector<int> centers;\n    for (int i = 0; i < n; ++i)\
    \ if (ecc[i] == r.radius) centers.push_back(i);\n    assert(centers == r.centers\
    \ && !r.path.empty());\n    assert(d[r.path.front()][r.path.back()] == r.length);\n\
    \    std::vector<bool> seen(n);\n    for (std::size_t i = 0; i < r.path.size();\
    \ ++i) {\n        int u = r.path[i]; assert(!seen[u]); seen[u] = true;\n     \
    \   if (i) {\n            int v = r.path[i-1];\n            assert(std::any_of(e.begin(),\
    \ e.end(), [&](auto a) {\n                return (a.u == u && a.v == v) || (a.v\
    \ == u && a.u == v);\n            }));\n        }\n    }\n}\nvoid test_centroids(int\
    \ n, const Edges& e) {\n    CentroidDecomposition c(n,e,true), lean(n,e);\n  \
    \  assert(lean.dist.empty() && lean.parent == c.parent && lean.level == c.level);\n\
    \    std::vector<TreeLengthEdge> w; for (auto [u,v]:e) w.push_back({u,v});\n \
    \   auto d = distances(n,w);\n    for (int v = 0; v < n; ++v) {\n        int u\
    \ = v;\n        assert(int(c.dist[v].size()) == c.level[v] + 1);\n        for\
    \ (int l = c.level[v]; l >= 0; --l) {\n            assert(u >= 0 && c.level[u]\
    \ == l && d[u][v] == c.dist[v][l]); u = c.parent[u];\n        }\n        assert(u\
    \ == -1);\n    }\n    // Delete earlier centroids in an independently built adjacency\
    \ matrix:\n    // the surviving component must split into pieces of at most half\
    \ its size.\n    for (int s = 0; s < n; ++s) {\n        std::vector<bool> active(n);\n\
    \        for (int i = 0; i < n; ++i) active[i] = c.level[i] >= c.level[s];\n \
    \       auto flood = [&](int x) {\n            std::vector<int> q{x}; active[x]\
    \ = false;\n            for (std::size_t k = 0; k < q.size(); ++k)\n         \
    \       for (int j = 0; j < n; ++j) if (active[j] && d[q[k]][j] == 1) {\n    \
    \                q.push_back(j); active[j] = false;\n                }\n     \
    \       return int(q.size());\n        };\n        auto backup = active; int count\
    \ = flood(s); active = backup; active[s] = false;\n        for (int j = 0; j <\
    \ n; ++j) if (active[j] && d[s][j] == 1) assert(2*flood(j) <= count);\n      \
    \  // The same component contains exactly the centroid descendants of s.\n   \
    \     for (int v = 0; v < n; ++v) {\n            int a = v; while (a != -1 &&\
    \ c.level[a] > c.level[s]) a = c.parent[a];\n            assert((a == s) == (backup[v]\
    \ && !active[v]));\n        }\n    }\n}\nvoid test_bipartite(int n, const Edges&\
    \ e) {\n    bool possible = false;\n    for (int b = 0; b < 1 << n; ++b) {\n \
    \       bool good = true;\n        for (auto [u,v] : e) if (((b >> u) & 1) ==\
    \ ((b >> v) & 1)) { good = false; break; }\n        if (good) { possible = true;\
    \ break; }\n    }\n    auto r = bipartite_coloring(n, e); assert(r.bipartite()\
    \ == possible);\n    if (possible) {\n        assert(int(r.color.size()) == n\
    \ && r.odd_vertices.empty());\n        for (int c : r.color) assert(c == 0 ||\
    \ c == 1);\n        for (auto [u,v] : e) assert(r.color[u] != r.color[v]);\n \
    \   } else {\n        int k = int(r.odd_vertices.size()); assert((k & 1) && int(r.odd_edges.size())\
    \ == k && r.color.empty());\n        std::vector<bool> used(n), used_edge(e.size());\n\
    \        for (int i = 0; i < k; ++i) {\n            int v = r.odd_vertices[i],\
    \ w = r.odd_vertices[(i+1)%k], id = r.odd_edges[i];\n            assert(!used.at(v)\
    \ && !used_edge.at(id)); used[v] = used_edge[id] = true;\n            assert(e[id]\
    \ == Pair(v,w) || e[id] == Pair(w,v));\n        }\n    }\n}\nvoid test_mst(int\
    \ n, const std::vector<KruskalEdge>& e) {\n    int comps = n + 1; i64 lo = 0,\
    \ hi = 0;\n    auto eval = [&](int mask) {\n        std::vector<int> labels(n);\
    \ std::iota(labels.begin(), labels.end(), 0);\n        i64 weight = 0; int ct\
    \ = n;\n        for (int i = 0; i < int(e.size()); ++i) if ((mask >> i) & 1) {\n\
    \            auto [u,v,w] = e[i]; int a = labels[u], b = labels[v];\n        \
    \    if (a == b) return std::pair{-1, i64(0)};\n            for (int& l : labels)\
    \ if (l == a) l = b;\n            --ct; weight += w;\n        }\n        return\
    \ std::pair{ct,weight};\n    };\n    for (int mask = 0; mask < (1 << e.size());\
    \ ++mask) {\n        auto [ct,w] = eval(mask); if (ct < 0) continue;\n       \
    \ if (ct < comps) { comps = ct; lo = hi = w; }\n        if (ct == comps) { lo\
    \ = std::min(lo,w); hi = std::max(hi,w); }\n    }\n    auto check = [&](KruskalForest\
    \ r, i64 target) {\n        assert(r.components == comps);\n        int mask =\
    \ 0; for (int i : r.edge_ids) { assert(!(mask & (1 << i))); mask |= 1 << i; }\n\
    \        assert((eval(mask) == std::pair{comps,target}));\n    };\n    check(kruskal_forest(n,e),lo);\
    \ check(kruskal_forest(n,e,std::greater<>{}),hi);\n}\nint main() {\n    test_diameter(0,\
    \ {});\n    for (int t = 0; t < 2500; ++t) {\n        int n = 1 + pick(17); std::vector<TreeLengthEdge>\
    \ w; Edges e;\n        for (int v = 1; v < n; ++v) {\n            int u = pick(v);\
    \ w.push_back({u,v,pick(8)});\n            if (pick(5) != 0) e.emplace_back(u,v);\n\
    \        }\n        std::shuffle(e.begin(),e.end(),g); test_diameter(n,w); test_centroids(n,e);\n\
    \    }\n    for (int t = 0; t < 2400; ++t) {\n        int n = 1+pick(8), m = pick(11);\
    \ Edges e; std::vector<KruskalEdge> w;\n        for (int i = 0; i < m; ++i) {\n\
    \            int u = pick(n), v = pick(n); e.emplace_back(u,v); w.push_back({u,v,pick(9)-4});\n\
    \        }\n        test_bipartite(n,e); test_mst(n,w);\n    }\n    test_centroids(0,{});\
    \ test_mst(0,{}); test_bipartite(0,{});\n    // Long odd circuit away from vertex\
    \ 0; duplicate edges alone are not an odd cycle.\n    test_bipartite(8,{{0,1},{0,1},{2,3},{3,4},{4,5},{5,6},{6,2}});\n\
    \    assert(kruskal_forest(3,std::vector<KruskalEdge>{{1,1,0},{1,2,3},{0,1,3},{0,2,3}}).edge_ids\n\
    \           == (std::vector<int>{1,2}));\n    auto big = std::numeric_limits<i64>::max();\n\
    \    assert(tree_diameter(2, std::vector<TreeLengthEdge>{{0,1,big}}).radius ==\
    \ big);\n    throws<std::overflow_error>([&]{tree_diameter(3,std::vector<TreeLengthEdge>{{0,1,big},{1,2,1}});});\n\
    \    throws<std::invalid_argument>([]{tree_diameter(2,std::vector<TreeLengthEdge>{{0,1,-1}});});\n\
    \    throws<std::invalid_argument>([]{tree_diameter(3,std::vector<TreeLengthEdge>{{0,1,1},{0,1,1}});});\n\
    \    throws<std::invalid_argument>([]{CentroidDecomposition(4,Edges{{0,1},{1,2},{2,0}});});\n\
    \    throws<std::invalid_argument>([]{CentroidDecomposition(3,Edges{{1,2},{1,2}});});\n\
    \    throws<std::invalid_argument>([]{CentroidDecomposition(2,Edges{{0,0}});});\n\
    \    throws<std::out_of_range>([]{kruskal_forest(1,std::vector<KruskalEdge>{{1,1,0}});});\n\
    \    throws<std::out_of_range>([]{bipartite_coloring(2,Edges{{0,2}});});\n   \
    \ constexpr int n = 100000;\n    Edges line; for (int i=1;i<n;++i) line.emplace_back(i-1,i);\n\
    \    auto cf = CentroidDecomposition(n,line);\n    assert(*std::max_element(cf.level.begin(),cf.level.end())\
    \ <= 17);\n    assert(bipartite_coloring(n,line).bipartite());\n    std::cout\
    \ << \"2500 tree/forest pairs; 2400 multigraphs; 100k-chain and boundaries OK\\\
    n\";\n}\n"
  code: "#include <algorithm>\n#include <bit>\n#include <cassert>\n#include <cstdint>\n\
    #include <iostream>\n#include <limits>\n#include <numeric>\n#include <random>\n\
    #include \"../daily/tree/TreeDiameter.hpp\"\n#include \"../daily/tree/CentroidDecomposition.hpp\"\
    \n#include \"../daily/graph/BipartiteColoring.hpp\"\n#include \"../daily/graph/KruskalForest.hpp\"\
    \nusing namespace eez::daily;\nusing Pair = std::pair<int,int>;\nusing Edges =\
    \ std::vector<Pair>;\nusing i64 = std::int64_t;\nstd::mt19937 g(20261218);\nint\
    \ pick(int n) { return int(g() % unsigned(n)); }\ntemplate<class E, class F> void\
    \ throws(F f) {\n    bool caught = false; try { f(); } catch (const E&) { caught\
    \ = true; } assert(caught);\n}\n\n// All pairs, independent of sweeps and of the\
    \ centroid tree.\nstd::vector<std::vector<i64>> distances(int n, const std::vector<TreeLengthEdge>&\
    \ e) {\n    std::vector d(n, std::vector<i64>(n, 1LL << 40));\n    for (int i\
    \ = 0; i < n; ++i) d[i][i] = 0;\n    for (auto [u,v,w] : e) d[u][v] = d[v][u]\
    \ = w;\n    for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i) for (int j\
    \ = 0; j < n; ++j)\n        d[i][j] = std::min(d[i][j], d[i][k] + d[k][j]);\n\
    \    return d;\n}\nvoid test_diameter(int n, const std::vector<TreeLengthEdge>&\
    \ e) {\n    auto r = tree_diameter(n, e);\n    if (n == 0) { assert(r.path.empty()\
    \ && r.centers.empty() && r.length == 0 && r.radius == 0); return; }\n    auto\
    \ d = distances(n, e);\n    std::vector<i64> ecc(n);\n    for (int i = 0; i <\
    \ n; ++i) ecc[i] = *std::max_element(d[i].begin(), d[i].end());\n    assert(ecc\
    \ == r.eccentricity && *std::min_element(ecc.begin(), ecc.end()) == r.radius);\n\
    \    assert(*std::max_element(ecc.begin(), ecc.end()) == r.length);\n    std::vector<int>\
    \ centers;\n    for (int i = 0; i < n; ++i) if (ecc[i] == r.radius) centers.push_back(i);\n\
    \    assert(centers == r.centers && !r.path.empty());\n    assert(d[r.path.front()][r.path.back()]\
    \ == r.length);\n    std::vector<bool> seen(n);\n    for (std::size_t i = 0; i\
    \ < r.path.size(); ++i) {\n        int u = r.path[i]; assert(!seen[u]); seen[u]\
    \ = true;\n        if (i) {\n            int v = r.path[i-1];\n            assert(std::any_of(e.begin(),\
    \ e.end(), [&](auto a) {\n                return (a.u == u && a.v == v) || (a.v\
    \ == u && a.u == v);\n            }));\n        }\n    }\n}\nvoid test_centroids(int\
    \ n, const Edges& e) {\n    CentroidDecomposition c(n,e,true), lean(n,e);\n  \
    \  assert(lean.dist.empty() && lean.parent == c.parent && lean.level == c.level);\n\
    \    std::vector<TreeLengthEdge> w; for (auto [u,v]:e) w.push_back({u,v});\n \
    \   auto d = distances(n,w);\n    for (int v = 0; v < n; ++v) {\n        int u\
    \ = v;\n        assert(int(c.dist[v].size()) == c.level[v] + 1);\n        for\
    \ (int l = c.level[v]; l >= 0; --l) {\n            assert(u >= 0 && c.level[u]\
    \ == l && d[u][v] == c.dist[v][l]); u = c.parent[u];\n        }\n        assert(u\
    \ == -1);\n    }\n    // Delete earlier centroids in an independently built adjacency\
    \ matrix:\n    // the surviving component must split into pieces of at most half\
    \ its size.\n    for (int s = 0; s < n; ++s) {\n        std::vector<bool> active(n);\n\
    \        for (int i = 0; i < n; ++i) active[i] = c.level[i] >= c.level[s];\n \
    \       auto flood = [&](int x) {\n            std::vector<int> q{x}; active[x]\
    \ = false;\n            for (std::size_t k = 0; k < q.size(); ++k)\n         \
    \       for (int j = 0; j < n; ++j) if (active[j] && d[q[k]][j] == 1) {\n    \
    \                q.push_back(j); active[j] = false;\n                }\n     \
    \       return int(q.size());\n        };\n        auto backup = active; int count\
    \ = flood(s); active = backup; active[s] = false;\n        for (int j = 0; j <\
    \ n; ++j) if (active[j] && d[s][j] == 1) assert(2*flood(j) <= count);\n      \
    \  // The same component contains exactly the centroid descendants of s.\n   \
    \     for (int v = 0; v < n; ++v) {\n            int a = v; while (a != -1 &&\
    \ c.level[a] > c.level[s]) a = c.parent[a];\n            assert((a == s) == (backup[v]\
    \ && !active[v]));\n        }\n    }\n}\nvoid test_bipartite(int n, const Edges&\
    \ e) {\n    bool possible = false;\n    for (int b = 0; b < 1 << n; ++b) {\n \
    \       bool good = true;\n        for (auto [u,v] : e) if (((b >> u) & 1) ==\
    \ ((b >> v) & 1)) { good = false; break; }\n        if (good) { possible = true;\
    \ break; }\n    }\n    auto r = bipartite_coloring(n, e); assert(r.bipartite()\
    \ == possible);\n    if (possible) {\n        assert(int(r.color.size()) == n\
    \ && r.odd_vertices.empty());\n        for (int c : r.color) assert(c == 0 ||\
    \ c == 1);\n        for (auto [u,v] : e) assert(r.color[u] != r.color[v]);\n \
    \   } else {\n        int k = int(r.odd_vertices.size()); assert((k & 1) && int(r.odd_edges.size())\
    \ == k && r.color.empty());\n        std::vector<bool> used(n), used_edge(e.size());\n\
    \        for (int i = 0; i < k; ++i) {\n            int v = r.odd_vertices[i],\
    \ w = r.odd_vertices[(i+1)%k], id = r.odd_edges[i];\n            assert(!used.at(v)\
    \ && !used_edge.at(id)); used[v] = used_edge[id] = true;\n            assert(e[id]\
    \ == Pair(v,w) || e[id] == Pair(w,v));\n        }\n    }\n}\nvoid test_mst(int\
    \ n, const std::vector<KruskalEdge>& e) {\n    int comps = n + 1; i64 lo = 0,\
    \ hi = 0;\n    auto eval = [&](int mask) {\n        std::vector<int> labels(n);\
    \ std::iota(labels.begin(), labels.end(), 0);\n        i64 weight = 0; int ct\
    \ = n;\n        for (int i = 0; i < int(e.size()); ++i) if ((mask >> i) & 1) {\n\
    \            auto [u,v,w] = e[i]; int a = labels[u], b = labels[v];\n        \
    \    if (a == b) return std::pair{-1, i64(0)};\n            for (int& l : labels)\
    \ if (l == a) l = b;\n            --ct; weight += w;\n        }\n        return\
    \ std::pair{ct,weight};\n    };\n    for (int mask = 0; mask < (1 << e.size());\
    \ ++mask) {\n        auto [ct,w] = eval(mask); if (ct < 0) continue;\n       \
    \ if (ct < comps) { comps = ct; lo = hi = w; }\n        if (ct == comps) { lo\
    \ = std::min(lo,w); hi = std::max(hi,w); }\n    }\n    auto check = [&](KruskalForest\
    \ r, i64 target) {\n        assert(r.components == comps);\n        int mask =\
    \ 0; for (int i : r.edge_ids) { assert(!(mask & (1 << i))); mask |= 1 << i; }\n\
    \        assert((eval(mask) == std::pair{comps,target}));\n    };\n    check(kruskal_forest(n,e),lo);\
    \ check(kruskal_forest(n,e,std::greater<>{}),hi);\n}\nint main() {\n    test_diameter(0,\
    \ {});\n    for (int t = 0; t < 2500; ++t) {\n        int n = 1 + pick(17); std::vector<TreeLengthEdge>\
    \ w; Edges e;\n        for (int v = 1; v < n; ++v) {\n            int u = pick(v);\
    \ w.push_back({u,v,pick(8)});\n            if (pick(5) != 0) e.emplace_back(u,v);\n\
    \        }\n        std::shuffle(e.begin(),e.end(),g); test_diameter(n,w); test_centroids(n,e);\n\
    \    }\n    for (int t = 0; t < 2400; ++t) {\n        int n = 1+pick(8), m = pick(11);\
    \ Edges e; std::vector<KruskalEdge> w;\n        for (int i = 0; i < m; ++i) {\n\
    \            int u = pick(n), v = pick(n); e.emplace_back(u,v); w.push_back({u,v,pick(9)-4});\n\
    \        }\n        test_bipartite(n,e); test_mst(n,w);\n    }\n    test_centroids(0,{});\
    \ test_mst(0,{}); test_bipartite(0,{});\n    // Long odd circuit away from vertex\
    \ 0; duplicate edges alone are not an odd cycle.\n    test_bipartite(8,{{0,1},{0,1},{2,3},{3,4},{4,5},{5,6},{6,2}});\n\
    \    assert(kruskal_forest(3,std::vector<KruskalEdge>{{1,1,0},{1,2,3},{0,1,3},{0,2,3}}).edge_ids\n\
    \           == (std::vector<int>{1,2}));\n    auto big = std::numeric_limits<i64>::max();\n\
    \    assert(tree_diameter(2, std::vector<TreeLengthEdge>{{0,1,big}}).radius ==\
    \ big);\n    throws<std::overflow_error>([&]{tree_diameter(3,std::vector<TreeLengthEdge>{{0,1,big},{1,2,1}});});\n\
    \    throws<std::invalid_argument>([]{tree_diameter(2,std::vector<TreeLengthEdge>{{0,1,-1}});});\n\
    \    throws<std::invalid_argument>([]{tree_diameter(3,std::vector<TreeLengthEdge>{{0,1,1},{0,1,1}});});\n\
    \    throws<std::invalid_argument>([]{CentroidDecomposition(4,Edges{{0,1},{1,2},{2,0}});});\n\
    \    throws<std::invalid_argument>([]{CentroidDecomposition(3,Edges{{1,2},{1,2}});});\n\
    \    throws<std::invalid_argument>([]{CentroidDecomposition(2,Edges{{0,0}});});\n\
    \    throws<std::out_of_range>([]{kruskal_forest(1,std::vector<KruskalEdge>{{1,1,0}});});\n\
    \    throws<std::out_of_range>([]{bipartite_coloring(2,Edges{{0,2}});});\n   \
    \ constexpr int n = 100000;\n    Edges line; for (int i=1;i<n;++i) line.emplace_back(i-1,i);\n\
    \    auto cf = CentroidDecomposition(n,line);\n    assert(*std::max_element(cf.level.begin(),cf.level.end())\
    \ <= 17);\n    assert(bipartite_coloring(n,line).bipartite());\n    std::cout\
    \ << \"2500 tree/forest pairs; 2400 multigraphs; 100k-chain and boundaries OK\\\
    n\";\n}\n"
  dependsOn:
  - daily/tree/TreeDiameter.hpp
  - daily/tree/CentroidDecomposition.hpp
  - daily/graph/BipartiteColoring.hpp
  - daily/graph/KruskalForest.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: tests/standard_trees_undirected.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/standard_trees_undirected.cpp
layout: document
redirect_from:
- /library/tests/standard_trees_undirected.cpp
- /library/tests/standard_trees_undirected.cpp.html
title: tests/standard_trees_undirected.cpp
---
