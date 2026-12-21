---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/ReplacementPaths.hpp
    title: "\u5358\u4E00\u8FBA\u306E\u524A\u9664\u30FB\u91CD\u307F\u5909\u66F4\u5F8C\
      \u306E\u6700\u77ED\u8DDD\u96E2 (ReplacementPaths)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/ReplacementPaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ReplacementPaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Fixed endpoints, positive-weight undirected multigraph.\n\
    // -1 denotes no path. Sum of input weights must fit in long long.\nclass ReplacementPaths\
    \ {\npublic:\n    using Weight = long long;\n    struct Edge { int u, v; Weight\
    \ weight; };\nprivate:\n    using D = unsigned long long;\n    static constexpr\
    \ D inf = D(std::numeric_limits<Weight>::max()) + 1;\n    static D plus(D a, D\
    \ b) { return a == inf || b == inf ? inf : std::min(inf, a + b); }\n    static\
    \ Weight out(D d) { return d == inf ? -1 : Weight(d); }\n    struct Search {\n\
    \        std::vector<D> dist;\n        std::vector<int> parent, order;\n    };\n\
    \    std::vector<Edge> edges;\n    std::vector<D> ds, dt, deleted;\n    std::vector<int>\
    \ path_index;\n    D original = inf;\n\npublic:\n    ReplacementPaths(int n, std::vector<Edge>\
    \ input, int s, int t)\n        : edges(std::move(input)), path_index(edges.size(),\
    \ -1) {\n        if (s < 0 || s >= n || t < 0 || t >= n)\n            throw std::invalid_argument(\"\
    invalid endpoint\");\n        if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many edges\");\n        std::vector<std::vector<std::pair<int,int>>>\
    \ adj(n);\n        D sum = 0;\n        for (int i = 0; i < int(edges.size());\
    \ ++i) {\n            auto [u, v, w] = edges[i];\n            if (u < 0 || u >=\
    \ n || v < 0 || v >= n || w <= 0)\n                throw std::invalid_argument(\"\
    invalid edge\");\n            sum = plus(sum, D(w));\n            if (sum == inf)\
    \ throw std::overflow_error(\"edge weight sum\");\n            adj[u].emplace_back(v,\
    \ i);\n            adj[v].emplace_back(u, i);\n        }\n        auto search\
    \ = [&](int root) {\n            Search a{std::vector<D>(n, inf), std::vector<int>(n,\
    \ -1), {}};\n            using Item = std::pair<D,int>;\n            std::priority_queue<Item,\
    \ std::vector<Item>, std::greater<Item>> q;\n            a.dist[root] = 0;\n \
    \           q.emplace(0, root);\n            while (!q.empty()) {\n          \
    \      auto [d, v] = q.top();\n                q.pop();\n                if (d\
    \ != a.dist[v]) continue;\n                a.order.push_back(v);\n           \
    \     for (auto [u, id] : adj[v]) {\n                    D x = plus(d, D(edges[id].weight));\n\
    \                    if (x >= a.dist[u]) continue;\n                    a.dist[u]\
    \ = x;\n                    a.parent[u] = id;\n                    q.emplace(x,\
    \ u);\n                }\n            }\n            return a;\n        };\n \
    \       auto a = search(s), b = search(t);\n        ds = std::move(a.dist);\n\
    \        dt = std::move(b.dist);\n        original = ds[t];\n        deleted.assign(edges.size(),\
    \ original);\n        if (s == t || original == inf) return;\n        auto other\
    \ = [&](int id, int u) {\n            return edges[id].u == u ? edges[id].v :\
    \ edges[id].u;\n        };\n        std::vector<int> path;\n        for (int v\
    \ = t; v != s;) {\n            path.push_back(v);\n            int id = a.parent[v],\
    \ u = other(id, v);\n            b.parent[u] = id; // force exactly the same shortest\
    \ path in both trees\n            v = u;\n        }\n        path.push_back(s);\n\
    \        std::reverse(path.begin(), path.end());\n        const int k = int(path.size())\
    \ - 1;\n        std::vector<int> first(n, -1), last(n, -1);\n        for (int\
    \ i = 0; i <= k; ++i) {\n            first[path[i]] = last[path[i]] = i;\n   \
    \         if (i > 0) path_index[a.parent[path[i]]] = i-1;\n        }\n       \
    \ for (int v : a.order)\n            if (last[v] == -1) last[v] = last[other(a.parent[v],\
    \ v)];\n        for (int v : b.order)\n            if (first[v] == -1) first[v]\
    \ = first[other(b.parent[v], v)];\n\n        // Range chmin with point queries\
    \ after all offers.\n        std::size_t width = 1;\n        while (width < std::size_t(k))\
    \ width *= 2;\n        std::vector<D> best(2 * width, inf);\n        auto offer\
    \ = [&](int u, int v, Weight w) {\n            if (last[u] < 0 || first[v] <=\
    \ last[u]) return;\n            std::size_t l = last[u], r = first[v];\n     \
    \       D d = plus(plus(ds[u], D(w)), dt[v]);\n            for (l += width, r\
    \ += width; l < r; l /= 2, r /= 2) {\n                if (l % 2) { best[l] = std::min(best[l],\
    \ d); ++l; }\n                if (r % 2) { --r; best[r] = std::min(best[r], d);\
    \ }\n            }\n        };\n        for (int id = 0; id < int(edges.size());\
    \ ++id) if (path_index[id] < 0) {\n            auto [u, v, w] = edges[id];\n \
    \           offer(u, v, w);\n            offer(v, u, w);\n        }\n        for\
    \ (std::size_t i = 2; i < 2 * width; ++i)\n            best[i] = std::min(best[i],\
    \ best[i/2]);\n        for (int i = 1; i <= k; ++i)\n            deleted[a.parent[path[i]]]\
    \ = best[width+i-1];\n    }\n\n    Weight distance() const { return out(original);\
    \ }\n    Weight without(int id) const { return out(deleted.at(id)); }\n\n    //\
    \ Independent modification of one edge. Throws if the finite optimum\n    // after\
    \ modification does not fit in long long.\n    Weight reweighted(int id, Weight\
    \ w) const {\n        if (w < 0) throw std::invalid_argument(\"negative new edge\
    \ weight\");\n        auto [u, v, old] = edges.at(id);\n        if (original ==\
    \ inf) return -1;\n        if (w >= old) {\n            if (path_index[id] < 0)\
    \ return out(original);\n            D d = std::min(deleted[id], plus(original\
    \ - D(old), D(w)));\n            if (d == inf && deleted[id] == inf)\n       \
    \         throw std::overflow_error(\"reweighted distance\");\n            return\
    \ out(d);\n        }\n        return out(std::min({original, plus(plus(ds[u],\
    \ D(w)), dt[v]),\n            plus(plus(ds[v], D(w)), dt[u])}));\n    }\n};\n\n\
    } // namespace eez::daily\n#line 2 \"tests/replacement_paths.cpp\"\n\n#include\
    \ <cassert>\n#include <climits>\n#include <random>\n\nusing eez::daily::ReplacementPaths;\n\
    using Edge = ReplacementPaths::Edge;\nstatic long long oracle(int n, const std::vector<Edge>&\
    \ e, int s, int t,\n                        int id = -1, long long replacement\
    \ = -1) {\n    constexpr long long inf = 1000000;\n    std::vector<std::vector<long\
    \ long>> d(n, std::vector<long long>(n, inf));\n    for (int v = 0; v < n; ++v)\
    \ d[v][v] = 0;\n    for (int i = 0; i < int(e.size()); ++i) {\n        auto [u,v,w]\
    \ = e[i];\n        if (i == id) {\n            if (replacement == -1) continue;\n\
    \            w = replacement;\n        }\n        d[u][v] = d[v][u] = std::min(d[u][v],\
    \ w);\n    }\n    for (int k = 0; k < n; ++k)\n        for (int i = 0; i < n;\
    \ ++i)\n            for (int j = 0; j < n; ++j)\n                d[i][j] = std::min(d[i][j],\
    \ d[i][k] + d[k][j]);\n    return d[s][t] == inf ? -1 : d[s][t];\n}\nint main()\
    \ {\n    std::mt19937 rng(998731);\n    for (int test = 0; test < 3000; ++test)\
    \ {\n        int n = 1 + rng() % 10, m = rng() % 26;\n        int s = rng() %\
    \ n, t = rng() % n;\n        std::vector<Edge> edges;\n        for (int j = 0;\
    \ j < m; ++j)\n            edges.push_back({int(rng()%n), int(rng()%n), 1 + static_cast<long\
    \ long>(rng()%9)});\n        ReplacementPaths d(n, edges, s, t);\n        assert(d.distance()\
    \ == oracle(n, edges, s, t));\n        for (int j = 0; j < m; ++j) {\n       \
    \     assert(d.without(j) == oracle(n, edges, s, t, j));\n            for (long\
    \ long w : {0LL, 1LL, edges[j].weight, 17LL})\n                assert(d.reweighted(j,\
    \ w) == oracle(n, edges, s, t, j, w));\n        }\n    }\n    ReplacementPaths\
    \ huge(3, {{0,1,LLONG_MAX-1},{1,2,1}}, 0, 2);\n    assert(huge.distance() == LLONG_MAX\
    \ && huge.without(0) == -1);\n    assert(huge.reweighted(0, 0) == 1);\n    bool\
    \ overflow = false;\n    try { huge.reweighted(0, LLONG_MAX); }\n    catch (const\
    \ std::overflow_error&) { overflow = true; }\n    assert(overflow);\n    ReplacementPaths\
    \ tie(4, {{0,1,1},{0,2,1},{1,3,1},{2,3,1},{0,1,1}}, 0, 3);\n    for (int i = 0;\
    \ i < 5; ++i) assert(tie.without(i) == 2);\n    std::vector<Edge> path;\n    for\
    \ (int v = 1; v < 100000; ++v) path.push_back({v-1,v,1});\n    path.push_back({0,99999,100000});\n\
    \    ReplacementPaths deep(100000, std::move(path), 0, 99999);\n    assert(deep.distance()\
    \ == 99999 && deep.without(6391) == 100000);\n}\n"
  code: "#include \"../daily/graph/ReplacementPaths.hpp\"\n\n#include <cassert>\n\
    #include <climits>\n#include <random>\n\nusing eez::daily::ReplacementPaths;\n\
    using Edge = ReplacementPaths::Edge;\nstatic long long oracle(int n, const std::vector<Edge>&\
    \ e, int s, int t,\n                        int id = -1, long long replacement\
    \ = -1) {\n    constexpr long long inf = 1000000;\n    std::vector<std::vector<long\
    \ long>> d(n, std::vector<long long>(n, inf));\n    for (int v = 0; v < n; ++v)\
    \ d[v][v] = 0;\n    for (int i = 0; i < int(e.size()); ++i) {\n        auto [u,v,w]\
    \ = e[i];\n        if (i == id) {\n            if (replacement == -1) continue;\n\
    \            w = replacement;\n        }\n        d[u][v] = d[v][u] = std::min(d[u][v],\
    \ w);\n    }\n    for (int k = 0; k < n; ++k)\n        for (int i = 0; i < n;\
    \ ++i)\n            for (int j = 0; j < n; ++j)\n                d[i][j] = std::min(d[i][j],\
    \ d[i][k] + d[k][j]);\n    return d[s][t] == inf ? -1 : d[s][t];\n}\nint main()\
    \ {\n    std::mt19937 rng(998731);\n    for (int test = 0; test < 3000; ++test)\
    \ {\n        int n = 1 + rng() % 10, m = rng() % 26;\n        int s = rng() %\
    \ n, t = rng() % n;\n        std::vector<Edge> edges;\n        for (int j = 0;\
    \ j < m; ++j)\n            edges.push_back({int(rng()%n), int(rng()%n), 1 + static_cast<long\
    \ long>(rng()%9)});\n        ReplacementPaths d(n, edges, s, t);\n        assert(d.distance()\
    \ == oracle(n, edges, s, t));\n        for (int j = 0; j < m; ++j) {\n       \
    \     assert(d.without(j) == oracle(n, edges, s, t, j));\n            for (long\
    \ long w : {0LL, 1LL, edges[j].weight, 17LL})\n                assert(d.reweighted(j,\
    \ w) == oracle(n, edges, s, t, j, w));\n        }\n    }\n    ReplacementPaths\
    \ huge(3, {{0,1,LLONG_MAX-1},{1,2,1}}, 0, 2);\n    assert(huge.distance() == LLONG_MAX\
    \ && huge.without(0) == -1);\n    assert(huge.reweighted(0, 0) == 1);\n    bool\
    \ overflow = false;\n    try { huge.reweighted(0, LLONG_MAX); }\n    catch (const\
    \ std::overflow_error&) { overflow = true; }\n    assert(overflow);\n    ReplacementPaths\
    \ tie(4, {{0,1,1},{0,2,1},{1,3,1},{2,3,1},{0,1,1}}, 0, 3);\n    for (int i = 0;\
    \ i < 5; ++i) assert(tie.without(i) == 2);\n    std::vector<Edge> path;\n    for\
    \ (int v = 1; v < 100000; ++v) path.push_back({v-1,v,1});\n    path.push_back({0,99999,100000});\n\
    \    ReplacementPaths deep(100000, std::move(path), 0, 99999);\n    assert(deep.distance()\
    \ == 99999 && deep.without(6391) == 100000);\n}\n"
  dependsOn:
  - daily/graph/ReplacementPaths.hpp
  isVerificationFile: false
  path: tests/replacement_paths.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/replacement_paths.cpp
layout: document
redirect_from:
- /library/tests/replacement_paths.cpp
- /library/tests/replacement_paths.cpp.html
title: tests/replacement_paths.cpp
---
