---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/graph/KruskalForest.hpp
    title: "Kruskal \u6CD5\u306B\u3088\u308B\u6700\u5C0F\u30FB\u6700\u5927\u5168\u57DF\
      \u68EE"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/minimum_spanning_tree
    links:
    - https://judge.yosupo.jp/problem/minimum_spanning_tree
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/minimum_spanning_tree\"\n\
    #include <iostream>\n#line 2 \"daily/graph/KruskalForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <functional>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    #line 2 \"daily/data-structure/UnionFind.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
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
    #line 4 \"verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp\"\nint main()\
    \ {\n    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);\n    int n,\
    \ m; std::cin >> n >> m;\n    std::vector<eez::daily::KruskalEdge> e(m);\n   \
    \ for (auto& [u, v, w] : e) std::cin >> u >> v >> w;\n    auto forest = eez::daily::kruskal_forest(n,\
    \ e);\n    std::int64_t weight = 0;\n    for (int id : forest.edge_ids) weight\
    \ += e[id].weight;\n    std::cout << weight << '\\n';\n    for (int id : forest.edge_ids)\
    \ std::cout << id << ' ';\n    std::cout << '\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/minimum_spanning_tree\"\
    \n#include <iostream>\n#include \"../../daily/graph/KruskalForest.hpp\"\nint main()\
    \ {\n    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);\n    int n,\
    \ m; std::cin >> n >> m;\n    std::vector<eez::daily::KruskalEdge> e(m);\n   \
    \ for (auto& [u, v, w] : e) std::cin >> u >> v >> w;\n    auto forest = eez::daily::kruskal_forest(n,\
    \ e);\n    std::int64_t weight = 0;\n    for (int id : forest.edge_ids) weight\
    \ += e[id].weight;\n    std::cout << weight << '\\n';\n    for (int id : forest.edge_ids)\
    \ std::cout << id << ' ';\n    std::cout << '\\n';\n}\n"
  dependsOn:
  - daily/graph/KruskalForest.hpp
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-kruskal-forest.test.cpp
---
