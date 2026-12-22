---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/steiner_index.cpp
    title: tests/steiner_index.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-minimum-steiner-tree.test.cpp
    title: verify/verify-yosupo-graph/yosupo-minimum-steiner-tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/SteinerIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SteinerIndex.hpp
  bundledCode: "#line 2 \"daily/graph/SteinerIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SteinerIndex.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass SteinerIndex {\npublic:\n    using Mask = std::size_t;\n    using Cost\
    \ = __uint128_t;\n    struct Arc { int from, to; std::uint64_t weight; };\n  \
    \  struct Tree { Cost cost; std::vector<std::size_t> edges; };\n\nprivate:\n \
    \   using Size = std::size_t;\n    static constexpr Cost inf = ~Cost(0);\n   \
    \ int n_;\n    Mask masks_ = 1;\n    std::vector<Arc> arcs_;\n    std::vector<Cost>\
    \ distance_;\n    std::vector<Size> choice_; // 0=terminal seed; 1..m=arc+1; greater=split+m+1.\n\
    \n    Size slot(Mask mask, int v) const { return mask * static_cast<Size>(n_)\
    \ + v; }\n    void vertex(int v) const {\n        if (v < 0 || v >= n_) throw\
    \ std::out_of_range(\"Steiner vertex outside graph\");\n    }\n    void query(int\
    \ root, Mask mask) const {\n        vertex(root);\n        if (mask >= masks_)\
    \ throw std::out_of_range(\"Steiner terminal mask outside index\");\n    }\n\n\
    public:\n    SteinerIndex(int n, std::span<const Arc> arcs, std::span<const int>\
    \ terminals,\n                 Size max_states = 4'000'000) : n_(n) {\n      \
    \  if (n < 0) throw std::invalid_argument(\"negative Steiner graph size\");\n\
    \        if (terminals.size() >= std::numeric_limits<Mask>::digits)\n        \
    \    throw std::length_error(\"too many Steiner terminals\");\n        masks_\
    \ = Mask(1) << terminals.size();\n        if ((n && masks_ > max_states / static_cast<Size>(n))\
    \ ||\n            arcs.size() > std::numeric_limits<Size>::max() - masks_)\n \
    \           throw std::length_error(\"Steiner state budget exceeded\");\n    \
    \    const Size states = masks_ * static_cast<Size>(n);\n        if (states >\
    \ distance_.max_size() || states > choice_.max_size())\n            throw std::length_error(\"\
    Steiner table too large\");\n        std::vector<bool> is_terminal(n);\n     \
    \   for (int v : terminals) {\n            vertex(v);\n            if (is_terminal[v])\
    \ throw std::invalid_argument(\"Steiner terminals must be distinct\");\n     \
    \       is_terminal[v] = true;\n        }\n        std::vector<std::vector<Size>>\
    \ incoming(n);\n        for (Size i = 0; i < arcs.size(); ++i) {\n           \
    \ vertex(arcs[i].from); vertex(arcs[i].to);\n            incoming[arcs[i].to].push_back(i);\n\
    \        }\n        arcs_.assign(arcs.begin(), arcs.end());\n        distance_.assign(states,\
    \ inf);\n        choice_.resize(states);\n        for (Size i = 0; i < terminals.size();\
    \ ++i) distance_[slot(Mask(1) << i, terminals[i])] = 0;\n\n        using Entry\
    \ = std::pair<Cost, int>;\n        for (Mask mask = 1; mask < masks_; ++mask)\
    \ {\n            const Mask low = mask & -mask;\n            const Size offset\
    \ = slot(mask, 0);\n            for (Mask part = (mask - 1) & mask; part; part\
    \ = (part - 1) & mask) {\n                if (!(part & low)) continue;\n     \
    \           const Size a = slot(part, 0), b = slot(mask ^ part, 0);\n        \
    \        for (int v = 0; v < n; ++v) {\n                    const Cost x = distance_[a\
    \ + v], y = distance_[b + v];\n                    if (x == inf || y == inf ||\
    \ x + y >= distance_[offset + v]) continue;\n                    distance_[offset\
    \ + v] = x + y;\n                    choice_[offset + v] = arcs_.size() + 1 +\
    \ part;\n                }\n            }\n            std::vector<Entry> seeds;\n\
    \            for (int v = 0; v < n; ++v)\n                if (distance_[offset\
    \ + v] != inf) seeds.emplace_back(distance_[offset + v], v);\n            std::priority_queue<Entry,\
    \ std::vector<Entry>, std::greater<Entry>> pq(std::greater<Entry>(), std::move(seeds));\n\
    \            while (!pq.empty()) {\n                const auto [cost, v] = pq.top();\n\
    \                pq.pop();\n                if (cost != distance_[offset + v])\
    \ continue;\n                for (Size i : incoming[v]) {\n                  \
    \  const auto& e = arcs_[i];\n                    const Cost next = cost + e.weight;\n\
    \                    if (next >= distance_[offset + e.from]) continue;\n     \
    \               distance_[offset + e.from] = next;\n                    choice_[offset\
    \ + e.from] = i + 1;\n                    pq.emplace(next, e.from);\n        \
    \        }\n            }\n        }\n    }\n\n    Mask full_mask() const { return\
    \ masks_ - 1; }\n\n    std::optional<Cost> cost(int root, Mask mask) const {\n\
    \        query(root, mask);\n        if (!mask) return Cost(0);\n        const\
    \ Cost d = distance_[slot(mask, root)];\n        return d == inf ? std::nullopt\
    \ : std::optional<Cost>(d);\n    }\n\n    std::optional<Tree> tree(int root, Mask\
    \ mask) const {\n        const auto d = cost(root, mask);\n        if (!d) return\
    \ std::nullopt;\n        Tree result{*d, {}};\n        if (!mask) return result;\n\
    \        std::vector<bool> seen_state(distance_.size()), used_arc(arcs_.size()),\
    \ seen_vertex(n_);\n        std::vector<std::vector<Size>> outgoing(n_);\n   \
    \     std::vector<std::pair<Mask, int>> pending{{mask, root}};\n        while\
    \ (!pending.empty()) {\n            const auto [s, v] = pending.back();\n    \
    \        pending.pop_back();\n            const Size i = slot(s, v);\n       \
    \     if (seen_state[i]) continue;\n            seen_state[i] = true;\n      \
    \      const Size step = choice_[i];\n            if (!step) continue;\n     \
    \       if (step > arcs_.size()) {\n                const Mask a = step - arcs_.size()\
    \ - 1;\n                pending.emplace_back(s ^ a, v);\n                pending.emplace_back(a,\
    \ v);\n            } else {\n                const Size a = step - 1;\n      \
    \          if (!used_arc[a]) {\n                    used_arc[a] = true;\n    \
    \                outgoing[v].push_back(a);\n                }\n              \
    \  pending.emplace_back(s, arcs_[a].to);\n            }\n        }\n        //\
    \ Discover an arborescence inside the union of the saved derivations.\n      \
    \  std::vector<int> order{root};\n        seen_vertex[root] = true;\n        for\
    \ (Size i = 0; i < order.size(); ++i)\n            for (Size a : outgoing[order[i]])\
    \ {\n                const int v = arcs_[a].to;\n                if (seen_vertex[v])\
    \ continue;\n                seen_vertex[v] = true;\n                order.push_back(v);\n\
    \                result.edges.push_back(a);\n            }\n        return result;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SteinerIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/SteinerIndex.hpp.html\n#include\
    \ <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n#include\
    \ <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nclass SteinerIndex\
    \ {\npublic:\n    using Mask = std::size_t;\n    using Cost = __uint128_t;\n \
    \   struct Arc { int from, to; std::uint64_t weight; };\n    struct Tree { Cost\
    \ cost; std::vector<std::size_t> edges; };\n\nprivate:\n    using Size = std::size_t;\n\
    \    static constexpr Cost inf = ~Cost(0);\n    int n_;\n    Mask masks_ = 1;\n\
    \    std::vector<Arc> arcs_;\n    std::vector<Cost> distance_;\n    std::vector<Size>\
    \ choice_; // 0=terminal seed; 1..m=arc+1; greater=split+m+1.\n\n    Size slot(Mask\
    \ mask, int v) const { return mask * static_cast<Size>(n_) + v; }\n    void vertex(int\
    \ v) const {\n        if (v < 0 || v >= n_) throw std::out_of_range(\"Steiner\
    \ vertex outside graph\");\n    }\n    void query(int root, Mask mask) const {\n\
    \        vertex(root);\n        if (mask >= masks_) throw std::out_of_range(\"\
    Steiner terminal mask outside index\");\n    }\n\npublic:\n    SteinerIndex(int\
    \ n, std::span<const Arc> arcs, std::span<const int> terminals,\n            \
    \     Size max_states = 4'000'000) : n_(n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative Steiner graph size\");\n        if (terminals.size() >= std::numeric_limits<Mask>::digits)\n\
    \            throw std::length_error(\"too many Steiner terminals\");\n      \
    \  masks_ = Mask(1) << terminals.size();\n        if ((n && masks_ > max_states\
    \ / static_cast<Size>(n)) ||\n            arcs.size() > std::numeric_limits<Size>::max()\
    \ - masks_)\n            throw std::length_error(\"Steiner state budget exceeded\"\
    );\n        const Size states = masks_ * static_cast<Size>(n);\n        if (states\
    \ > distance_.max_size() || states > choice_.max_size())\n            throw std::length_error(\"\
    Steiner table too large\");\n        std::vector<bool> is_terminal(n);\n     \
    \   for (int v : terminals) {\n            vertex(v);\n            if (is_terminal[v])\
    \ throw std::invalid_argument(\"Steiner terminals must be distinct\");\n     \
    \       is_terminal[v] = true;\n        }\n        std::vector<std::vector<Size>>\
    \ incoming(n);\n        for (Size i = 0; i < arcs.size(); ++i) {\n           \
    \ vertex(arcs[i].from); vertex(arcs[i].to);\n            incoming[arcs[i].to].push_back(i);\n\
    \        }\n        arcs_.assign(arcs.begin(), arcs.end());\n        distance_.assign(states,\
    \ inf);\n        choice_.resize(states);\n        for (Size i = 0; i < terminals.size();\
    \ ++i) distance_[slot(Mask(1) << i, terminals[i])] = 0;\n\n        using Entry\
    \ = std::pair<Cost, int>;\n        for (Mask mask = 1; mask < masks_; ++mask)\
    \ {\n            const Mask low = mask & -mask;\n            const Size offset\
    \ = slot(mask, 0);\n            for (Mask part = (mask - 1) & mask; part; part\
    \ = (part - 1) & mask) {\n                if (!(part & low)) continue;\n     \
    \           const Size a = slot(part, 0), b = slot(mask ^ part, 0);\n        \
    \        for (int v = 0; v < n; ++v) {\n                    const Cost x = distance_[a\
    \ + v], y = distance_[b + v];\n                    if (x == inf || y == inf ||\
    \ x + y >= distance_[offset + v]) continue;\n                    distance_[offset\
    \ + v] = x + y;\n                    choice_[offset + v] = arcs_.size() + 1 +\
    \ part;\n                }\n            }\n            std::vector<Entry> seeds;\n\
    \            for (int v = 0; v < n; ++v)\n                if (distance_[offset\
    \ + v] != inf) seeds.emplace_back(distance_[offset + v], v);\n            std::priority_queue<Entry,\
    \ std::vector<Entry>, std::greater<Entry>> pq(std::greater<Entry>(), std::move(seeds));\n\
    \            while (!pq.empty()) {\n                const auto [cost, v] = pq.top();\n\
    \                pq.pop();\n                if (cost != distance_[offset + v])\
    \ continue;\n                for (Size i : incoming[v]) {\n                  \
    \  const auto& e = arcs_[i];\n                    const Cost next = cost + e.weight;\n\
    \                    if (next >= distance_[offset + e.from]) continue;\n     \
    \               distance_[offset + e.from] = next;\n                    choice_[offset\
    \ + e.from] = i + 1;\n                    pq.emplace(next, e.from);\n        \
    \        }\n            }\n        }\n    }\n\n    Mask full_mask() const { return\
    \ masks_ - 1; }\n\n    std::optional<Cost> cost(int root, Mask mask) const {\n\
    \        query(root, mask);\n        if (!mask) return Cost(0);\n        const\
    \ Cost d = distance_[slot(mask, root)];\n        return d == inf ? std::nullopt\
    \ : std::optional<Cost>(d);\n    }\n\n    std::optional<Tree> tree(int root, Mask\
    \ mask) const {\n        const auto d = cost(root, mask);\n        if (!d) return\
    \ std::nullopt;\n        Tree result{*d, {}};\n        if (!mask) return result;\n\
    \        std::vector<bool> seen_state(distance_.size()), used_arc(arcs_.size()),\
    \ seen_vertex(n_);\n        std::vector<std::vector<Size>> outgoing(n_);\n   \
    \     std::vector<std::pair<Mask, int>> pending{{mask, root}};\n        while\
    \ (!pending.empty()) {\n            const auto [s, v] = pending.back();\n    \
    \        pending.pop_back();\n            const Size i = slot(s, v);\n       \
    \     if (seen_state[i]) continue;\n            seen_state[i] = true;\n      \
    \      const Size step = choice_[i];\n            if (!step) continue;\n     \
    \       if (step > arcs_.size()) {\n                const Mask a = step - arcs_.size()\
    \ - 1;\n                pending.emplace_back(s ^ a, v);\n                pending.emplace_back(a,\
    \ v);\n            } else {\n                const Size a = step - 1;\n      \
    \          if (!used_arc[a]) {\n                    used_arc[a] = true;\n    \
    \                outgoing[v].push_back(a);\n                }\n              \
    \  pending.emplace_back(s, arcs_[a].to);\n            }\n        }\n        //\
    \ Discover an arborescence inside the union of the saved derivations.\n      \
    \  std::vector<int> order{root};\n        seen_vertex[root] = true;\n        for\
    \ (Size i = 0; i < order.size(); ++i)\n            for (Size a : outgoing[order[i]])\
    \ {\n                const int v = arcs_[a].to;\n                if (seen_vertex[v])\
    \ continue;\n                seen_vertex[v] = true;\n                order.push_back(v);\n\
    \                result.edges.push_back(a);\n            }\n        return result;\n\
    \    }\n};\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/SteinerIndex.hpp
  requiredBy:
  - tests/steiner_index.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-minimum-steiner-tree.test.cpp
documentation_of: daily/graph/SteinerIndex.hpp
layout: document
title: "\u6839\u3068\u7AEF\u70B9\u96C6\u5408\u3092\u9078\u3079\u308B\u6709\u5411\u30B7\
  \u30E5\u30BF\u30A4\u30CA\u30FC\u6728"
---

非負重み付き有向グラフで、指定した根から選んだ端点全てに到達する最小費用の根付き有向木を求める。端点候補外の頂点も中継に使える。
端点の候補が少ない場合に、全ての候補部分集合と全ての根について前処理を使い回せます。
無向辺は両方向の弧を登録してください。並行辺、自己ループ、重み0も扱います。

## API

- `SteinerIndex(n, arcs, terminals, max_states=4'000'000)`：0-index のグラフを構築します。
  各 `SteinerIndex::Arc{from,to,weight}` の重みは `uint64_t` です。
  `terminals` は重複しない頂点列で、入力の第 i 端点がマスクの第 i ビットに対応します。
  n·2^k が状態数予算を超えるか、マスクが `size_t` に収まらない場合は `std::length_error` です。
- `full_mask()`：登録した全端点のマスク。
- `cost(root, mask)`：最小重み合計（`__uint128_t`）。到達不能は `std::nullopt`。
- `tree(root, mask)`：最小重み `cost` と、入力の有向辺番号列 `edges` を持つ木。
  到達不能は `std::nullopt`。有効な根でマスクが 0 なら、重み 0 で空の辺列。
  根自身が唯一の選択端点の場合も、根は既に到達済みなので辺は不要。
  辺は根から到達する順の入力 ID。入力順や辞書順で最小の辺列は保証しない。平行辺は ID で区別し、各非根頂点の入辺は高々 1 本。
  各端点までの最短路を独立に返す API ではない。

空グラフや端点がないグラフも構築できるが、空グラフに有効な根はない。
有効範囲外の頂点・照会マスクには `std::out_of_range`、負の頂点数・重複端点には
`std::invalid_argument` を送出します。GCC / Clang の128ビット整数拡張を使います。

```cpp
#include "daily/graph/SteinerIndex.hpp"
#include <cassert>
#include <vector>

int main() {
    using eez::daily::SteinerIndex;
    const std::vector<SteinerIndex::Arc> arcs{ {0, 1, 1}, {1, 2, 2}, {1, 3, 2} };
    const std::vector<int> terminals{2, 3};
    const SteinerIndex index(4, arcs, terminals);
    const auto all = index.tree(0, index.full_mask());
    assert(all && all->cost == 5 && all->edges.size() == 3);
    assert(index.cost(1, 1) == 2);
    assert(!index.cost(2, index.full_mask()));
}
```

## アルゴリズムと計算量

各頂点で端点集合を2分割して部分解を足し、逆向きの辺を使う多始点 Dijkstra 法で
根から分岐までの経路を加えます。最適木は、最初の分岐点または途中の端点でこの形に分けられます。
復元時は保存した合流と経路をたどって有向辺を集め、その中から到達木を取ります。
非負重みなので辺を重複して数えたり閉路を残したりする必要はありません。

頂点数 $N$、弧数 $M$、端点候補数 $K$、$X=N+M$ に対し、前処理は $$O(N3^K+2^K X\log X)$$ 時間、$$O(N2^K+M)$$ 領域。$X=1$ のグラフ処理はマスクあたり定数時間。候補がない場合は非空マスクの前処理がなく、時間・領域とも $$O(X)$$（空グラフは定数）。重みの照会は $$O(1)$$。木の復元は最悪 $$O(N2^K+M)$$ 時間・作業領域。マスクが空、または到達不能なら作業配列を作らず定数時間で返る。

検証：[Minimum Steiner Tree](https://judge.yosupo.jp/problem/minimum_steiner_tree)（無向辺を両方向に登録）。
有向グラフの全根・全端点集合は、別の辺部分集合オラクルで検証します。
