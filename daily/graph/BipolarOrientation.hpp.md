---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/bipolar_orientation.cpp
    title: tests/bipolar_orientation.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-st-numbering.test.cpp
    title: verify/verify-yosupo-graph/yosupo-st-numbering.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/BipolarOrientation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipolarOrientation.hpp
  bundledCode: "#line 2 \"daily/graph/BipolarOrientation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipolarOrientation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct BipolarFailure {\n    enum class Kind { unreachable,\
    \ articulation };\n    Kind kind;\n    int cut, first, second;\n};\n\nstruct BipolarOrientation\
    \ {\n    std::vector<int> rank, order;\n    std::vector<std::optional<std::size_t>>\
    \ lower_edge, higher_edge;\n    std::optional<BipolarFailure> failure;\n};\n\n\
    inline BipolarOrientation bipolar_orientation(\n    int n, std::span<const std::pair<int,\
    \ int>> edges, int s, int t) {\n    using Size = std::size_t;\n    if (n < 0)\
    \ throw std::invalid_argument(\"negative bipolar graph size\");\n    const auto\
    \ check = [&](int v) {\n        if (v < 0 || v >= n) throw std::out_of_range(\"\
    bipolar vertex outside graph\");\n    };\n    check(s); check(t);\n    if (s ==\
    \ t) throw std::invalid_argument(\"bipolar source and sink must differ\");\n \
    \   const auto fail = [](BipolarFailure::Kind kind, int cut, int a, int b) {\n\
    \        BipolarOrientation r;\n        r.failure = BipolarFailure{kind, cut,\
    \ a, b};\n        return r;\n    };\n    if (edges.empty()) return fail(BipolarFailure::Kind::unreachable,\
    \ -1, s, t);\n\n    const Size virtual_st = edges.size();\n    struct Arc { int\
    \ to; Size id; };\n    std::vector<std::vector<Arc>> adj(n);\n    adj[s].push_back({t,\
    \ virtual_st});\n    adj[t].push_back({s, virtual_st});\n    for (Size i = 0;\
    \ i < edges.size(); ++i) {\n        const auto [u, v] = edges[i];\n        check(u);\
    \ check(v);\n        if (u == v) throw std::invalid_argument(\"bipolar orientation\
    \ does not accept self-loops\");\n        adj[u].push_back({v, i});\n        adj[v].push_back({u,\
    \ i});\n    }\n    constexpr Size none = std::numeric_limits<Size>::max();\n \
    \   std::vector<int> pre(n, -1), low(n), parent(n, -1), preorder, dfs;\n    std::vector<Size>\
    \ cursor(n), parent_edge(n, none);\n    const auto discover = [&](int v) {\n \
    \       pre[v] = low[v] = static_cast<int>(preorder.size());\n        preorder.push_back(v);\n\
    \        dfs.push_back(v);\n    };\n    discover(s);\n    while (!dfs.empty())\
    \ {\n        const int v = dfs.back();\n        if (cursor[v] == adj[v].size())\
    \ {\n            dfs.pop_back();\n            if (parent[v] >= 0) low[parent[v]]\
    \ = std::min(low[parent[v]], low[v]);\n            continue;\n        }\n    \
    \    const auto [w, id] = adj[v][cursor[v]++];\n        if (id == parent_edge[v])\
    \ continue;\n        if (pre[w] >= 0) low[v] = std::min(low[v], pre[w]);\n   \
    \     else {\n            parent[w] = v;\n            parent_edge[w] = id;\n \
    \           discover(w);\n        }\n    }\n    for (int v = 0; v < n; ++v)\n\
    \        if (pre[v] < 0) return fail(BipolarFailure::Kind::unreachable, -1, s,\
    \ v);\n    for (int v : preorder) {\n        if (v == s || v == t) continue;\n\
    \        const int p = parent[v];\n        if (low[v] >= pre[p])\n           \
    \ return fail(BipolarFailure::Kind::articulation, p, v, p == s ? t : s);\n   \
    \ }\n\n    // Tarjan's signed list insertion, with low indexed through the DFS\
    \ preorder.\n    std::vector<bool> positive(n);\n    std::vector<int> prev(n,\
    \ -1), next(n, -1);\n    next[s] = t;\n    prev[t] = s;\n    for (int v : preorder)\
    \ {\n        if (v == s || v == t) continue;\n        const int p = parent[v];\n\
    \        if (!positive[preorder[low[v]]]) {\n            prev[v] = prev[p]; next[v]\
    \ = p;\n            if (prev[v] >= 0) next[prev[v]] = v;\n            prev[p]\
    \ = v;\n            positive[p] = true;\n        } else {\n            next[v]\
    \ = next[p]; prev[v] = p;\n            if (next[v] >= 0) prev[next[v]] = v;\n\
    \            next[p] = v;\n            positive[p] = false;\n        }\n    }\n\
    \    BipolarOrientation result;\n    result.rank.resize(n);\n    result.order.reserve(n);\n\
    \    for (int v = s; v >= 0; v = next[v]) {\n        result.rank[v] = static_cast<int>(result.order.size());\n\
    \        result.order.push_back(v);\n    }\n    result.lower_edge.resize(n);\n\
    \    result.higher_edge.resize(n);\n    for (Size i = 0; i < edges.size(); ++i)\
    \ {\n        auto [u, v] = edges[i];\n        if (result.rank[u] > result.rank[v])\
    \ std::swap(u, v);\n        if (!result.higher_edge[u]) result.higher_edge[u]\
    \ = i;\n        if (!result.lower_edge[v]) result.lower_edge[v] = i;\n    }\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BipolarOrientation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/BipolarOrientation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct BipolarFailure {\n    enum class Kind { unreachable,\
    \ articulation };\n    Kind kind;\n    int cut, first, second;\n};\n\nstruct BipolarOrientation\
    \ {\n    std::vector<int> rank, order;\n    std::vector<std::optional<std::size_t>>\
    \ lower_edge, higher_edge;\n    std::optional<BipolarFailure> failure;\n};\n\n\
    inline BipolarOrientation bipolar_orientation(\n    int n, std::span<const std::pair<int,\
    \ int>> edges, int s, int t) {\n    using Size = std::size_t;\n    if (n < 0)\
    \ throw std::invalid_argument(\"negative bipolar graph size\");\n    const auto\
    \ check = [&](int v) {\n        if (v < 0 || v >= n) throw std::out_of_range(\"\
    bipolar vertex outside graph\");\n    };\n    check(s); check(t);\n    if (s ==\
    \ t) throw std::invalid_argument(\"bipolar source and sink must differ\");\n \
    \   const auto fail = [](BipolarFailure::Kind kind, int cut, int a, int b) {\n\
    \        BipolarOrientation r;\n        r.failure = BipolarFailure{kind, cut,\
    \ a, b};\n        return r;\n    };\n    if (edges.empty()) return fail(BipolarFailure::Kind::unreachable,\
    \ -1, s, t);\n\n    const Size virtual_st = edges.size();\n    struct Arc { int\
    \ to; Size id; };\n    std::vector<std::vector<Arc>> adj(n);\n    adj[s].push_back({t,\
    \ virtual_st});\n    adj[t].push_back({s, virtual_st});\n    for (Size i = 0;\
    \ i < edges.size(); ++i) {\n        const auto [u, v] = edges[i];\n        check(u);\
    \ check(v);\n        if (u == v) throw std::invalid_argument(\"bipolar orientation\
    \ does not accept self-loops\");\n        adj[u].push_back({v, i});\n        adj[v].push_back({u,\
    \ i});\n    }\n    constexpr Size none = std::numeric_limits<Size>::max();\n \
    \   std::vector<int> pre(n, -1), low(n), parent(n, -1), preorder, dfs;\n    std::vector<Size>\
    \ cursor(n), parent_edge(n, none);\n    const auto discover = [&](int v) {\n \
    \       pre[v] = low[v] = static_cast<int>(preorder.size());\n        preorder.push_back(v);\n\
    \        dfs.push_back(v);\n    };\n    discover(s);\n    while (!dfs.empty())\
    \ {\n        const int v = dfs.back();\n        if (cursor[v] == adj[v].size())\
    \ {\n            dfs.pop_back();\n            if (parent[v] >= 0) low[parent[v]]\
    \ = std::min(low[parent[v]], low[v]);\n            continue;\n        }\n    \
    \    const auto [w, id] = adj[v][cursor[v]++];\n        if (id == parent_edge[v])\
    \ continue;\n        if (pre[w] >= 0) low[v] = std::min(low[v], pre[w]);\n   \
    \     else {\n            parent[w] = v;\n            parent_edge[w] = id;\n \
    \           discover(w);\n        }\n    }\n    for (int v = 0; v < n; ++v)\n\
    \        if (pre[v] < 0) return fail(BipolarFailure::Kind::unreachable, -1, s,\
    \ v);\n    for (int v : preorder) {\n        if (v == s || v == t) continue;\n\
    \        const int p = parent[v];\n        if (low[v] >= pre[p])\n           \
    \ return fail(BipolarFailure::Kind::articulation, p, v, p == s ? t : s);\n   \
    \ }\n\n    // Tarjan's signed list insertion, with low indexed through the DFS\
    \ preorder.\n    std::vector<bool> positive(n);\n    std::vector<int> prev(n,\
    \ -1), next(n, -1);\n    next[s] = t;\n    prev[t] = s;\n    for (int v : preorder)\
    \ {\n        if (v == s || v == t) continue;\n        const int p = parent[v];\n\
    \        if (!positive[preorder[low[v]]]) {\n            prev[v] = prev[p]; next[v]\
    \ = p;\n            if (prev[v] >= 0) next[prev[v]] = v;\n            prev[p]\
    \ = v;\n            positive[p] = true;\n        } else {\n            next[v]\
    \ = next[p]; prev[v] = p;\n            if (next[v] >= 0) prev[next[v]] = v;\n\
    \            next[p] = v;\n            positive[p] = false;\n        }\n    }\n\
    \    BipolarOrientation result;\n    result.rank.resize(n);\n    result.order.reserve(n);\n\
    \    for (int v = s; v >= 0; v = next[v]) {\n        result.rank[v] = static_cast<int>(result.order.size());\n\
    \        result.order.push_back(v);\n    }\n    result.lower_edge.resize(n);\n\
    \    result.higher_edge.resize(n);\n    for (Size i = 0; i < edges.size(); ++i)\
    \ {\n        auto [u, v] = edges[i];\n        if (result.rank[u] > result.rank[v])\
    \ std::swap(u, v);\n        if (!result.higher_edge[u]) result.higher_edge[u]\
    \ = i;\n        if (!result.lower_edge[v]) result.lower_edge[v] = i;\n    }\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/BipolarOrientation.hpp
  requiredBy:
  - tests/bipolar_orientation.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-st-numbering.test.cpp
documentation_of: daily/graph/BipolarOrientation.hpp
layout: document
title: "\u53CC\u6975\u5411\u304D\u4ED8\u3051\u30FBst \u756A\u53F7\u4ED8\u3051"
---

無向グラフと相異なる頂点 $s,t$ に対し、全頂点が $s$ から $t$ への有向路上にある非巡回な向き付けを求める。
$s,t$ が隣接している必要はなく、仮の $s$–$t$ 辺は出力に含めない。

## API

`eez::daily::bipolar_orientation(n, edges, s, t)` に 0-index の端点対 `std::span<const std::pair<int,int>>`
と相異なる s, t を渡します。並行辺を扱えますが、自己ループは受け付けません。
範囲外の頂点は `std::out_of_range`、負の頂点数・自己ループ・s=t は `std::invalid_argument` です。

- 成功時は `failure` が空です。`rank[v]` は v の番号、`order[i]` は番号 i の頂点です。
  番号の小さい端点から大きい端点へ辺を向ける。辺ごとの向きを並べた配列は返さない。s の番号は0、t は n−1 です。
- `lower_edge[v]` / `higher_edge[v]` は、番号の小さい／大きい隣の頂点へ通じる入力辺番号です。
  それぞれ s / t だけが空。各辺はその方向の候補のうち入力 ID が最小のもの。任意の頂点から `lower_edge` を逆向きにたどって得た接頭部分を反転し、`higher_edge` を順方向にたどった接尾部分をつなぐと、その頂点を通る $s\to t$ 路を復元できる。
- 失敗時は `failure` だけが入り、ほかの配列は空。 `Kind::unreachable` では `first=s` から
  `second` へ元のグラフで到達できず、`cut=-1` です。
  `Kind::articulation` では、元のグラフに仮の s–t 辺を加えて頂点 `cut` を削除すると、
  `first` と `second` が異なる連結成分に分かれます。

```cpp
#include "daily/graph/BipolarOrientation.hpp"
#include <cassert>
#include <utility>
#include <vector>

int main() {
    using namespace eez::daily;
    const std::vector<std::pair<int, int>> edges{ {0, 1}, {1, 2}, {2, 3} };
    const auto a = bipolar_orientation(4, edges, 0, 3);
    assert(!a.failure && a.rank[1] == 1 && a.lower_edge[1] == 0);
    const auto b = bipolar_orientation(4, edges, 1, 3);
    assert(b.failure && b.failure->kind == BipolarFailure::Kind::articulation);
}
```

## アルゴリズムと計算量

頂点数 $N$、辺数 $M$ として時間・領域 $O(N+M)$。辺のない入力では有効な $s,t$ を検査した後に定数時間で非連結の証明を返す。得られた辺番号をたどって長さ $L$ の経路を復元するのに $O(L)$。
仮の s–t 辺を最初に使う深さ優先探索で lowlink を求め、連結でない場合や関節点がある場合は証明を返します。
それ以外は、lowlink が指す頂点に記録された符号に応じて各頂点を親の直前または直後に挿入します。
入力辺だけを使う向き付けであり、仮の s–t 辺は結果に含めません。
探索には再帰を使いません。

参考：[Tarjan, Two Streamlined Depth-First Search Algorithms](https://www.cs.princeton.edu/courses/archive/fall03/cs528/handouts/two_stremlined.pdf)。
検証：[st-Numbering](https://judge.yosupo.jp/problem/st_numbering)。
