---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch07.cpp
    title: tests/sequence_transport/batch07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FloodSeedCompletion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FloodSeedCompletion.hpp
  bundledCode: "#line 2 \"daily/algorithm/FloodSeedCompletion.hpp\"\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FloodSeedCompletion.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FloodSeedCompletion.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 4 \"daily/graph/StronglyConnectedComponents.hpp\"\n#include <cstddef>\n\
    #include <utility>\n#line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\n\
    namespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
    \ between distinct SCCs.\nstruct SCCIds { int count; std::vector<int> id; };\n\
    \ninline SCCIds scc_ids(const std::vector<std::vector<int>>& g) {\n    const int\
    \ n = static_cast<int>(g.size());\n    std::vector<std::vector<int>> rev(n);\n\
    \    for (int v = 0; v < n; ++v) for (int u : g[v]) rev.at(u).push_back(v);\n\
    \    std::vector<int> order, stack, id(n, -1);\n    std::vector<unsigned char>\
    \ seen(n);\n    std::vector<std::size_t> next(n);\n    for (int s = 0; s < n;\
    \ ++s) if (!seen[s]) {\n        seen[s] = 1; stack.push_back(s);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            if (next[v]\
    \ == g[v].size()) { order.push_back(v); stack.pop_back(); }\n            else\
    \ if (int u = g[v][next[v]++]; !seen[u]) {\n                seen[u] = 1; stack.push_back(u);\n\
    \            }\n        }\n    }\n    int k = 0;\n    std::reverse(order.begin(),\
    \ order.end());\n    for (int s : order) if (id[s] < 0) {\n        id[s] = k;\
    \ stack.push_back(s);\n        while (!stack.empty()) {\n            int v = stack.back();\
    \ stack.pop_back();\n            for (int u : rev[v]) if (id[u] < 0) { id[u] =\
    \ k; stack.push_back(u); }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n\
    }\n\nstruct SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/algorithm/FloodSeedCompletion.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\
    \ flood_seed_completion(const std::vector<std::vector<int>> &g,\n            \
    \                                                 std::span<const int> p,\n  \
    \                                                           std::span<const int>\
    \ q) {\n    using namespace transport_detail;\n    int n = size(g.size());\n \
    \   check(g.size() == p.size() && g.size() == q.size());\n    bits(p);\n    bits(q);\n\
    \    for (auto &v : g)\n        for (int u : v)\n            check(u >= 0 && u\
    \ < n);\n    for (int i = 0; i < n; ++i) {\n        if (p[i] && !q[i])\n     \
    \       return std::nullopt;\n        for (int v : g[i])\n            if (q[i]\
    \ && !q[v])\n                return std::nullopt;\n    }\n    auto s = scc_ids(g);\n\
    \    std::vector<int> rep(s.count, -1);\n    std::vector<bool> pre(s.count);\n\
    \    for (int i = 0; i < n; ++i)\n        if (q[i]) {\n            int a = s.id[i];\n\
    \            rep[a] = i;\n            if (p[i])\n                pre[a] = true;\n\
    \            for (int v : g[i])\n                if (s.id[v] != a)\n         \
    \           pre[s.id[v]] = true;\n        }\n    std::vector<int> out;\n    for\
    \ (int i = 0; i < s.count; ++i)\n        if (rep[i] >= 0 && !pre[i])\n       \
    \     out.push_back(rep[i]);\n    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once\n// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FloodSeedCompletion.hpp\
    \ |\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FloodSeedCompletion.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/StronglyConnectedComponents.hpp\"\
    \n#include <optional>\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\
    \ flood_seed_completion(const std::vector<std::vector<int>> &g,\n            \
    \                                                 std::span<const int> p,\n  \
    \                                                           std::span<const int>\
    \ q) {\n    using namespace transport_detail;\n    int n = size(g.size());\n \
    \   check(g.size() == p.size() && g.size() == q.size());\n    bits(p);\n    bits(q);\n\
    \    for (auto &v : g)\n        for (int u : v)\n            check(u >= 0 && u\
    \ < n);\n    for (int i = 0; i < n; ++i) {\n        if (p[i] && !q[i])\n     \
    \       return std::nullopt;\n        for (int v : g[i])\n            if (q[i]\
    \ && !q[v])\n                return std::nullopt;\n    }\n    auto s = scc_ids(g);\n\
    \    std::vector<int> rep(s.count, -1);\n    std::vector<bool> pre(s.count);\n\
    \    for (int i = 0; i < n; ++i)\n        if (q[i]) {\n            int a = s.id[i];\n\
    \            rep[a] = i;\n            if (p[i])\n                pre[a] = true;\n\
    \            for (int v : g[i])\n                if (s.id[v] != a)\n         \
    \           pre[s.id[v]] = true;\n        }\n    std::vector<int> out;\n    for\
    \ (int i = 0; i < s.count; ++i)\n        if (rep[i] >= 0 && !pre[i])\n       \
    \     out.push_back(rep[i]);\n    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/algorithm/FloodSeedCompletion.hpp
  requiredBy:
  - tests/sequence_transport/batch07.cpp
  timestamp: '2026-12-25 02:28:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FloodSeedCompletion.hpp
layout: document
title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u5230\u9054\u9589\u5305\u3092\u76EE\u6A19\
  \u96C6\u5408\u306B\u3059\u308B\u6700\u5C11\u59CB\u70B9\u8FFD\u52A0"
---

## 問題

有向辺に沿って印が必ず伝播する。初期の印に点を追加して、伝播終了時の印を目標集合と一致させる。

## API

`flood_seed_completion(g,p,q)` は最少追加点の頂点列、不能なら `nullopt`を返す。

初期・目標は0/1配列。目標外へ到達した印は消せない。

## 計算量

N は頂点数、M は辺数。 時間 $O(N+M)$、領域 $O(N+M)$。

## なぜ正しいか

目標は後続閉でなければならない。目標内を強連結成分に縮約すると、入辺のない各成分に種が一つ必要十分で、既存印のある成分は追加不要。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FloodSeedCompletion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=flood_seed_completion({ {1},{2},{} },std::vector<int>{0,0,0},std::vector<int>{1,1,1}); assert(a && *a==std::vector<int>{0});
}
~~~
{% endraw %}
