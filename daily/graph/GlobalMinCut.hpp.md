---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_toolbox.cpp
    title: tests/daily_graph_toolbox.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/GlobalMinCut.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GlobalMinCut.hpp
  bundledCode: "#line 2 \"daily/graph/GlobalMinCut.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/GlobalMinCut.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct GlobalCutEdge { int a,b; long long weight; };\nstruct GlobalMinCut {\
    \ long long weight; std::vector<bool> side; };\n\n// Stoer-Wagner. Each phase\
    \ contracts the last two vertices of a maximum\n// adjacency search and checks\
    \ the cut isolating the last one.\ninline GlobalMinCut global_min_cut(int n,std::span<const\
    \ GlobalCutEdge> edges) {\n    if (n<0) throw std::invalid_argument(\"negative\
    \ graph size\");\n    std::vector<std::vector<long long>> w(n,std::vector<long\
    \ long>(n));\n    long long total=0;\n    for (auto [u,v,x]:edges) {\n       \
    \ if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"min-cut vertex\");\n\
    \        if (x<0) throw std::invalid_argument(\"negative cut weight\");\n    \
    \    if (u==v) continue;\n        if (x>std::numeric_limits<long long>::max()-total)\n\
    \            throw std::overflow_error(\"total cut edge weight overflow\");\n\
    \        total+=x;\n        w[u][v]+=x; w[v][u]+=x;\n    }\n    if (n<2) return\
    \ {0,std::vector<bool>(n,false)};\n    std::vector<int> active(n);\n    std::iota(active.begin(),active.end(),0);\n\
    \    std::vector<std::vector<int>> members(n);\n    for (int u=0;u<n;++u) members[u].push_back(u);\n\
    \    GlobalMinCut best{total,std::vector<bool>(n,false)};\n    best.side[0]=true;\n\
    \    while (active.size()>1) {\n        std::vector<long long> weight(n);\n  \
    \      std::vector<bool> used(n);\n        int prev=-1;\n        for (std::size_t\
    \ i=0;i<active.size();++i) {\n            int v=-1;\n            std::size_t pos=0;\n\
    \            for (std::size_t j=0;j<active.size();++j) {\n                int\
    \ u=active[j];\n                if (!used[u] && (v<0 || weight[u]>weight[v]))\
    \ { v=u; pos=j; }\n            }\n            if (i+1==active.size()) {\n    \
    \            if (weight[v]<best.weight) {\n                    best={weight[v],std::vector<bool>(n,false)};\n\
    \                    for (int u:members[v]) best.side[u]=true;\n             \
    \   }\n                for (int u:active) if (u!=prev && u!=v) {\n           \
    \         w[prev][u]+=w[v][u];\n                    w[u][prev]=w[prev][u];\n \
    \               }\n                members[prev].insert(members[prev].end(),members[v].begin(),members[v].end());\n\
    \                std::vector<int>().swap(members[v]);\n                active[pos]=active.back();\
    \ active.pop_back();\n                break;\n            }\n            used[v]=true;\
    \ prev=v;\n            for (int u:active) if (!used[u]) weight[u]+=w[v][u];\n\
    \        }\n    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GlobalMinCut.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/GlobalMinCut.hpp.html\n#include\
    \ <cstddef>\n#include <limits>\n#include <numeric>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nstruct GlobalCutEdge { int a,b; long long weight; };\nstruct GlobalMinCut {\
    \ long long weight; std::vector<bool> side; };\n\n// Stoer-Wagner. Each phase\
    \ contracts the last two vertices of a maximum\n// adjacency search and checks\
    \ the cut isolating the last one.\ninline GlobalMinCut global_min_cut(int n,std::span<const\
    \ GlobalCutEdge> edges) {\n    if (n<0) throw std::invalid_argument(\"negative\
    \ graph size\");\n    std::vector<std::vector<long long>> w(n,std::vector<long\
    \ long>(n));\n    long long total=0;\n    for (auto [u,v,x]:edges) {\n       \
    \ if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"min-cut vertex\");\n\
    \        if (x<0) throw std::invalid_argument(\"negative cut weight\");\n    \
    \    if (u==v) continue;\n        if (x>std::numeric_limits<long long>::max()-total)\n\
    \            throw std::overflow_error(\"total cut edge weight overflow\");\n\
    \        total+=x;\n        w[u][v]+=x; w[v][u]+=x;\n    }\n    if (n<2) return\
    \ {0,std::vector<bool>(n,false)};\n    std::vector<int> active(n);\n    std::iota(active.begin(),active.end(),0);\n\
    \    std::vector<std::vector<int>> members(n);\n    for (int u=0;u<n;++u) members[u].push_back(u);\n\
    \    GlobalMinCut best{total,std::vector<bool>(n,false)};\n    best.side[0]=true;\n\
    \    while (active.size()>1) {\n        std::vector<long long> weight(n);\n  \
    \      std::vector<bool> used(n);\n        int prev=-1;\n        for (std::size_t\
    \ i=0;i<active.size();++i) {\n            int v=-1;\n            std::size_t pos=0;\n\
    \            for (std::size_t j=0;j<active.size();++j) {\n                int\
    \ u=active[j];\n                if (!used[u] && (v<0 || weight[u]>weight[v]))\
    \ { v=u; pos=j; }\n            }\n            if (i+1==active.size()) {\n    \
    \            if (weight[v]<best.weight) {\n                    best={weight[v],std::vector<bool>(n,false)};\n\
    \                    for (int u:members[v]) best.side[u]=true;\n             \
    \   }\n                for (int u:active) if (u!=prev && u!=v) {\n           \
    \         w[prev][u]+=w[v][u];\n                    w[u][prev]=w[prev][u];\n \
    \               }\n                members[prev].insert(members[prev].end(),members[v].begin(),members[v].end());\n\
    \                std::vector<int>().swap(members[v]);\n                active[pos]=active.back();\
    \ active.pop_back();\n                break;\n            }\n            used[v]=true;\
    \ prev=v;\n            for (int u:active) if (!used[u]) weight[u]+=w[v][u];\n\
    \        }\n    }\n    return best;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/GlobalMinCut.hpp
  requiredBy:
  - tests/daily_graph_toolbox.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/GlobalMinCut.hpp
layout: document
title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u5927\u57DF\u6700\u5C0F\u30AB\u30C3\u30C8"
---

各辺に非負の重みをもつ無向グラフに対し、頂点集合を空でない二群に分け、群をまたぐ辺の重みの和を最小化する。

頂点は 0 始まり。平行辺はそれぞれ寄与し、自己ループはカットの重みには加えません。
  入力検査では自己ループも含めて辺重みが非負であることが必要です。非連結な場合の最小値は 0。
自己ループ以外の全辺重みの和は `long long` に収まる必要があり、超えると `std::overflow_error`。最小カット重み自体が収まる場合も同じです。

## API

`global_min_cut(n,edges)` に `GlobalCutEdge{a,b,weight}` の列を渡す。

- `weight`: 二群をまたぐ辺の重みの最小値。
- `side[v]`: 頂点 $v$ が解の一方の群に入るか。同じ最小値をもつ分け方が複数ある場合、そのうちの一つを返す。

頂点数が 0 または 1 の場合は分割ができないため、`weight = 0` とすべて偽の `side` を返す。
始点・終点を固定した無向グラフの最小カットには、各無向辺を同容量の逆向き有向辺二本にして `MaxFlow` を使います。

## 計算量

頂点数 $N$、辺数 $M$ として、Stoer–Wagner 法で時間 $O(N^3+M)$、領域 $O(N^2)$。

```cpp
#include "daily/graph/GlobalMinCut.hpp"
int main() {
    using namespace eez::daily;
    std::vector<GlobalCutEdge> e = { {0,1,2}, {1,2,3}, {2,0,4} };
    auto r=global_min_cut(3,e);
    return !(r.weight==5 && r.side[0]!=r.side[1]);
}
```
