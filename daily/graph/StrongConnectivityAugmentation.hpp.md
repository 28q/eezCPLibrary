---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_queries_and_order.cpp
    title: tests/daily_graph_queries_and_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/StrongConnectivityAugmentation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/StrongConnectivityAugmentation.hpp
  bundledCode: "#line 2 \"daily/graph/StrongConnectivityAugmentation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StrongConnectivityAugmentation.hpp.html\n\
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
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/StrongConnectivityAugmentation.hpp\"\
    \n#include <limits>\n#include <stdexcept>\n#line 10 \"daily/graph/StrongConnectivityAugmentation.hpp\"\
    \n\nnamespace eez::daily {\nnamespace strong_augmentation_detail {\ninline SCCDecomposition\
    \ decomposition(const std::vector<std::vector<int>>& graph) {\n    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many SCC augmentation vertices\");\n  \
    \  for (const auto& adj:graph) for (int w:adj)\n        if (w<0 || static_cast<std::size_t>(w)>=graph.size())\
    \ throw std::out_of_range(\"SCC augmentation edge\");\n    return strongly_connected_components(graph);\n\
    }\ninline std::pair<std::vector<int>,std::vector<int>> ends(const std::vector<std::vector<int>>&\
    \ dag) {\n    const int n=static_cast<int>(dag.size());\n    std::vector<bool>\
    \ in(n);\n    for (const auto& adj:dag) for (int w:adj) in[w]=true;\n    std::vector<int>\
    \ sources,sinks;\n    for (int v=0;v<n;++v) {\n        if (!in[v]) sources.push_back(v);\n\
    \        if (dag[v].empty()) sinks.push_back(v);\n    }\n    return {std::move(sources),std::move(sinks)};\n\
    }\n}  // namespace strong_augmentation_detail\n\ninline std::size_t minimum_strong_augmentation_size(const\
    \ std::vector<std::vector<int>>& graph) {\n    auto scc=strong_augmentation_detail::decomposition(graph);\n\
    \    if (scc.dag.size()<=1) return 0;\n    const auto [sources,sinks]=strong_augmentation_detail::ends(scc.dag);\n\
    \    return std::max(sources.size(),sinks.size());\n}\n\ninline std::vector<std::pair<int,int>>\
    \ augment_strong_connectivity(\n    const std::vector<std::vector<int>>& graph)\
    \ {\n    auto scc=strong_augmentation_detail::decomposition(graph);\n    const\
    \ int n=static_cast<int>(scc.dag.size());\n    if (n<=1) return {};\n    const\
    \ auto [sources,sinks]=strong_augmentation_detail::ends(scc.dag);\n    std::vector<int>\
    \ used_at(n,-1),todo,free_sources,free_sinks;\n    std::vector<bool> paired_sink(n);\n\
    \    std::vector<std::pair<int,int>> pair;\n    for (int s:sources) {\n      \
    \  todo.clear(); todo.push_back(s); used_at[s]=s;\n        int t=-1;\n       \
    \ for (std::size_t i=0;i<todo.size();++i) {\n            const int v=todo[i];\n\
    \            if (scc.dag[v].empty() && !paired_sink[v]) { t=v; break; }\n    \
    \        for (int w:scc.dag[v]) if (used_at[w]!=s) { used_at[w]=s; todo.push_back(w);\
    \ }\n        }\n        if (t<0) free_sources.push_back(s);\n        else { pair.emplace_back(s,t);\
    \ paired_sink[t]=true; }\n    }\n    for (int t:sinks) if (!paired_sink[t]) free_sinks.push_back(t);\n\
    \    std::vector<std::pair<int,int>> out;\n    auto add=[&](int t,int s) { out.emplace_back(scc.groups[t].front(),scc.groups[s].front());\
    \ };\n    for (std::size_t i=0;i<pair.size();++i) add(pair[i].second,pair[(i+1)%pair.size()].first);\n\
    \    for (std::size_t i=0;i<std::max(free_sources.size(),free_sinks.size());++i)\n\
    \        add(i<free_sinks.size() ? free_sinks[i] : pair.front().second,\n    \
    \        i<free_sources.size() ? free_sources[i] : pair.front().first);\n    return\
    \ out;\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/StrongConnectivityAugmentation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/StrongConnectivityAugmentation.hpp.html\n\
    #include \"StronglyConnectedComponents.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <limits>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nnamespace strong_augmentation_detail {\ninline SCCDecomposition\
    \ decomposition(const std::vector<std::vector<int>>& graph) {\n    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many SCC augmentation vertices\");\n  \
    \  for (const auto& adj:graph) for (int w:adj)\n        if (w<0 || static_cast<std::size_t>(w)>=graph.size())\
    \ throw std::out_of_range(\"SCC augmentation edge\");\n    return strongly_connected_components(graph);\n\
    }\ninline std::pair<std::vector<int>,std::vector<int>> ends(const std::vector<std::vector<int>>&\
    \ dag) {\n    const int n=static_cast<int>(dag.size());\n    std::vector<bool>\
    \ in(n);\n    for (const auto& adj:dag) for (int w:adj) in[w]=true;\n    std::vector<int>\
    \ sources,sinks;\n    for (int v=0;v<n;++v) {\n        if (!in[v]) sources.push_back(v);\n\
    \        if (dag[v].empty()) sinks.push_back(v);\n    }\n    return {std::move(sources),std::move(sinks)};\n\
    }\n}  // namespace strong_augmentation_detail\n\ninline std::size_t minimum_strong_augmentation_size(const\
    \ std::vector<std::vector<int>>& graph) {\n    auto scc=strong_augmentation_detail::decomposition(graph);\n\
    \    if (scc.dag.size()<=1) return 0;\n    const auto [sources,sinks]=strong_augmentation_detail::ends(scc.dag);\n\
    \    return std::max(sources.size(),sinks.size());\n}\n\ninline std::vector<std::pair<int,int>>\
    \ augment_strong_connectivity(\n    const std::vector<std::vector<int>>& graph)\
    \ {\n    auto scc=strong_augmentation_detail::decomposition(graph);\n    const\
    \ int n=static_cast<int>(scc.dag.size());\n    if (n<=1) return {};\n    const\
    \ auto [sources,sinks]=strong_augmentation_detail::ends(scc.dag);\n    std::vector<int>\
    \ used_at(n,-1),todo,free_sources,free_sinks;\n    std::vector<bool> paired_sink(n);\n\
    \    std::vector<std::pair<int,int>> pair;\n    for (int s:sources) {\n      \
    \  todo.clear(); todo.push_back(s); used_at[s]=s;\n        int t=-1;\n       \
    \ for (std::size_t i=0;i<todo.size();++i) {\n            const int v=todo[i];\n\
    \            if (scc.dag[v].empty() && !paired_sink[v]) { t=v; break; }\n    \
    \        for (int w:scc.dag[v]) if (used_at[w]!=s) { used_at[w]=s; todo.push_back(w);\
    \ }\n        }\n        if (t<0) free_sources.push_back(s);\n        else { pair.emplace_back(s,t);\
    \ paired_sink[t]=true; }\n    }\n    for (int t:sinks) if (!paired_sink[t]) free_sinks.push_back(t);\n\
    \    std::vector<std::pair<int,int>> out;\n    auto add=[&](int t,int s) { out.emplace_back(scc.groups[t].front(),scc.groups[s].front());\
    \ };\n    for (std::size_t i=0;i<pair.size();++i) add(pair[i].second,pair[(i+1)%pair.size()].first);\n\
    \    for (std::size_t i=0;i<std::max(free_sources.size(),free_sinks.size());++i)\n\
    \        add(i<free_sinks.size() ? free_sinks[i] : pair.front().second,\n    \
    \        i<free_sources.size() ? free_sources[i] : pair.front().first);\n    return\
    \ out;\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/graph/StrongConnectivityAugmentation.hpp
  requiredBy:
  - tests/daily_graph_queries_and_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/StrongConnectivityAugmentation.hpp
layout: document
title: "\u6700\u5C11\u672C\u6570\u306E\u8FBA\u3067\u5F37\u9023\u7D50\u5316"
---

有向グラフに対し、強連結にするために必要な追加辺の最少本数と、その本数を実現する向き付き辺を求める。

頂点番号は $0$ 始まり。自己ループ・平行辺を許します。
既に強連結な場合、または頂点がない場合、追加数は $0$ で辺の列は空です。

## API

- `minimum_strong_augmentation_size(graph)`: 追加辺の最少本数だけを返す。
- `augment_strong_connectivity(graph)`: 追加する有向辺を `(from,to)` の列で返す。
- 入力は有向隣接リスト。返す端点は縮約後の成分番号ではなく、元の頂点番号です。入力は変更しない。範囲外の端点は `std::out_of_range`、頂点数が `INT_MAX` を超える場合は `std::length_error`。

## 計算量

本数のみは時間・領域 $O(N+M)$。強連結成分が二つ以上なら、縮約 DAG の入次数 $0$ の頂点数を $S$、出次数 $0$ の頂点数を $T$ とすると、答えは $\max(S,T)$。
縮約 DAG で孤立する成分は、源と吸収点の両方に数える。縮約 DAG の頂点数 $C$ と辺数 $D$ に対し、構成の時間は $O(N+M+S(C+D))$、領域は $O(N+M)$。各源から到達できる未使用の吸収点を選び、選んだ対を環につなぐ。成分が二つ未満なら縮約後の探索は行わない。

```cpp
#include "daily/graph/StrongConnectivityAugmentation.hpp"
int main() {
    std::vector<std::vector<int>> g={ {1},{2},{} };
    return eez::daily::augment_strong_connectivity(g) != std::vector<std::pair<int,int>>{ {2,0} };
}
```
