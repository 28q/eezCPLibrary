---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipolarOrientation.hpp
    title: "\u53CC\u6975\u5411\u304D\u4ED8\u3051\u30FBst \u756A\u53F7\u4ED8\u3051"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/st_numbering
    links:
    - https://judge.yosupo.jp/problem/st_numbering
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-st-numbering.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/st_numbering\"\n#line 2 \"\
    daily/graph/BipolarOrientation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipolarOrientation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct BipolarFailure {\n    enum class Kind { unreachable,\
    \ articulation };\n    Kind kind;\n    int cut, first, second;\n};\n\nstruct BipolarOrientation\
    \ {\n    std::vector<int> rank, order;\n    std::vector<std::optional<std::size_t>>\
    \ lower_edge, higher_edge;\n    std::optional<BipolarFailure> failure;\n};\n\n\
    inline BipolarOrientation bipolar_orientation(\n    int n, std::span<const std::pair<int,\
    \ int>> edges, int s, int t) {\n    using Size = std::size_t;\n    if (n < 0)\
    \ throw std::invalid_argument(\"negative bipolar graph size\");\n    const auto\
    \ check = [&](int v) {\n        if (v < 0 || v >= n) throw std::out_of_range(\"\
    bipolar vertex outside graph\");\n    };\n    check(s); check(t);\n    if (s ==\
    \ t) throw std::invalid_argument(\"bipolar source and sink must differ\");\n \
    \   const auto fail = [](BipolarFailure::Kind kind, int cut, int a, int b) {\n\
    \        BipolarOrientation r;\n        r.failure = BipolarFailure{kind, cut,\
    \ a, b};\n        return r;\n    };\n    if (edges.empty()) return fail(BipolarFailure::Kind::unreachable,\
    \ -1, s, t);\n\n    const Size virtual_st = edges.size();\n    struct Arc { int\
    \ to; Size id; };\n    std::vector<std::vector<Arc>> adj(n);\n    adj[s].push_back({t,\
    \ virtual_st});\n    adj[t].push_back({s, virtual_st});\n    for (Size i = 0;\
    \ i < edges.size(); ++i) {\n        const auto [u, v] = edges[i];\n        check(u);\
    \ check(v);\n        if (u == v) throw std::invalid_argument(\"bipolar orientation\
    \ does not accept self-loops\");\n        adj[u].push_back({v, i});\n        adj[v].push_back({u,\
    \ i});\n    }\n    constexpr Size none = std::numeric_limits<Size>::max();\n \
    \   std::vector<int> pre(n, -1), low(n), parent(n, -1), preorder, dfs;\n    std::vector<Size>\
    \ cursor(n), parent_edge(n, none);\n    const auto discover = [&](int v) {\n \
    \       pre[v] = low[v] = static_cast<int>(preorder.size());\n        preorder.push_back(v);\n\
    \        dfs.push_back(v);\n    };\n    discover(s);\n    while (!dfs.empty())\
    \ {\n        const int v = dfs.back();\n        if (cursor[v] == adj[v].size())\
    \ {\n            dfs.pop_back();\n            if (parent[v] >= 0) low[parent[v]]\
    \ = std::min(low[parent[v]], low[v]);\n            continue;\n        }\n    \
    \    const auto [w, id] = adj[v][cursor[v]++];\n        if (id == parent_edge[v])\
    \ continue;\n        if (pre[w] >= 0) low[v] = std::min(low[v], pre[w]);\n   \
    \     else {\n            parent[w] = v;\n            parent_edge[w] = id;\n \
    \           discover(w);\n        }\n    }\n    for (int v = 0; v < n; ++v)\n\
    \        if (pre[v] < 0) return fail(BipolarFailure::Kind::unreachable, -1, s,\
    \ v);\n    for (int v : preorder) {\n        if (v == s || v == t) continue;\n\
    \        const int p = parent[v];\n        if (low[v] >= pre[p])\n           \
    \ return fail(BipolarFailure::Kind::articulation, p, v, p == s ? t : s);\n   \
    \ }\n\n    // Tarjan's signed list insertion, with low indexed through the DFS\
    \ preorder.\n    std::vector<bool> positive(n);\n    std::vector<int> prev(n,\
    \ -1), next(n, -1);\n    next[s] = t;\n    prev[t] = s;\n    for (int v : preorder)\
    \ {\n        if (v == s || v == t) continue;\n        const int p = parent[v];\n\
    \        if (!positive[preorder[low[v]]]) {\n            prev[v] = prev[p]; next[v]\
    \ = p;\n            if (prev[v] >= 0) next[prev[v]] = v;\n            prev[p]\
    \ = v;\n            positive[p] = true;\n        } else {\n            next[v]\
    \ = next[p]; prev[v] = p;\n            if (next[v] >= 0) prev[next[v]] = v;\n\
    \            next[p] = v;\n            positive[p] = false;\n        }\n    }\n\
    \    BipolarOrientation result;\n    result.rank.resize(n);\n    result.order.reserve(n);\n\
    \    for (int v = s; v >= 0; v = next[v]) {\n        result.rank[v] = static_cast<int>(result.order.size());\n\
    \        result.order.push_back(v);\n    }\n    result.lower_edge.resize(n);\n\
    \    result.higher_edge.resize(n);\n    for (Size i = 0; i < edges.size(); ++i)\
    \ {\n        auto [u, v] = edges[i];\n        if (result.rank[u] > result.rank[v])\
    \ std::swap(u, v);\n        if (!result.higher_edge[u]) result.higher_edge[u]\
    \ = i;\n        if (!result.lower_edge[v]) result.lower_edge[v] = i;\n    }\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/yosupo-st-numbering.test.cpp\"\
    \n#include <iostream>\n#line 6 \"verify/verify-yosupo-graph/yosupo-st-numbering.test.cpp\"\
    \n\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int cases;\n    if (!(std::cin >> cases)) return 0;\n    while (cases--)\
    \ {\n        int n, m, s, t;\n        std::cin >> n >> m >> s >> t;\n        std::vector<std::pair<int,\
    \ int>> edges(m);\n        for (auto& [u, v] : edges) std::cin >> u >> v;\n  \
    \      const auto result = eez::daily::bipolar_orientation(n, edges, s, t);\n\
    \        if (result.failure) std::cout << \"No\\n\";\n        else {\n       \
    \     std::cout << \"Yes\\n\";\n            for (int v = 0; v < n; ++v) std::cout\
    \ << result.rank[v] << (v + 1 == n ? '\\n' : ' ');\n        }\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/st_numbering\"\n#include\
    \ \"../../daily/graph/BipolarOrientation.hpp\"\n#include <iostream>\n#include\
    \ <utility>\n#include <vector>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int cases;\n    if (!(std::cin >> cases)) return\
    \ 0;\n    while (cases--) {\n        int n, m, s, t;\n        std::cin >> n >>\
    \ m >> s >> t;\n        std::vector<std::pair<int, int>> edges(m);\n        for\
    \ (auto& [u, v] : edges) std::cin >> u >> v;\n        const auto result = eez::daily::bipolar_orientation(n,\
    \ edges, s, t);\n        if (result.failure) std::cout << \"No\\n\";\n       \
    \ else {\n            std::cout << \"Yes\\n\";\n            for (int v = 0; v\
    \ < n; ++v) std::cout << result.rank[v] << (v + 1 == n ? '\\n' : ' ');\n     \
    \   }\n    }\n}\n"
  dependsOn:
  - daily/graph/BipolarOrientation.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-st-numbering.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-st-numbering.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-st-numbering.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-st-numbering.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-st-numbering.test.cpp
---
