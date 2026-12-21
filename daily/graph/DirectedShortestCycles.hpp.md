---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_directed_shortest_cycles.cpp
    title: tests/daily_directed_shortest_cycles.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DirectedShortestCycles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedShortestCycles.hpp
  bundledCode: "#line 2 \"daily/graph/DirectedShortestCycles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedShortestCycles.hpp.html\n\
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
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/DirectedShortestCycles.hpp\"\
    \n#include <functional>\n#include <limits>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#line 14 \"daily/graph/DirectedShortestCycles.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct DirectedCycleArc { int from,to; long long\
    \ cost; };\nstruct MinimumDirectedCycle { long long cost; std::vector<std::size_t>\
    \ edge_ids; };\n\nclass DirectedShortestCycles {\n    using Id = std::size_t;\n\
    \    using U = unsigned long long;\n    static constexpr U large = static_cast<U>(std::numeric_limits<long\
    \ long>::max())+1;\n    static constexpr U none = std::numeric_limits<U>::max();\n\
    \    std::vector<DirectedCycleArc> arcs;\n    std::vector<std::vector<Id>> out,\
    \ in;\n    std::vector<int> part, local, size_part;\n\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<std::size_t>(v) >= out.size())\n       \
    \     throw std::out_of_range(\"directed shortest cycle vertex\");\n    }\n  \
    \  static U add(U a,long long w) {\n        return a == none ? none : static_cast<U>(w)\
    \ >= large-a ? large : a+static_cast<U>(w);\n    }\n    std::optional<MinimumDirectedCycle>\
    \ solve(int s,bool witness) const {\n        check(s);\n        if (in[s].empty())\
    \ return std::nullopt;\n        std::vector<U> dist(size_part[part[s]],none);\n\
    \        std::vector<Id> pred(witness ? dist.size() : 0);\n        using Item\
    \ = std::pair<U,int>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n        dist[local[s]] = 0; q.emplace(0,s);\n        while (!q.empty())\
    \ {\n            auto [d,u] = q.top(); q.pop();\n            if (d != dist[local[u]])\
    \ continue;\n            for (Id id : out[u]) {\n                const auto [_,v,w]\
    \ = arcs[id];\n                const U nd = add(d,w);\n                if (nd\
    \ < dist[local[v]]) {\n                    dist[local[v]] = nd;\n            \
    \        if (witness) pred[local[v]] = id;\n                    q.emplace(nd,v);\n\
    \                }\n            }\n        }\n        U best = none;\n       \
    \ Id last = arcs.size();\n        for (Id id : in[s]) {\n            const U candidate\
    \ = add(dist[local[arcs[id].from]],arcs[id].cost);\n            if (candidate\
    \ < best) { best = candidate; last = id; }\n        }\n        if (best == none)\
    \ return std::nullopt;\n        if (best == large) throw std::overflow_error(\"\
    minimum directed cycle cost overflow\");\n        MinimumDirectedCycle result{static_cast<long\
    \ long>(best),{}};\n        if (witness) {\n            result.edge_ids.push_back(last);\n\
    \            for (int v = arcs[last].from; v != s;) {\n                const Id\
    \ id = pred[local[v]];\n                result.edge_ids.push_back(id);\n     \
    \           v = arcs[id].from;\n            }\n            std::reverse(result.edge_ids.begin(),result.edge_ids.end());\n\
    \        }\n        return result;\n    }\n\npublic:\n    DirectedShortestCycles(int\
    \ n,std::span<const DirectedCycleArc> input)\n        : arcs(input.begin(),input.end())\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative directed shortest\
    \ cycle size\");\n        std::vector<std::vector<int>> graph(n);\n        out.resize(n);\
    \ in.resize(n); local.resize(n);\n        for (const auto [u,v,w] : input) {\n\
    \            check(u); check(v);\n            if (w < 0) throw std::invalid_argument(\"\
    negative directed cycle arc cost\");\n            graph[u].push_back(v);\n   \
    \     }\n        auto scc = scc_ids(graph);\n        part = std::move(scc.id);\n\
    \        size_part.resize(scc.count);\n        for (int v = 0; v < n; ++v) local[v]\
    \ = size_part[part[v]]++;\n        for (Id i = 0; i < arcs.size(); ++i) {\n  \
    \          const auto [u,v,w] = arcs[i];\n            if (part[u] == part[v])\
    \ { out[u].push_back(i); in[v].push_back(i); }\n        }\n    }\n    std::optional<MinimumDirectedCycle>\
    \ through(int v) const { return solve(v,true); }\n    std::vector<std::optional<long\
    \ long>> costs() const {\n        std::vector<std::optional<long long>> answer(out.size());\n\
    \        for (std::size_t v = 0; v < out.size(); ++v)\n            if (auto x\
    \ = solve(static_cast<int>(v),false)) answer[v] = x->cost;\n        return answer;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedShortestCycles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DirectedShortestCycles.hpp.html\n\
    #include \"StronglyConnectedComponents.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <functional>\n#include <limits>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct DirectedCycleArc { int from,to; long long cost;\
    \ };\nstruct MinimumDirectedCycle { long long cost; std::vector<std::size_t> edge_ids;\
    \ };\n\nclass DirectedShortestCycles {\n    using Id = std::size_t;\n    using\
    \ U = unsigned long long;\n    static constexpr U large = static_cast<U>(std::numeric_limits<long\
    \ long>::max())+1;\n    static constexpr U none = std::numeric_limits<U>::max();\n\
    \    std::vector<DirectedCycleArc> arcs;\n    std::vector<std::vector<Id>> out,\
    \ in;\n    std::vector<int> part, local, size_part;\n\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<std::size_t>(v) >= out.size())\n       \
    \     throw std::out_of_range(\"directed shortest cycle vertex\");\n    }\n  \
    \  static U add(U a,long long w) {\n        return a == none ? none : static_cast<U>(w)\
    \ >= large-a ? large : a+static_cast<U>(w);\n    }\n    std::optional<MinimumDirectedCycle>\
    \ solve(int s,bool witness) const {\n        check(s);\n        if (in[s].empty())\
    \ return std::nullopt;\n        std::vector<U> dist(size_part[part[s]],none);\n\
    \        std::vector<Id> pred(witness ? dist.size() : 0);\n        using Item\
    \ = std::pair<U,int>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n        dist[local[s]] = 0; q.emplace(0,s);\n        while (!q.empty())\
    \ {\n            auto [d,u] = q.top(); q.pop();\n            if (d != dist[local[u]])\
    \ continue;\n            for (Id id : out[u]) {\n                const auto [_,v,w]\
    \ = arcs[id];\n                const U nd = add(d,w);\n                if (nd\
    \ < dist[local[v]]) {\n                    dist[local[v]] = nd;\n            \
    \        if (witness) pred[local[v]] = id;\n                    q.emplace(nd,v);\n\
    \                }\n            }\n        }\n        U best = none;\n       \
    \ Id last = arcs.size();\n        for (Id id : in[s]) {\n            const U candidate\
    \ = add(dist[local[arcs[id].from]],arcs[id].cost);\n            if (candidate\
    \ < best) { best = candidate; last = id; }\n        }\n        if (best == none)\
    \ return std::nullopt;\n        if (best == large) throw std::overflow_error(\"\
    minimum directed cycle cost overflow\");\n        MinimumDirectedCycle result{static_cast<long\
    \ long>(best),{}};\n        if (witness) {\n            result.edge_ids.push_back(last);\n\
    \            for (int v = arcs[last].from; v != s;) {\n                const Id\
    \ id = pred[local[v]];\n                result.edge_ids.push_back(id);\n     \
    \           v = arcs[id].from;\n            }\n            std::reverse(result.edge_ids.begin(),result.edge_ids.end());\n\
    \        }\n        return result;\n    }\n\npublic:\n    DirectedShortestCycles(int\
    \ n,std::span<const DirectedCycleArc> input)\n        : arcs(input.begin(),input.end())\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative directed shortest\
    \ cycle size\");\n        std::vector<std::vector<int>> graph(n);\n        out.resize(n);\
    \ in.resize(n); local.resize(n);\n        for (const auto [u,v,w] : input) {\n\
    \            check(u); check(v);\n            if (w < 0) throw std::invalid_argument(\"\
    negative directed cycle arc cost\");\n            graph[u].push_back(v);\n   \
    \     }\n        auto scc = scc_ids(graph);\n        part = std::move(scc.id);\n\
    \        size_part.resize(scc.count);\n        for (int v = 0; v < n; ++v) local[v]\
    \ = size_part[part[v]]++;\n        for (Id i = 0; i < arcs.size(); ++i) {\n  \
    \          const auto [u,v,w] = arcs[i];\n            if (part[u] == part[v])\
    \ { out[u].push_back(i); in[v].push_back(i); }\n        }\n    }\n    std::optional<MinimumDirectedCycle>\
    \ through(int v) const { return solve(v,true); }\n    std::vector<std::optional<long\
    \ long>> costs() const {\n        std::vector<std::optional<long long>> answer(out.size());\n\
    \        for (std::size_t v = 0; v < out.size(); ++v)\n            if (auto x\
    \ = solve(static_cast<int>(v),false)) answer[v] = x->cost;\n        return answer;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: daily/graph/DirectedShortestCycles.hpp
  requiredBy:
  - tests/daily_directed_shortest_cycles.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DirectedShortestCycles.hpp
layout: document
title: "\u9802\u70B9\u3054\u3068\u306E\u6709\u5411\u6700\u77ED\u9589\u8DEF (DirectedShortestCycles)"
---

非負重み付き有向グラフが与えられる。各頂点から一本以上の辺を通って同じ頂点に戻る経路の最小費用を求める。

## 問題例

各町から出発し、一方通行の辺を使って元の町に戻る最短の経路を求める。自己ループ一本でもよい。[ABC191 E](https://atcoder.jp/contests/abc191/tasks/abc191_e) の形式。

## API

- `DirectedShortestCycles(n,arcs)`: 非負費用の有向辺 `DirectedCycleArc{from,to,cost}` から構築する。自己ループと多重辺を入力できる。
- `through(v)`: 最小費用と閉路をたどる入力順の辺 ID 列を返す。閉路がなければ `nullopt`。始点を除いて同じ頂点を二度通らない。
- `costs()`: 各頂点を通る最小閉路の費用を頂点順に返す。閉路のない頂点の費用は `nullopt`。閉路が存在して最小費用が `long long` に収まらない場合は、`through`・`costs` とも `std::overflow_error`。

## 計算量

構築 $O(N+M)$、一頂点 $O((N_C+M_C)\log(M_C+2))$、全頂点 $O(N+\sum_C N_C(N_C+M_C)\log(M_C+2))$、領域 $O(N+M)$。
$N,M$ はグラフ全体、$N_C,M_C$ は頂点が属する強連結成分内の頂点数・辺数です。 C++20、AVX2 不要です。

同じ強連結成分内に自分へ入る辺がなければ、`through` は定数時間で `nullopt`。強連結成分の外へ出ると元の頂点には戻れない。成分内だけで Dijkstra 法を実行し、始点へ入る最後の辺を選ぶ。

```cpp
#include "daily/graph/DirectedShortestCycles.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<DirectedCycleArc> arcs{ {0,1,2}, {1,0,3}, {1,1,1}, {2,0,2} };
        const DirectedShortestCycles x(3,arcs);
        assert(x.through(0)->cost == 5 && x.through(1)->cost == 1 && !x.through(2));
}
```
