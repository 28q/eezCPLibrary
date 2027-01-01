---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/HypotheticalSingleLineFarePaths.hpp
    title: "\u8FBA\u8272\u4E00\u7A2E\u985E\u3060\u3051\u306E\u91CD\u307F\u3092\u5909\
      \u66F4\u3057\u305F\u6728\u8DDD\u96E2\u30AF\u30A8\u30EA"
  - icon: ':warning:'
    path: daily/algorithm/IndependentTreeTripDiscounts.hpp
    title: "\u6728\u306E\u72EC\u7ACB\u9802\u70B9\u96C6\u5408\u306E\u901A\u904E\u8CBB\
      \u534A\u6E1B\u306B\u3088\u308B\u5168\u6307\u5B9A\u7D4C\u8DEF\u8CBB\u7528\u6700\
      \u5C0F\u5316"
  - icon: ':warning:'
    path: daily/algorithm/RechargingStationCapacity.hpp
    title: "\u88DC\u7D66\u70B9\u9593\u306E\u8DDD\u96E2\u4E0A\u9650\u306E\u6700\u5C0F\
      \u5024\uFF08\u88DC\u7D66\u70B9\u5BFE\u30DC\u30C8\u30EB\u30CD\u30C3\u30AF\u8DDD\
      \u96E2\uFF09"
  - icon: ':warning:'
    path: daily/algorithm/SimultaneousDirectedTripDemands.hpp
    title: "\u6307\u5B9A\u5168\u6709\u5411\u5230\u9054\u8981\u6C42\u3092\u6E80\u305F\
      \u3059\u7121\u5411\u30B0\u30E9\u30D5\u5411\u304D\u4ED8\u3051"
  - icon: ':warning:'
    path: daily/algorithm/SingleRoadRemovalsForTwoZones.hpp
    title: "\u8FBA\u4E00\u3064\u306E\u524A\u9664\u3067\u4E8C\u90E8\u30B0\u30E9\u30D5\
      \u3068\u306A\u308B\u5168\u5019\u88DC\u8FBA"
  - icon: ':warning:'
    path: daily/algorithm/SwapRearrangement.hpp
    title: "\u4EFB\u610F\u4EA4\u63DB\u30FB\u7121\u5411\u8FBA\u4E0A\u306E\u4EA4\u63DB\
      \u306B\u3088\u308B\u5217\u306E\u4E26\u3079\u66FF\u3048"
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineTreePathPositions.hpp
    title: "\u6728\u30D1\u30B9\u306E k \u756A\u76EE\u306E\u9802\u70B9\u3092\u4E00\u62EC\
      \u53D6\u5F97"
  - icon: ':warning:'
    path: tests/daily_graph_queries_and_order.cpp
    title: tests/daily_graph_queries_and_order.cpp
  - icon: ':warning:'
    path: tests/daily_graph_witnesses.cpp
    title: tests/daily_graph_witnesses.cpp
  - icon: ':warning:'
    path: tests/daily_sequence_judge_samples.cpp
    title: tests/daily_sequence_judge_samples.cpp
  - icon: ':warning:'
    path: tests/daily_swap_rearrangement.cpp
    title: tests/daily_swap_rearrangement.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_09.cpp
    title: tests/sequence_transport/batch2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_13.cpp
    title: tests/sequence_transport/batch2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_27.cpp
    title: tests/sequence_transport/batch2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_28.cpp
    title: tests/sequence_transport/batch2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_29.cpp
    title: tests/sequence_transport/batch2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_09.cpp
    title: tests/sequence_transport/official2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_13.cpp
    title: tests/sequence_transport/official2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_27.cpp
    title: tests/sequence_transport/official2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_28.cpp
    title: tests/sequence_transport/official2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_29.cpp
    title: tests/sequence_transport/official2_29.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp
    title: verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-lca-offline.test.cpp
    title: verify/verify-yosupo-tree/yosupo-lca-offline.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineLCA.hpp
  bundledCode: "#line 2 \"daily/tree/OfflineLCA.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Parent -1\
    \ denotes a root. Answers are in input query order.\ninline std::vector<int> offline_lca(std::span<const\
    \ int> parent,\n                                    std::span<const std::pair<int,int>>\
    \ queries) {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"too many vertices\");\n    const int n = static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    for (int v=0; v<n; ++v) {\n\
    \        const int p=parent[v];\n        if (p < -1 || p >= n) throw std::out_of_range(\"\
    parent vertex\");\n        if (p >= 0) children[p].push_back(v);\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0; i<queries.size(); ++i) {\n        const auto [u,v]=queries[i];\n\
    \        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"LCA query vertex\"\
    );\n        at[u].emplace_back(v,i);\n        at[v].emplace_back(u,i);\n    }\n\
    \    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n),\
    \ root(n,-1);\n    std::vector<bool> done(n);\n    auto find=[&](int u) {\n  \
    \      while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }\n        return u;\n\
    \    };\n    struct Frame { int vertex; Id next; };\n    std::vector<Frame> stack;\n\
    \    int seen=0;\n    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r;\
    \ ++seen; stack.push_back({v,0}); };\n    for (int r=0; r<n; ++r) if (parent[r]==-1)\
    \ {\n        enter(r,r);\n        while (!stack.empty()) {\n            auto&\
    \ [v,i]=stack.back();\n            if (i<children[v].size()) { enter(children[v][i++],r);\
    \ continue; }\n            done[v]=true;\n            for (auto [w,id]:at[v])\
    \ if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];\n            const int\
    \ u=v;\n            stack.pop_back();\n            if (!stack.empty()) {\n   \
    \             const int p=stack.back().vertex;\n                int a=find(p),b=find(u);\n\
    \                if (size[a]<size[b]) std::swap(a,b);\n                dsu[b]=a;\
    \ size[a]+=size[b]; ancestor[a]=p;\n            }\n        }\n    }\n    if (seen!=n)\
    \ throw std::invalid_argument(\"parent array contains a cycle\");\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineLCA.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n#include\
    \ <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Parent -1 denotes\
    \ a root. Answers are in input query order.\ninline std::vector<int> offline_lca(std::span<const\
    \ int> parent,\n                                    std::span<const std::pair<int,int>>\
    \ queries) {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"too many vertices\");\n    const int n = static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    for (int v=0; v<n; ++v) {\n\
    \        const int p=parent[v];\n        if (p < -1 || p >= n) throw std::out_of_range(\"\
    parent vertex\");\n        if (p >= 0) children[p].push_back(v);\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0; i<queries.size(); ++i) {\n        const auto [u,v]=queries[i];\n\
    \        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"LCA query vertex\"\
    );\n        at[u].emplace_back(v,i);\n        at[v].emplace_back(u,i);\n    }\n\
    \    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n),\
    \ root(n,-1);\n    std::vector<bool> done(n);\n    auto find=[&](int u) {\n  \
    \      while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }\n        return u;\n\
    \    };\n    struct Frame { int vertex; Id next; };\n    std::vector<Frame> stack;\n\
    \    int seen=0;\n    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r;\
    \ ++seen; stack.push_back({v,0}); };\n    for (int r=0; r<n; ++r) if (parent[r]==-1)\
    \ {\n        enter(r,r);\n        while (!stack.empty()) {\n            auto&\
    \ [v,i]=stack.back();\n            if (i<children[v].size()) { enter(children[v][i++],r);\
    \ continue; }\n            done[v]=true;\n            for (auto [w,id]:at[v])\
    \ if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];\n            const int\
    \ u=v;\n            stack.pop_back();\n            if (!stack.empty()) {\n   \
    \             const int p=stack.back().vertex;\n                int a=find(p),b=find(u);\n\
    \                if (size[a]<size[b]) std::swap(a,b);\n                dsu[b]=a;\
    \ size[a]+=size[b]; ancestor[a]=p;\n            }\n        }\n    }\n    if (seen!=n)\
    \ throw std::invalid_argument(\"parent array contains a cycle\");\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/OfflineLCA.hpp
  requiredBy:
  - tests/daily_swap_rearrangement.cpp
  - tests/daily_graph_witnesses.cpp
  - tests/daily_graph_queries_and_order.cpp
  - tests/daily_sequence_judge_samples.cpp
  - tests/sequence_transport/batch2_29.cpp
  - tests/sequence_transport/batch2_09.cpp
  - tests/sequence_transport/batch2_28.cpp
  - tests/sequence_transport/official2_29.cpp
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_09.cpp
  - tests/sequence_transport/official2_28.cpp
  - tests/sequence_transport/official2_27.cpp
  - tests/sequence_transport/batch2_13.cpp
  - tests/sequence_transport/official2_13.cpp
  - daily/algorithm/SwapRearrangement.hpp
  - daily/algorithm/RechargingStationCapacity.hpp
  - daily/algorithm/SimultaneousDirectedTripDemands.hpp
  - daily/algorithm/HypotheticalSingleLineFarePaths.hpp
  - daily/algorithm/SingleRoadRemovalsForTwoZones.hpp
  - daily/algorithm/IndependentTreeTripDiscounts.hpp
  - daily/tree/OfflineTreePathPositions.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-lca-offline.test.cpp
  - verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp
documentation_of: daily/tree/OfflineLCA.hpp
layout: document
title: "\u30AA\u30D5\u30E9\u30A4\u30F3 LCA\uFF08\u6700\u8FD1\u5171\u901A\u7956\u5148\
  \uFF09\u306E\u4E00\u62EC\u8A08\u7B97"
---

根付き森と頂点対の一覧に対し、各頂点対の最近共通祖先（LCA）を一括で求める。

親の値は頂点番号（$0$ 始まり）または根を表す `-1`。親の番号順に制約はありません。
異なる木の対には `-1`、同じ頂点の対にはその頂点を返します。

## API

`offline_lca(parent, queries)` に整数の親配列と `(a,b)` の列を渡し、`vector<int>` を得ます。
親の循環は `std::invalid_argument`、範囲外の親や照会頂点は `std::out_of_range`。
空の森では照会も空の場合だけ有効です。照会を解くにはすべての頂点対が事前に必要です。

## 計算量

頂点数 $N$、質問数 $Q$ として時間 $O((N+Q)\alpha(N))$、領域 $O(N+Q)$。Tarjan の木走査と Union–Find を用いる。深さに比例する再帰は使わない。

```cpp
#include "daily/tree/OfflineLCA.hpp"
int main() {
    std::vector<int> p = {-1,0,0,1,-1};
    std::vector<std::pair<int,int>> q = { {3,2},{1,3},{2,4}};
    return eez::daily::offline_lca(p,q) != std::vector<int>{0,1,-1};
}
```
