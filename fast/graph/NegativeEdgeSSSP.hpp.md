---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/negative_edge_sssp.cpp
    title: tests/negative_edge_sssp.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/NegativeEdgeSSSP.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/NegativeEdgeSSSP.hpp
  bundledCode: "#line 2 \"fast/graph/NegativeEdgeSSSP.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/NegativeEdgeSSSP.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::negative_sssp {\n\
    using Weight = __int128_t;\nstruct Edge { int from, to; long long weight; };\n\
    enum class State { unreachable, finite, minus_infinity };\nstruct Result {\n \
    \   int source, cover_size;\n    std::vector<State> state;\n    std::vector<Weight>\
    \ distance;\n    std::vector<int> parent, parent_edge;\n    std::optional<std::vector<int>>\
    \ path(int t) const {\n        if (t < 0 || std::size_t(t) >= state.size()) throw\
    \ std::out_of_range(\"invalid target\");\n        if (state[t] != State::finite)\
    \ return std::nullopt;\n        std::vector<int> ids;\n        for (; t != source;\
    \ t = parent[t]) ids.push_back(parent_edge[t]);\n        std::reverse(ids.begin(),ids.end());\n\
    \        return ids;\n    }\n};\n\n// Select a minimum number of tail and head\
    \ copies covering all negative arcs.\n// A tail event occurs before its assigned\
    \ negative arc, a head event after.\n// Between consecutive events all remaining\
    \ arcs are nonnegative.\ninline Result solve(int n, const std::vector<Edge>& edges,\
    \ int source, int cover_limit = 64) {\n    using V = std::vector<int>;\n    using\
    \ D = std::vector<Weight>;\n    constexpr Weight inf = Weight(1) << 126;\n   \
    \ if (n < 0 || cover_limit < 0) throw std::invalid_argument(\"negative dimensions\"\
    );\n    if (source < 0 || source >= n) throw std::out_of_range(\"invalid source\"\
    );\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n   \
    \     throw std::length_error(\"too many edges\");\n    std::vector<V> adj(n);\n\
    \    for (int i = 0; i < int(edges.size()); ++i) {\n        const auto& e = edges[i];\n\
    \        if (e.from < 0 || e.from >= n || e.to < 0 || e.to >= n)\n           \
    \ throw std::out_of_range(\"invalid edge\");\n        adj[e.from].push_back(i);\n\
    \    }\n\n    // Augment a bipartite matching by BFS; the last failed search gives\
    \ a cover.\n    V left(n,-1), right(n,-1), prev(n), queue;\n    std::vector<unsigned\
    \ char> seen(n);\n    int k = 0;\n    for (;;) {\n        std::fill(prev.begin(),prev.end(),-1);\n\
    \        std::fill(seen.begin(),seen.end(),0);\n        queue.clear();\n     \
    \   for (int i = 0; i < n; ++i) if (left[i] < 0) {\n            seen[i] = 1;\n\
    \            queue.push_back(i);\n        }\n        int last = -1;\n        for\
    \ (std::size_t j = 0; j < queue.size() && last < 0; ++j) {\n            const\
    \ int u = queue[j];\n            for (int id : adj[u]) {\n                const\
    \ auto& e = edges[id];\n                const int v = e.to;\n                if\
    \ (e.weight >= 0 || prev[v] >= 0) continue;\n                prev[v] = u;\n  \
    \              if (right[v] < 0) { last = v; break; }\n                seen[right[v]]\
    \ = 1;\n                queue.push_back(right[v]);\n            }\n        }\n\
    \        if (last < 0) break;\n        if (++k > cover_limit) throw std::length_error(\"\
    negative endpoint cover too large\");\n        while (last >= 0) {\n         \
    \   const int u = prev[last], old = left[u];\n            left[u] = last;\n  \
    \          right[last] = u;\n            last = old;\n        }\n    }\n\n   \
    \ V vertex;\n    for (int i = 0; i < n; ++i) {\n        left[i] = right[i] = -1;\n\
    \        if (!seen[i]) {\n            left[i] = int(vertex.size());\n        \
    \    vertex.push_back(i);\n        }\n    }\n    const int tails = int(vertex.size());\n\
    \    for (int i = 0; i < n; ++i) if (prev[i] >= 0) {\n        right[i] = int(vertex.size());\n\
    \        vertex.push_back(i);\n    }\n    std::vector<V> assigned(k);\n    for\
    \ (int id = 0; id < int(edges.size()); ++id) {\n        const auto& e = edges[id];\n\
    \        if (e.weight < 0) assigned[left[e.from] >= 0 ? left[e.from] : right[e.to]].push_back(id);\n\
    \    }\n\n    auto seed = [&](D& d, int h, Weight start) {\n        if (h >= tails)\
    \ d[vertex[h]] = std::min(d[vertex[h]],start);\n        else for (int id : assigned[h])\
    \ {\n            const auto& e = edges[id];\n            d[e.to] = std::min(d[e.to],start+e.weight);\n\
    \        }\n    };\n    auto dijkstra = [&](D& d) {\n        using Key = std::pair<Weight,int>;\n\
    \        std::priority_queue<Key,std::vector<Key>,std::greater<Key>> heap;\n \
    \       for (int i = 0; i < n; ++i) if (d[i] != inf) heap.emplace(d[i],i);\n \
    \       while (!heap.empty()) {\n            auto [du,u] = heap.top();\n     \
    \       heap.pop();\n            if (du != d[u]) continue;\n            for (int\
    \ id : adj[u]) {\n                const auto& e = edges[id];\n               \
    \ if (e.weight >= 0 && d[e.to] > du+e.weight) {\n                    d[e.to] =\
    \ du+e.weight;\n                    heap.emplace(d[e.to],e.to);\n            \
    \    }\n            }\n        }\n    };\n    auto finish = [&](const D& d) {\n\
    \        D row(k,inf);\n        for (int h = 0; h < tails; ++h) row[h] = d[vertex[h]];\n\
    \        for (int h = tails; h < k; ++h) for (int id : assigned[h]) {\n      \
    \      const auto& e = edges[id];\n            if (d[e.from] != inf) row[h] =\
    \ std::min(row[h],d[e.from]+e.weight);\n        }\n        return row;\n    };\n\
    \n    D d(n,inf);\n    d[source] = 0;\n    std::vector<unsigned char> bad(n);\n\
    \    // On easy edge orders, a few ordinary relaxations are much cheaper\n   \
    \ // than one Dijkstra per event. An unchanged pass certifies optimality.\n  \
    \  bool settled = false;\n    for (int round = 0; round < 16; ++round) {\n   \
    \     bool changed = false;\n        for (auto [u,v,w] : edges) if (d[u] != inf\
    \ && d[u]+w < d[v]) {\n            d[v] = d[u]+w;\n            changed = true;\n\
    \        }\n        if (!changed) { settled = true; break; }\n    }\n    if (!settled)\
    \ {\n        std::fill(d.begin(),d.end(),inf);\n        d[source] = 0;\n     \
    \   dijkstra(d);\n        D best = finish(d);\n        std::vector<D> leg;\n \
    \       D temp(n,inf);\n        for (int i = 0; i < k; ++i) {\n            std::fill(temp.begin(),temp.end(),inf);\n\
    \            seed(temp,i,0);\n            dijkstra(temp);\n            leg.push_back(finish(temp));\n\
    \        }\n        // Synchronous passes bound every represented walk by (k+1)(n+1)\n\
    \        // original edges, even if a reachable negative cycle exists.\n     \
    \   queue.clear();\n        for (int pass = 0; pass < k; ++pass) {\n         \
    \   D next = best;\n            for (int i = 0; i < k; ++i) if (best[i] != inf)\n\
    \                for (int j = 0; j < k; ++j) if (leg[i][j] != inf)\n         \
    \           next[j] = std::min(next[j],best[i]+leg[i][j]);\n            if (next\
    \ == best) break;\n            if (pass == k-1) {\n                for (int i\
    \ = 0; i < k; ++i) if (next[i] < best[i] && !bad[vertex[i]]) {\n             \
    \       bad[vertex[i]] = 1;\n                    queue.push_back(vertex[i]);\n\
    \                }\n            } else best.swap(next);\n        }\n        for\
    \ (std::size_t i = 0; i < queue.size(); ++i)\n            for (int id : adj[queue[i]])\
    \ {\n                const int v = edges[id].to;\n                if (!bad[v])\
    \ { bad[v] = 1; queue.push_back(v); }\n            }\n\n        if (k) {\n   \
    \         std::fill(d.begin(),d.end(),inf);\n            d[source] = 0;\n    \
    \        for (int i = 0; i < k; ++i)\n                if (best[i] != inf && !bad[vertex[i]])\
    \ seed(d,i,best[i]);\n            dijkstra(d);\n        }\n    }\n    Result out{source,k,std::vector<State>(n),std::move(d),V(n,-1),V(n,-1)};\n\
    \    for (int i = 0; i < n; ++i) {\n        out.state[i] = bad[i] ? State::minus_infinity\
    \ :\n            out.distance[i] == inf ? State::unreachable : State::finite;\n\
    \        if (out.state[i] != State::finite) out.distance[i] = 0;\n    }\n    //\
    \ Select an acyclic predecessor tree in the tight-edge subgraph.\n    queue.clear();\n\
    \    if (!bad[source]) queue.push_back(source);\n    for (std::size_t j = 0; j\
    \ < queue.size(); ++j) {\n        const int u = queue[j];\n        for (int id\
    \ : adj[u]) {\n            const auto& e = edges[id];\n            const int v\
    \ = e.to;\n            if (v != source && out.state[v] == State::finite && out.parent[v]\
    \ < 0 &&\n                out.distance[u]+e.weight == out.distance[v]) {\n   \
    \             out.parent[v] = u;\n                out.parent_edge[v] = id;\n \
    \               queue.push_back(v);\n            }\n        }\n    }\n    return\
    \ out;\n}\n} // namespace eez::fast::negative_sssp\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/NegativeEdgeSSSP.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/NegativeEdgeSSSP.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::fast::negative_sssp {\n\
    using Weight = __int128_t;\nstruct Edge { int from, to; long long weight; };\n\
    enum class State { unreachable, finite, minus_infinity };\nstruct Result {\n \
    \   int source, cover_size;\n    std::vector<State> state;\n    std::vector<Weight>\
    \ distance;\n    std::vector<int> parent, parent_edge;\n    std::optional<std::vector<int>>\
    \ path(int t) const {\n        if (t < 0 || std::size_t(t) >= state.size()) throw\
    \ std::out_of_range(\"invalid target\");\n        if (state[t] != State::finite)\
    \ return std::nullopt;\n        std::vector<int> ids;\n        for (; t != source;\
    \ t = parent[t]) ids.push_back(parent_edge[t]);\n        std::reverse(ids.begin(),ids.end());\n\
    \        return ids;\n    }\n};\n\n// Select a minimum number of tail and head\
    \ copies covering all negative arcs.\n// A tail event occurs before its assigned\
    \ negative arc, a head event after.\n// Between consecutive events all remaining\
    \ arcs are nonnegative.\ninline Result solve(int n, const std::vector<Edge>& edges,\
    \ int source, int cover_limit = 64) {\n    using V = std::vector<int>;\n    using\
    \ D = std::vector<Weight>;\n    constexpr Weight inf = Weight(1) << 126;\n   \
    \ if (n < 0 || cover_limit < 0) throw std::invalid_argument(\"negative dimensions\"\
    );\n    if (source < 0 || source >= n) throw std::out_of_range(\"invalid source\"\
    );\n    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n   \
    \     throw std::length_error(\"too many edges\");\n    std::vector<V> adj(n);\n\
    \    for (int i = 0; i < int(edges.size()); ++i) {\n        const auto& e = edges[i];\n\
    \        if (e.from < 0 || e.from >= n || e.to < 0 || e.to >= n)\n           \
    \ throw std::out_of_range(\"invalid edge\");\n        adj[e.from].push_back(i);\n\
    \    }\n\n    // Augment a bipartite matching by BFS; the last failed search gives\
    \ a cover.\n    V left(n,-1), right(n,-1), prev(n), queue;\n    std::vector<unsigned\
    \ char> seen(n);\n    int k = 0;\n    for (;;) {\n        std::fill(prev.begin(),prev.end(),-1);\n\
    \        std::fill(seen.begin(),seen.end(),0);\n        queue.clear();\n     \
    \   for (int i = 0; i < n; ++i) if (left[i] < 0) {\n            seen[i] = 1;\n\
    \            queue.push_back(i);\n        }\n        int last = -1;\n        for\
    \ (std::size_t j = 0; j < queue.size() && last < 0; ++j) {\n            const\
    \ int u = queue[j];\n            for (int id : adj[u]) {\n                const\
    \ auto& e = edges[id];\n                const int v = e.to;\n                if\
    \ (e.weight >= 0 || prev[v] >= 0) continue;\n                prev[v] = u;\n  \
    \              if (right[v] < 0) { last = v; break; }\n                seen[right[v]]\
    \ = 1;\n                queue.push_back(right[v]);\n            }\n        }\n\
    \        if (last < 0) break;\n        if (++k > cover_limit) throw std::length_error(\"\
    negative endpoint cover too large\");\n        while (last >= 0) {\n         \
    \   const int u = prev[last], old = left[u];\n            left[u] = last;\n  \
    \          right[last] = u;\n            last = old;\n        }\n    }\n\n   \
    \ V vertex;\n    for (int i = 0; i < n; ++i) {\n        left[i] = right[i] = -1;\n\
    \        if (!seen[i]) {\n            left[i] = int(vertex.size());\n        \
    \    vertex.push_back(i);\n        }\n    }\n    const int tails = int(vertex.size());\n\
    \    for (int i = 0; i < n; ++i) if (prev[i] >= 0) {\n        right[i] = int(vertex.size());\n\
    \        vertex.push_back(i);\n    }\n    std::vector<V> assigned(k);\n    for\
    \ (int id = 0; id < int(edges.size()); ++id) {\n        const auto& e = edges[id];\n\
    \        if (e.weight < 0) assigned[left[e.from] >= 0 ? left[e.from] : right[e.to]].push_back(id);\n\
    \    }\n\n    auto seed = [&](D& d, int h, Weight start) {\n        if (h >= tails)\
    \ d[vertex[h]] = std::min(d[vertex[h]],start);\n        else for (int id : assigned[h])\
    \ {\n            const auto& e = edges[id];\n            d[e.to] = std::min(d[e.to],start+e.weight);\n\
    \        }\n    };\n    auto dijkstra = [&](D& d) {\n        using Key = std::pair<Weight,int>;\n\
    \        std::priority_queue<Key,std::vector<Key>,std::greater<Key>> heap;\n \
    \       for (int i = 0; i < n; ++i) if (d[i] != inf) heap.emplace(d[i],i);\n \
    \       while (!heap.empty()) {\n            auto [du,u] = heap.top();\n     \
    \       heap.pop();\n            if (du != d[u]) continue;\n            for (int\
    \ id : adj[u]) {\n                const auto& e = edges[id];\n               \
    \ if (e.weight >= 0 && d[e.to] > du+e.weight) {\n                    d[e.to] =\
    \ du+e.weight;\n                    heap.emplace(d[e.to],e.to);\n            \
    \    }\n            }\n        }\n    };\n    auto finish = [&](const D& d) {\n\
    \        D row(k,inf);\n        for (int h = 0; h < tails; ++h) row[h] = d[vertex[h]];\n\
    \        for (int h = tails; h < k; ++h) for (int id : assigned[h]) {\n      \
    \      const auto& e = edges[id];\n            if (d[e.from] != inf) row[h] =\
    \ std::min(row[h],d[e.from]+e.weight);\n        }\n        return row;\n    };\n\
    \n    D d(n,inf);\n    d[source] = 0;\n    std::vector<unsigned char> bad(n);\n\
    \    // On easy edge orders, a few ordinary relaxations are much cheaper\n   \
    \ // than one Dijkstra per event. An unchanged pass certifies optimality.\n  \
    \  bool settled = false;\n    for (int round = 0; round < 16; ++round) {\n   \
    \     bool changed = false;\n        for (auto [u,v,w] : edges) if (d[u] != inf\
    \ && d[u]+w < d[v]) {\n            d[v] = d[u]+w;\n            changed = true;\n\
    \        }\n        if (!changed) { settled = true; break; }\n    }\n    if (!settled)\
    \ {\n        std::fill(d.begin(),d.end(),inf);\n        d[source] = 0;\n     \
    \   dijkstra(d);\n        D best = finish(d);\n        std::vector<D> leg;\n \
    \       D temp(n,inf);\n        for (int i = 0; i < k; ++i) {\n            std::fill(temp.begin(),temp.end(),inf);\n\
    \            seed(temp,i,0);\n            dijkstra(temp);\n            leg.push_back(finish(temp));\n\
    \        }\n        // Synchronous passes bound every represented walk by (k+1)(n+1)\n\
    \        // original edges, even if a reachable negative cycle exists.\n     \
    \   queue.clear();\n        for (int pass = 0; pass < k; ++pass) {\n         \
    \   D next = best;\n            for (int i = 0; i < k; ++i) if (best[i] != inf)\n\
    \                for (int j = 0; j < k; ++j) if (leg[i][j] != inf)\n         \
    \           next[j] = std::min(next[j],best[i]+leg[i][j]);\n            if (next\
    \ == best) break;\n            if (pass == k-1) {\n                for (int i\
    \ = 0; i < k; ++i) if (next[i] < best[i] && !bad[vertex[i]]) {\n             \
    \       bad[vertex[i]] = 1;\n                    queue.push_back(vertex[i]);\n\
    \                }\n            } else best.swap(next);\n        }\n        for\
    \ (std::size_t i = 0; i < queue.size(); ++i)\n            for (int id : adj[queue[i]])\
    \ {\n                const int v = edges[id].to;\n                if (!bad[v])\
    \ { bad[v] = 1; queue.push_back(v); }\n            }\n\n        if (k) {\n   \
    \         std::fill(d.begin(),d.end(),inf);\n            d[source] = 0;\n    \
    \        for (int i = 0; i < k; ++i)\n                if (best[i] != inf && !bad[vertex[i]])\
    \ seed(d,i,best[i]);\n            dijkstra(d);\n        }\n    }\n    Result out{source,k,std::vector<State>(n),std::move(d),V(n,-1),V(n,-1)};\n\
    \    for (int i = 0; i < n; ++i) {\n        out.state[i] = bad[i] ? State::minus_infinity\
    \ :\n            out.distance[i] == inf ? State::unreachable : State::finite;\n\
    \        if (out.state[i] != State::finite) out.distance[i] = 0;\n    }\n    //\
    \ Select an acyclic predecessor tree in the tight-edge subgraph.\n    queue.clear();\n\
    \    if (!bad[source]) queue.push_back(source);\n    for (std::size_t j = 0; j\
    \ < queue.size(); ++j) {\n        const int u = queue[j];\n        for (int id\
    \ : adj[u]) {\n            const auto& e = edges[id];\n            const int v\
    \ = e.to;\n            if (v != source && out.state[v] == State::finite && out.parent[v]\
    \ < 0 &&\n                out.distance[u]+e.weight == out.distance[v]) {\n   \
    \             out.parent[v] = u;\n                out.parent_edge[v] = id;\n \
    \               queue.push_back(v);\n            }\n        }\n    }\n    return\
    \ out;\n}\n} // namespace eez::fast::negative_sssp\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/NegativeEdgeSSSP.hpp
  requiredBy:
  - tests/negative_edge_sssp.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/graph/NegativeEdgeSSSP.hpp
layout: document
title: "\u8CA0\u8FBA\u306E\u7AEF\u70B9\u88AB\u8986\u304C\u5C0F\u3055\u3044\u5358\u4E00\
  \u59CB\u70B9\u6700\u77ED\u8DEF"
---

負辺を含む有向グラフの単一始点最短路です。負辺の始点コピーと終点コピーで作る
二部グラフの最小頂点被覆が小さい場合を対象にします。負閉路から到達できる頂点も
区別し、有限距離なら実際の経路を復元できます。

## API

ヘッダー: `fast/graph/NegativeEdgeSSSP.hpp`。名前空間: `eez::fast::negative_sssp`。

- `solve(n, edges, source, cover_limit = 64) -> Result`:
  頂点は `[0,n)`、`edges` は `std::vector<Edge>` です。
  `Edge{from, to, weight}` の重みは符号付き `long long` で、
  `LLONG_MIN`、`LLONG_MAX`、並行辺、自己ループも扱えます。
- `result.state[v]`:
  `State::unreachable`（到達不能）、`State::finite`（有限）、
  `State::minus_infinity`（到達可能な負閉路を経由して任意に小さくできる）のいずれかです。
  始点から到達できない負閉路は結果に影響しません。
- `result.distance[v]`:
  有限頂点の最短距離を `Weight = __int128_t` で格納します。
  有限でない頂点のこの欄は 0 なので、必ず `state` と併せて見てください。
- `result.path(v) -> std::optional<std::vector<int>>`:
  有限な最短路を元の辺の 0 始まり ID を通過順で返します。
  始点自身が有限なら空経路、有限でない場合は `nullopt` です。
  `parent` と `parent_edge` からも復元できます。親がない場合は `-1` です。
- `result.cover_size`: 負辺の端点コピーの正確な最小被覆サイズです。

`n, edges.size() <= INT_MAX`、`cover_limit >= 0` が必要です。
負の頂点数・上限は `std::invalid_argument`、
範囲外の始点・辺端点・復元先は `std::out_of_range` です。
辺数が表現範囲を超える、または被覆サイズが `cover_limit` を超えることが
確定した時点で `std::length_error` を送出します。
既定値 64 は計算量を抑えるための上限で、64 以下なら常に高速という意味ではありません。
算術には GCC / Clang の符号付き 128 bit 整数拡張を使います。

## 使用例

```cpp
#include "fast/graph/NegativeEdgeSSSP.hpp"
#include <cassert>

int main() {
    using namespace eez::fast::negative_sssp;
    const std::vector<Edge> edges = { {0, 1, 4}, {1, 2, -5}, {0, 2, 3},
                                     {2, 3, 7}, {4, 4, -1}, {4, 5, 0} };
    const auto s = solve(6, edges, 0);
    assert(s.state[3] == State::finite && s.distance[3] == 6);
    assert(s.path(3) == std::vector<int>({0, 1, 3}));
    assert(s.state[4] == State::unreachable); // ここにある負閉路には届かない
}
```

## 仕組みと計算量

負辺 u→v ごとに、左側の u コピーと右側の v コピーを結びます。
最大マッチングからサイズ k の最小頂点被覆を求め、各負辺を被覆の片側に割り当てます。
左側の事象は担当負辺を**通る直前**、右側の事象は担当負辺を**通った直後**とします。
事象間の区間では、両端で必要な担当負辺だけを使い、その間は非負辺しか使わないので、
Dijkstra 法で転送距離を計算できます。同じ頂点の左右コピーは別の事象です。

まず、元の辺順で通常の Bellman–Ford を最大 16 周します。
値が変わらない周があれば有限距離が確定し、重い事象間計算を省きます。
収束しなければ初期値を破棄し、まず始点から非負辺で到達できる距離を求めます。
左側の事象の初期値はその頂点への距離、右側の事象は到達後に担当負辺を 1 本
通る最小費用です。事象からの探索は左側なら担当負辺の終点と重みを初期値とし、
右側ならその頂点を距離 0 で開始します。k = 0 なら始点からの非負辺の探索だけで終了します。
k > 0 では、圧縮したグラフで同期型 Bellman–Ford を
`k−1` 周した後、もう 1 周で到達可能な負閉路による改善を検出します。
改善が出た事象からは、負辺・非負辺の区別なく元の有向辺で到達する全頂点が
`minus_infinity` です。残りの事象距離を始点として最後に非負辺で広げます。
有限最短路の復元は等号を満たす辺だけで BFS し、費用 0 の閉路でも親が循環しないようにします。

初期の走査が表す歩道は高々 `16m` 辺です。各事象間の経路は高々 `n+1` 辺で、
同期更新は高々 k+1 個の事象区間を連結し、最後に高々 n+1 辺を足します。
`k <= n` と入力上限から、符号付き 64 bit 重みを足した絶対値は `2^126` 未満です。

m を辺数とすると、時間は `O((k+1)(m+n) log(m+n) + k³)`、
領域は `O(n+m+k²)` です。最小被覆の探索・負閉路の伝播・経路復元用 BFS を含みます。

## ローカル計測

Linux、GCC C++20 `-O3 -mno-avx -mno-avx2`、3 回の中央値です。

| グラフ | k | 実装の時間 | 比較 |
| --- | ---: | ---: | --- |
| 8,000 頂点の鎖、辺順が進行の逆 | 1 | 約 0.93 ms | 素朴な Bellman–Ford 約 0.103 秒 |
| 20 万頂点・42 万辺、早く収束する無作為ケース | 2 / 8 | 約 0.17 / 0.18 秒 | 素朴法 約 0.019 / 0.026 秒 |
| 20 万頂点・419,999 辺、逆順の最短経路を含むケース | 2 / 8 | 約 0.19 / 0.36 秒 | ピーク RSS 約 36 MiB |

辺順ですぐ収束する入力では、前処理の被覆探索がない素朴法の方が速い場合があります。
最後のケースでは解析的に埋め込んだ経路の全距離と復元長を照合しました。
幅広い負辺の構造に対する高速化を保証するものではありません。
