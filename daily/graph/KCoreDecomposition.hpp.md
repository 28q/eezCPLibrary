---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/edge_trussness.cpp
    title: benchmarks/edge_trussness.cpp
  - icon: ':warning:'
    path: fast/graph/EdgeTrussness.hpp
    title: "k-truss \u5206\u89E3\uFF1A\u5404\u8FBA\u3092\u652F\u3048\u308B\u4E09\u89D2\
      \u5F62"
  - icon: ':warning:'
    path: tests/daily_structured_graph.cpp
    title: tests/daily_structured_graph.cpp
  - icon: ':warning:'
    path: tests/edge_trussness.cpp
    title: tests/edge_trussness.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/KCoreDecomposition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KCoreDecomposition.hpp
  bundledCode: "#line 2 \"daily/graph/KCoreDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KCoreDecomposition.hpp.html\n\
    #include <algorithm>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct KCoreDecomposition\
    \ {\n    std::vector<int> core,order;\n    int degeneracy=0;\n};\n\ninline KCoreDecomposition\
    \ k_core_decomposition(\n    int n,std::span<const std::pair<int,int>> edges)\
    \ {\n    if (n<0) throw std::invalid_argument(\"negative graph size\");\n    if\
    \ (edges.size()>std::size_t(std::numeric_limits<int>::max()/2))\n        throw\
    \ std::length_error(\"too many core decomposition edges\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (auto [u,v]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"core decomposition vertex\");\n        if (u==v) throw\
    \ std::invalid_argument(\"core decomposition self-loop\");\n        adj[u].push_back(v);\
    \ adj[v].push_back(u);\n    }\n    KCoreDecomposition r{std::vector<int>(n),std::vector<int>(n)};\n\
    \    auto& d=r.core; auto& order=r.order;\n    int max_deg=0;\n    for (int u=0;u<n;++u)\
    \ { d[u]=int(adj[u].size()); max_deg=std::max(max_deg,d[u]); }\n    std::vector<int>\
    \ first(std::size_t(max_deg)+1),pos(n);\n    for (int x:d) ++first[x];\n    for\
    \ (int x=0,i=0;x<=max_deg;++x) { int count=first[x]; first[x]=i; i+=count; }\n\
    \    auto next=first;\n    for (int u=0;u<n;++u) { pos[u]=next[d[u]]++; order[pos[u]]=u;\
    \ }\n    for (int u:order) {\n        for (int v:adj[u]) if (d[v]>d[u]) {\n  \
    \          const int j=first[d[v]]++, w=order[j];\n            std::swap(order[pos[v]],order[j]);\
    \ std::swap(pos[v],pos[w]);\n            --d[v];\n        }\n        r.degeneracy=std::max(r.degeneracy,d[u]);\n\
    \    }\n    return r;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KCoreDecomposition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/KCoreDecomposition.hpp.html\n\
    #include <algorithm>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct KCoreDecomposition\
    \ {\n    std::vector<int> core,order;\n    int degeneracy=0;\n};\n\ninline KCoreDecomposition\
    \ k_core_decomposition(\n    int n,std::span<const std::pair<int,int>> edges)\
    \ {\n    if (n<0) throw std::invalid_argument(\"negative graph size\");\n    if\
    \ (edges.size()>std::size_t(std::numeric_limits<int>::max()/2))\n        throw\
    \ std::length_error(\"too many core decomposition edges\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (auto [u,v]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"core decomposition vertex\");\n        if (u==v) throw\
    \ std::invalid_argument(\"core decomposition self-loop\");\n        adj[u].push_back(v);\
    \ adj[v].push_back(u);\n    }\n    KCoreDecomposition r{std::vector<int>(n),std::vector<int>(n)};\n\
    \    auto& d=r.core; auto& order=r.order;\n    int max_deg=0;\n    for (int u=0;u<n;++u)\
    \ { d[u]=int(adj[u].size()); max_deg=std::max(max_deg,d[u]); }\n    std::vector<int>\
    \ first(std::size_t(max_deg)+1),pos(n);\n    for (int x:d) ++first[x];\n    for\
    \ (int x=0,i=0;x<=max_deg;++x) { int count=first[x]; first[x]=i; i+=count; }\n\
    \    auto next=first;\n    for (int u=0;u<n;++u) { pos[u]=next[d[u]]++; order[pos[u]]=u;\
    \ }\n    for (int u:order) {\n        for (int v:adj[u]) if (d[v]>d[u]) {\n  \
    \          const int j=first[d[v]]++, w=order[j];\n            std::swap(order[pos[v]],order[j]);\
    \ std::swap(pos[v],pos[w]);\n            --d[v];\n        }\n        r.degeneracy=std::max(r.degeneracy,d[u]);\n\
    \    }\n    return r;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/KCoreDecomposition.hpp
  requiredBy:
  - fast/graph/EdgeTrussness.hpp
  - benchmarks/edge_trussness.cpp
  - tests/edge_trussness.cpp
  - tests/daily_structured_graph.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/KCoreDecomposition.hpp
layout: document
title: "k-core \u3068\u9000\u5316\u9806\u5E8F"
---

無向グラフに対し、各頂点のコア番号と、後ろに残る隣接頂点への辺数を退化度以下に抑えた順序を求める。

頂点番号は 0 始まり。自己ループ・負の頂点数は `std::invalid_argument`。範囲外の頂点は `std::out_of_range`。
平行辺はそれぞれ次数に数える。辺数が `INT_MAX/2` を超える場合は `std::length_error`。

## API

`k_core_decomposition(n,edges)` に無向辺 `(u,v)` の列を渡す。返り値:

- `core[v]`: 頂点 $v$ が属する最大の $k$-core の $k$。頂点 $v$ を含む誘導部分グラフの最小次数のうち最大の値。
- `order`: 次数バケットから得る退化順序。コア番号が非減少になる頂点列で、順序で後ろにある頂点への辺数は各頂点のコア番号以下。コア番号が等しい頂点の相対順序は規定しない。
- `degeneracy`: 全頂点のコア番号の最大値。空グラフでは 0。

$k$-core は `core[v] >= k` の頂点が誘導する部分グラフ。辺集合は返さない。必要なら両端のコア番号がともに $k$ 以上の辺を元の入力から抜き出す（平行辺も残す）。
処理順の後ろ側にある頂点への辺数はコア番号以下だが、その辺数がコア番号と等しいとは限らない。

## 計算量

頂点数 $N$、辺数 $M$ として時間・領域ともに $O(N+M)$。次数ごとにバケットを分けて頂点を処理する。

```cpp
#include "daily/graph/KCoreDecomposition.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1}, {1,2}, {2,0}, {2,3} };
    auto r=eez::daily::k_core_decomposition(4,e);
    return !(r.degeneracy==2 && r.core[0]==2 && r.core[3]==1);
}
```
