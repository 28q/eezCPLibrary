---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: UnionFind
  - icon: ':warning:'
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
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/data-structure/UnionFind.hpp: line 2: #pragma once found in a non-first\
    \ line\n"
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
  timestamp: '2026-12-18 18:14:26+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/standard_trees_undirected.cpp
layout: document
redirect_from:
- /library/tests/standard_trees_undirected.cpp
- /library/tests/standard_trees_undirected.cpp.html
title: tests/standard_trees_undirected.cpp
---
