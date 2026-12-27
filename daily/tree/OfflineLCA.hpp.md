---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/HypotheticalSingleLineFarePaths.hpp
    title: "\u4E00\u3064\u306E\u8DEF\u7DDA\u8272\u3060\u3051\u5358\u4FA1\u3092\u5909\
      \u3048\u305F\u3068\u304D\u306E\u6728\u4E0A\u904B\u8CC3"
  - icon: ':warning:'
    path: daily/algorithm/IndependentTreeTripDiscounts.hpp
    title: "\u96A3\u63A5\u3057\u306A\u3044\u90FD\u5E02\u306B\u5272\u5F15\u3092\u9069\
      \u7528\u3057\u3066\u6728\u306E\u5168\u65C5\u7A0B\u3092\u6700\u5B89\u306B\u3059\
      \u308B"
  - icon: ':warning:'
    path: daily/algorithm/RechargingStationCapacity.hpp
    title: "\u88DC\u7D66\u5730\u70B9\u306E\u9593\u3092\u4F55\u5EA6\u3067\u3082\u6E80\
      \u5145\u96FB\u3057\u306A\u304C\u3089\u79FB\u52D5\u3059\u308B\u6700\u5C0F\u96FB\
      \u6C60\u5BB9\u91CF"
  - icon: ':warning:'
    path: daily/algorithm/SimultaneousDirectedTripDemands.hpp
    title: "\u5168\u3066\u306E\u6307\u5B9A\u65C5\u7A0B\u3092\u540C\u6642\u306B\u5B9F\
      \u73FE\u3059\u308B\u9053\u8DEF\u306E\u4E00\u65B9\u901A\u884C\u5316"
  - icon: ':warning:'
    path: daily/algorithm/SingleRoadRemovalsForTwoZones.hpp
    title: "\u9053\u8DEF\u3092\u4E00\u672C\u3060\u3051\u5916\u3057\u3066\u4E8C\u90E8\
      \u306B\u5206\u3051\u3089\u308C\u308B\u5168\u5019\u88DC"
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
  - tests/daily_sequence_judge_samples.cpp
  - tests/sequence_transport/official2_13.cpp
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/batch2_09.cpp
  - tests/sequence_transport/batch2_13.cpp
  - tests/sequence_transport/official2_29.cpp
  - tests/sequence_transport/official2_09.cpp
  - tests/sequence_transport/official2_28.cpp
  - tests/sequence_transport/official2_27.cpp
  - tests/sequence_transport/batch2_29.cpp
  - tests/sequence_transport/batch2_28.cpp
  - tests/daily_graph_witnesses.cpp
  - tests/daily_graph_queries_and_order.cpp
  - daily/tree/OfflineTreePathPositions.hpp
  - daily/algorithm/SingleRoadRemovalsForTwoZones.hpp
  - daily/algorithm/IndependentTreeTripDiscounts.hpp
  - daily/algorithm/SimultaneousDirectedTripDemands.hpp
  - daily/algorithm/HypotheticalSingleLineFarePaths.hpp
  - daily/algorithm/RechargingStationCapacity.hpp
  - daily/algorithm/SwapRearrangement.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp
  - verify/verify-yosupo-tree/yosupo-lca-offline.test.cpp
documentation_of: daily/tree/OfflineLCA.hpp
layout: document
title: "\u68EE\u306E\u4E00\u62EC\u6700\u5C0F\u5171\u901A\u7956\u5148"
---

親配列で表された根付き森と頂点対の列に対し、各対の最小共通祖先を入力順に求める。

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
