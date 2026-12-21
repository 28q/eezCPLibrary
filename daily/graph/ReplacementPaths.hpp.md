---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/replacement_paths.cpp
    title: tests/replacement_paths.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/ReplacementPaths.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ReplacementPaths.hpp
  bundledCode: "#line 2 \"daily/graph/ReplacementPaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ReplacementPaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Fixed endpoints, positive-weight undirected multigraph.\n\
    // -1 denotes no path. Sum of input weights must fit in long long.\nclass ReplacementPaths\
    \ {\npublic:\n    using Weight = long long;\n    struct Edge { int u, v; Weight\
    \ weight; };\nprivate:\n    using D = unsigned long long;\n    static constexpr\
    \ D inf = D(std::numeric_limits<Weight>::max()) + 1;\n    static D plus(D a, D\
    \ b) { return a == inf || b == inf ? inf : std::min(inf, a + b); }\n    static\
    \ Weight out(D d) { return d == inf ? -1 : Weight(d); }\n    struct Search {\n\
    \        std::vector<D> dist;\n        std::vector<int> parent, order;\n    };\n\
    \    std::vector<Edge> edges;\n    std::vector<D> ds, dt, deleted;\n    std::vector<int>\
    \ path_index;\n    D original = inf;\n\npublic:\n    ReplacementPaths(int n, std::vector<Edge>\
    \ input, int s, int t)\n        : edges(std::move(input)), path_index(edges.size(),\
    \ -1) {\n        if (s < 0 || s >= n || t < 0 || t >= n)\n            throw std::invalid_argument(\"\
    invalid endpoint\");\n        if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many edges\");\n        std::vector<std::vector<std::pair<int,int>>>\
    \ adj(n);\n        D sum = 0;\n        for (int i = 0; i < int(edges.size());\
    \ ++i) {\n            auto [u, v, w] = edges[i];\n            if (u < 0 || u >=\
    \ n || v < 0 || v >= n || w <= 0)\n                throw std::invalid_argument(\"\
    invalid edge\");\n            sum = plus(sum, D(w));\n            if (sum == inf)\
    \ throw std::overflow_error(\"edge weight sum\");\n            adj[u].emplace_back(v,\
    \ i);\n            adj[v].emplace_back(u, i);\n        }\n        auto search\
    \ = [&](int root) {\n            Search a{std::vector<D>(n, inf), std::vector<int>(n,\
    \ -1), {}};\n            using Item = std::pair<D,int>;\n            std::priority_queue<Item,\
    \ std::vector<Item>, std::greater<Item>> q;\n            a.dist[root] = 0;\n \
    \           q.emplace(0, root);\n            while (!q.empty()) {\n          \
    \      auto [d, v] = q.top();\n                q.pop();\n                if (d\
    \ != a.dist[v]) continue;\n                a.order.push_back(v);\n           \
    \     for (auto [u, id] : adj[v]) {\n                    D x = plus(d, D(edges[id].weight));\n\
    \                    if (x >= a.dist[u]) continue;\n                    a.dist[u]\
    \ = x;\n                    a.parent[u] = id;\n                    q.emplace(x,\
    \ u);\n                }\n            }\n            return a;\n        };\n \
    \       auto a = search(s), b = search(t);\n        ds = std::move(a.dist);\n\
    \        dt = std::move(b.dist);\n        original = ds[t];\n        deleted.assign(edges.size(),\
    \ original);\n        if (s == t || original == inf) return;\n        auto other\
    \ = [&](int id, int u) {\n            return edges[id].u == u ? edges[id].v :\
    \ edges[id].u;\n        };\n        std::vector<int> path;\n        for (int v\
    \ = t; v != s;) {\n            path.push_back(v);\n            int id = a.parent[v],\
    \ u = other(id, v);\n            b.parent[u] = id; // force exactly the same shortest\
    \ path in both trees\n            v = u;\n        }\n        path.push_back(s);\n\
    \        std::reverse(path.begin(), path.end());\n        const int k = int(path.size())\
    \ - 1;\n        std::vector<int> first(n, -1), last(n, -1);\n        for (int\
    \ i = 0; i <= k; ++i) {\n            first[path[i]] = last[path[i]] = i;\n   \
    \         if (i > 0) path_index[a.parent[path[i]]] = i-1;\n        }\n       \
    \ for (int v : a.order)\n            if (last[v] == -1) last[v] = last[other(a.parent[v],\
    \ v)];\n        for (int v : b.order)\n            if (first[v] == -1) first[v]\
    \ = first[other(b.parent[v], v)];\n\n        // Range chmin with point queries\
    \ after all offers.\n        std::size_t width = 1;\n        while (width < std::size_t(k))\
    \ width *= 2;\n        std::vector<D> best(2 * width, inf);\n        auto offer\
    \ = [&](int u, int v, Weight w) {\n            if (last[u] < 0 || first[v] <=\
    \ last[u]) return;\n            std::size_t l = last[u], r = first[v];\n     \
    \       D d = plus(plus(ds[u], D(w)), dt[v]);\n            for (l += width, r\
    \ += width; l < r; l /= 2, r /= 2) {\n                if (l % 2) { best[l] = std::min(best[l],\
    \ d); ++l; }\n                if (r % 2) { --r; best[r] = std::min(best[r], d);\
    \ }\n            }\n        };\n        for (int id = 0; id < int(edges.size());\
    \ ++id) if (path_index[id] < 0) {\n            auto [u, v, w] = edges[id];\n \
    \           offer(u, v, w);\n            offer(v, u, w);\n        }\n        for\
    \ (std::size_t i = 2; i < 2 * width; ++i)\n            best[i] = std::min(best[i],\
    \ best[i/2]);\n        for (int i = 1; i <= k; ++i)\n            deleted[a.parent[path[i]]]\
    \ = best[width+i-1];\n    }\n\n    Weight distance() const { return out(original);\
    \ }\n    Weight without(int id) const { return out(deleted.at(id)); }\n\n    //\
    \ Independent modification of one edge. Throws if the finite optimum\n    // after\
    \ modification does not fit in long long.\n    Weight reweighted(int id, Weight\
    \ w) const {\n        if (w < 0) throw std::invalid_argument(\"negative new edge\
    \ weight\");\n        auto [u, v, old] = edges.at(id);\n        if (original ==\
    \ inf) return -1;\n        if (w >= old) {\n            if (path_index[id] < 0)\
    \ return out(original);\n            D d = std::min(deleted[id], plus(original\
    \ - D(old), D(w)));\n            if (d == inf && deleted[id] == inf)\n       \
    \         throw std::overflow_error(\"reweighted distance\");\n            return\
    \ out(d);\n        }\n        return out(std::min({original, plus(plus(ds[u],\
    \ D(w)), dt[v]),\n            plus(plus(ds[v], D(w)), dt[u])}));\n    }\n};\n\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ReplacementPaths.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/ReplacementPaths.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Fixed endpoints, positive-weight undirected multigraph.\n\
    // -1 denotes no path. Sum of input weights must fit in long long.\nclass ReplacementPaths\
    \ {\npublic:\n    using Weight = long long;\n    struct Edge { int u, v; Weight\
    \ weight; };\nprivate:\n    using D = unsigned long long;\n    static constexpr\
    \ D inf = D(std::numeric_limits<Weight>::max()) + 1;\n    static D plus(D a, D\
    \ b) { return a == inf || b == inf ? inf : std::min(inf, a + b); }\n    static\
    \ Weight out(D d) { return d == inf ? -1 : Weight(d); }\n    struct Search {\n\
    \        std::vector<D> dist;\n        std::vector<int> parent, order;\n    };\n\
    \    std::vector<Edge> edges;\n    std::vector<D> ds, dt, deleted;\n    std::vector<int>\
    \ path_index;\n    D original = inf;\n\npublic:\n    ReplacementPaths(int n, std::vector<Edge>\
    \ input, int s, int t)\n        : edges(std::move(input)), path_index(edges.size(),\
    \ -1) {\n        if (s < 0 || s >= n || t < 0 || t >= n)\n            throw std::invalid_argument(\"\
    invalid endpoint\");\n        if (edges.size() > std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many edges\");\n        std::vector<std::vector<std::pair<int,int>>>\
    \ adj(n);\n        D sum = 0;\n        for (int i = 0; i < int(edges.size());\
    \ ++i) {\n            auto [u, v, w] = edges[i];\n            if (u < 0 || u >=\
    \ n || v < 0 || v >= n || w <= 0)\n                throw std::invalid_argument(\"\
    invalid edge\");\n            sum = plus(sum, D(w));\n            if (sum == inf)\
    \ throw std::overflow_error(\"edge weight sum\");\n            adj[u].emplace_back(v,\
    \ i);\n            adj[v].emplace_back(u, i);\n        }\n        auto search\
    \ = [&](int root) {\n            Search a{std::vector<D>(n, inf), std::vector<int>(n,\
    \ -1), {}};\n            using Item = std::pair<D,int>;\n            std::priority_queue<Item,\
    \ std::vector<Item>, std::greater<Item>> q;\n            a.dist[root] = 0;\n \
    \           q.emplace(0, root);\n            while (!q.empty()) {\n          \
    \      auto [d, v] = q.top();\n                q.pop();\n                if (d\
    \ != a.dist[v]) continue;\n                a.order.push_back(v);\n           \
    \     for (auto [u, id] : adj[v]) {\n                    D x = plus(d, D(edges[id].weight));\n\
    \                    if (x >= a.dist[u]) continue;\n                    a.dist[u]\
    \ = x;\n                    a.parent[u] = id;\n                    q.emplace(x,\
    \ u);\n                }\n            }\n            return a;\n        };\n \
    \       auto a = search(s), b = search(t);\n        ds = std::move(a.dist);\n\
    \        dt = std::move(b.dist);\n        original = ds[t];\n        deleted.assign(edges.size(),\
    \ original);\n        if (s == t || original == inf) return;\n        auto other\
    \ = [&](int id, int u) {\n            return edges[id].u == u ? edges[id].v :\
    \ edges[id].u;\n        };\n        std::vector<int> path;\n        for (int v\
    \ = t; v != s;) {\n            path.push_back(v);\n            int id = a.parent[v],\
    \ u = other(id, v);\n            b.parent[u] = id; // force exactly the same shortest\
    \ path in both trees\n            v = u;\n        }\n        path.push_back(s);\n\
    \        std::reverse(path.begin(), path.end());\n        const int k = int(path.size())\
    \ - 1;\n        std::vector<int> first(n, -1), last(n, -1);\n        for (int\
    \ i = 0; i <= k; ++i) {\n            first[path[i]] = last[path[i]] = i;\n   \
    \         if (i > 0) path_index[a.parent[path[i]]] = i-1;\n        }\n       \
    \ for (int v : a.order)\n            if (last[v] == -1) last[v] = last[other(a.parent[v],\
    \ v)];\n        for (int v : b.order)\n            if (first[v] == -1) first[v]\
    \ = first[other(b.parent[v], v)];\n\n        // Range chmin with point queries\
    \ after all offers.\n        std::size_t width = 1;\n        while (width < std::size_t(k))\
    \ width *= 2;\n        std::vector<D> best(2 * width, inf);\n        auto offer\
    \ = [&](int u, int v, Weight w) {\n            if (last[u] < 0 || first[v] <=\
    \ last[u]) return;\n            std::size_t l = last[u], r = first[v];\n     \
    \       D d = plus(plus(ds[u], D(w)), dt[v]);\n            for (l += width, r\
    \ += width; l < r; l /= 2, r /= 2) {\n                if (l % 2) { best[l] = std::min(best[l],\
    \ d); ++l; }\n                if (r % 2) { --r; best[r] = std::min(best[r], d);\
    \ }\n            }\n        };\n        for (int id = 0; id < int(edges.size());\
    \ ++id) if (path_index[id] < 0) {\n            auto [u, v, w] = edges[id];\n \
    \           offer(u, v, w);\n            offer(v, u, w);\n        }\n        for\
    \ (std::size_t i = 2; i < 2 * width; ++i)\n            best[i] = std::min(best[i],\
    \ best[i/2]);\n        for (int i = 1; i <= k; ++i)\n            deleted[a.parent[path[i]]]\
    \ = best[width+i-1];\n    }\n\n    Weight distance() const { return out(original);\
    \ }\n    Weight without(int id) const { return out(deleted.at(id)); }\n\n    //\
    \ Independent modification of one edge. Throws if the finite optimum\n    // after\
    \ modification does not fit in long long.\n    Weight reweighted(int id, Weight\
    \ w) const {\n        if (w < 0) throw std::invalid_argument(\"negative new edge\
    \ weight\");\n        auto [u, v, old] = edges.at(id);\n        if (original ==\
    \ inf) return -1;\n        if (w >= old) {\n            if (path_index[id] < 0)\
    \ return out(original);\n            D d = std::min(deleted[id], plus(original\
    \ - D(old), D(w)));\n            if (d == inf && deleted[id] == inf)\n       \
    \         throw std::overflow_error(\"reweighted distance\");\n            return\
    \ out(d);\n        }\n        return out(std::min({original, plus(plus(ds[u],\
    \ D(w)), dt[v]),\n            plus(plus(ds[v], D(w)), dt[u])}));\n    }\n};\n\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/ReplacementPaths.hpp
  requiredBy:
  - tests/replacement_paths.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/ReplacementPaths.hpp
layout: document
title: "\u5358\u4E00\u8FBA\u306E\u524A\u9664\u30FB\u91CD\u307F\u5909\u66F4\u5F8C\u306E\
  \u6700\u77ED\u8DDD\u96E2 (ReplacementPaths)"
---

始点と終点を固定した無向グラフで、1 本の辺を除いたときや、
その辺だけの重みを変えたときの最短距離を求めます。
複数の問い合わせは、いずれも変更前のグラフに対するものです。
同じ始点・終点について道路の通行止めや料金変更を個別に比較する用途に使えます。

```cpp
#include "daily/graph/ReplacementPaths.hpp"

int main() {
    eez::daily::ReplacementPaths d(3, { {0, 1, 2}, {1, 2, 3}, {0, 2, 8}}, 0, 2);
    if (d.distance() != 5 || d.without(0) != 8) return 1;
    if (d.reweighted(0, 1) != 4 || d.reweighted(0, 9) != 8) return 1;
    return d.distance() != 5;  // 元のグラフは変わらない
}
```

## API

名前空間は `eez::daily`、型名は `ReplacementPaths` です。

- `Edge{int u, int v, long long weight}`: 無向辺。多重辺と自己ループを許します。
- `ReplacementPaths(int n, std::vector<Edge> edges, int s, int t)`:
  頂点数 `n`、辺列、始点 `s`、終点 `t` を渡します。
  頂点と辺の ID は 0 始まりで、辺 ID は入力順です。辺数が `INT_MAX` を超えると `std::length_error`。
  元の辺の重みは正。自己ループ・到達不能な成分を含め、全入力辺の重みの総和が `long long` に収まること。正確に上限値なら有効。
- `long long distance() const`: 元の最短距離。
- `long long without(int id) const`: 指定の辺を取り除いた場合の最短距離。
- `long long reweighted(int id, long long w) const`:
  指定の辺の重みだけを `w >= 0` に変更した場合の最短距離。

到達不能なら `-1`、始点と終点が同じなら 0。削除・重み変更ともに有効な辺 ID が必要で、頂点や辺を追加する操作ではない。
既に非連結な始点・終点を重み変更で接続することはできない。経路は返さない。
不正な頂点 ID・元の非正重み・変更後の負の重みには
`std::invalid_argument`、問い合わせの不正な辺 ID には `std::out_of_range` を送出します。
元の全辺重みの合計、または変更後の有限な最短距離が範囲外なら
`std::overflow_error` を送出します。

## 仕組みと計算量

元の最短路 P を 1 本選びます。P に含まれない辺を削除しても距離は変わりません。
始点側と終点側の最短路木の両方に P を含め、各頂点について
最短路木で P に接続する位置を求めます。

P に属さない辺を両方向から見て、始点側の木と終点側の木をつなぎます。
P の接続位置が i から j なら、得られた迂回路は P の i 以上 j 未満の辺を使いません。
各迂回路の距離をこの範囲に最小値更新し、辺を除いた場合の答えを一括で求めます。

同じ頂点の始点側の接続位置は、終点側の接続位置より後にはなりません。
後にあると仮定すると、その 2 か所を P に沿ってつなぐことで、
片方の最短路木が最短であることに矛盾します（P の辺の重みは正）。
したがって除いた辺を避ける任意の経路で、終点側の接続位置が
初めてその辺の右側に移る場所を見れば、列挙した迂回路が見つかります。
その前後を最短路木の経路に置き換えても距離は増えません。

P 上の辺を重くした場合は、除いた場合の距離と P の変更後の距離を比較します。
軽くした場合は、元の距離と、変更辺を両方向から通る候補を比較します。

頂点数 $N$、辺数 $M$ に対し、構築は $O(N+M\log M)$、領域は $O(N+M)$。辺数が $1$以下なら、その整列費用は入力走査に含まれる。
各問い合わせは O(1) です。C++20 で動作し、AVX2 は不要です。
