---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_batch_and_dynamic.cpp
    title: tests/daily_graph_batch_and_dynamic.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DirectedReachabilityBatch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedReachabilityBatch.hpp
  bundledCode: "#line 2 \"daily/graph/DirectedReachabilityBatch.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedReachabilityBatch.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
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
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/DirectedReachabilityBatch.hpp\"\
    \n#include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #line 12 \"daily/graph/DirectedReachabilityBatch.hpp\"\n\nnamespace eez::daily\
    \ {\n\n// Answers many directed reachability queries with only linear working\
    \ space.\ninline std::vector<bool> directed_reachability_batch(\n    const std::vector<std::vector<int>>&\
    \ graph,std::span<const std::pair<int,int>> query) {\n    using Id=std::size_t;\n\
    \    if (graph.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n    \
    \    throw std::length_error(\"too many reachability vertices\");\n    const auto\
    \ check=[&](int v) {\n        if (v<0 || static_cast<Id>(v)>=graph.size()) throw\
    \ std::out_of_range(\"reachability vertex\");\n    };\n    for (const auto& adj:graph)\
    \ for (int w:adj) check(w);\n    for (auto [a,b]:query) { check(a); check(b);\
    \ }\n    std::vector<bool> ans(query.size());\n    if (query.empty()) return ans;\n\
    \    const auto scc=strongly_connected_components(graph);\n    const int n=static_cast<int>(scc.dag.size());\n\
    \    std::vector<bool> is_source(n),is_target(n);\n    int sources=0,targets=0;\n\
    \    for (Id i=0;i<query.size();++i) {\n        const auto [a,b]=query[i];\n \
    \       const int u=scc.id[a],v=scc.id[b];\n        if (u==v) { ans[i]=true; continue;\
    \ }\n        // The condensation has increasing topological component IDs.\n \
    \       if (u>v) continue;\n        if (!is_source[u]) { is_source[u]=true; ++sources;\
    \ }\n        if (!is_target[v]) { is_target[v]=true; ++targets; }\n    }\n   \
    \ const bool forward=sources<=targets;\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ by(n);\n    for (Id i=0;i<query.size();++i) {\n        const int u=scc.id[query[i].first],v=scc.id[query[i].second];\n\
    \        if (u<v) by[forward ? u : v].emplace_back(forward ? v : u,i);\n    }\n\
    \    std::vector<int> keys;\n    for (int v=0;v<n;++v) if (!by[v].empty()) keys.push_back(v);\n\
    \    std::vector<std::uint64_t> mask(n);\n    for (Id start=0;start<keys.size();start+=64)\
    \ {\n        std::fill(mask.begin(),mask.end(),0);\n        const Id size=std::min<Id>(64,keys.size()-start);\n\
    \        for (Id i=0;i<size;++i) mask[keys[start+i]]=std::uint64_t{1}<<i;\n  \
    \      if (forward) {\n            for (int v=0;v<n;++v) if (mask[v])\n      \
    \          for (int w:scc.dag[v]) mask[w]|=mask[v];\n        } else {\n      \
    \      for (int v=n;v-->0;) for (int w:scc.dag[v]) mask[v]|=mask[w];\n       \
    \ }\n        for (Id i=0;i<size;++i)\n            for (auto [v,q]:by[keys[start+i]])\
    \ ans[q]=bool((mask[v]>>i)&1);\n    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedReachabilityBatch.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DirectedReachabilityBatch.hpp.html\n\
    #include \"StronglyConnectedComponents.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Answers\
    \ many directed reachability queries with only linear working space.\ninline std::vector<bool>\
    \ directed_reachability_batch(\n    const std::vector<std::vector<int>>& graph,std::span<const\
    \ std::pair<int,int>> query) {\n    using Id=std::size_t;\n    if (graph.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many reachability vertices\");\n    const\
    \ auto check=[&](int v) {\n        if (v<0 || static_cast<Id>(v)>=graph.size())\
    \ throw std::out_of_range(\"reachability vertex\");\n    };\n    for (const auto&\
    \ adj:graph) for (int w:adj) check(w);\n    for (auto [a,b]:query) { check(a);\
    \ check(b); }\n    std::vector<bool> ans(query.size());\n    if (query.empty())\
    \ return ans;\n    const auto scc=strongly_connected_components(graph);\n    const\
    \ int n=static_cast<int>(scc.dag.size());\n    std::vector<bool> is_source(n),is_target(n);\n\
    \    int sources=0,targets=0;\n    for (Id i=0;i<query.size();++i) {\n       \
    \ const auto [a,b]=query[i];\n        const int u=scc.id[a],v=scc.id[b];\n   \
    \     if (u==v) { ans[i]=true; continue; }\n        // The condensation has increasing\
    \ topological component IDs.\n        if (u>v) continue;\n        if (!is_source[u])\
    \ { is_source[u]=true; ++sources; }\n        if (!is_target[v]) { is_target[v]=true;\
    \ ++targets; }\n    }\n    const bool forward=sources<=targets;\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ by(n);\n    for (Id i=0;i<query.size();++i) {\n        const int u=scc.id[query[i].first],v=scc.id[query[i].second];\n\
    \        if (u<v) by[forward ? u : v].emplace_back(forward ? v : u,i);\n    }\n\
    \    std::vector<int> keys;\n    for (int v=0;v<n;++v) if (!by[v].empty()) keys.push_back(v);\n\
    \    std::vector<std::uint64_t> mask(n);\n    for (Id start=0;start<keys.size();start+=64)\
    \ {\n        std::fill(mask.begin(),mask.end(),0);\n        const Id size=std::min<Id>(64,keys.size()-start);\n\
    \        for (Id i=0;i<size;++i) mask[keys[start+i]]=std::uint64_t{1}<<i;\n  \
    \      if (forward) {\n            for (int v=0;v<n;++v) if (mask[v])\n      \
    \          for (int w:scc.dag[v]) mask[w]|=mask[v];\n        } else {\n      \
    \      for (int v=n;v-->0;) for (int w:scc.dag[v]) mask[v]|=mask[w];\n       \
    \ }\n        for (Id i=0;i<size;++i)\n            for (auto [v,q]:by[keys[start+i]])\
    \ ans[q]=bool((mask[v]>>i)&1);\n    }\n    return ans;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/graph/DirectedReachabilityBatch.hpp
  requiredBy:
  - tests/daily_graph_batch_and_dynamic.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DirectedReachabilityBatch.hpp
layout: document
title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u5230\u9054\u53EF\u80FD\u6027\u3092\u4E00\
  \u62EC\u5224\u5B9A"
---

有向グラフと頂点対の列に対し、各対の第一頂点から第二頂点へ到達できるかを求める。

頂点番号は 0 始まり。長さ 0 のパスを認める。閉路・自己ループ・並行辺も扱う。

## API

`directed_reachability_batch(graph, queries)` の入力は有向隣接リストと `(from,to)` の列。返り値は `vector<bool>` で照会の入力順。範囲外の端点は `std::out_of_range`。照会が空でも辺端点は検査します。この場合、強連結成分分解は行わず、追加領域は $O(1)$。

## 計算量

縮約 DAG の位相順で、始点の成分が終点の成分より前にある照会だけを集めます。
その異なる始点成分数と終点成分数の小さい方を $U$ とします。同じ成分なら真、逆の順なら偽と判定済みです。縮約 DAG の成分数を $C$、重複除去後の辺数を $D$ として、時間 $O(N+M+Q+(C+D)\lceil U/64\rceil)$、領域 $O(N+M+Q)$。縮約 DAG 上で片側を最大 64 個ずつビットで表し、必要な方向に伝播する。全組の到達可能性行列は持たない。

```cpp
#include "daily/graph/DirectedReachabilityBatch.hpp"
int main() {
    std::vector<std::vector<int>> g={ {1},{0,2},{} };
    std::vector<std::pair<int,int>> q={ {0,2},{2,0},{1,1} };
    return eez::daily::directed_reachability_batch(g,q) != std::vector<bool>{true,false,true};
}
```
