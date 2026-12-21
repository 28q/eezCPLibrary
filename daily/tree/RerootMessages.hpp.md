---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/reroot_messages.cpp
    title: tests/reroot_messages.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-tree-path-composite-sum.test.cpp
    title: verify/verify-yosupo-tree/yosupo-tree-path-composite-sum.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/RerootMessages.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/RerootMessages.hpp
  bundledCode: "#line 2 \"daily/tree/RerootMessages.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/RerootMessages.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\ntemplate<class M, class R>\nstruct RerootMessageResult\
    \ {\n    std::vector<R> vertices;\n    std::vector<std::array<M, 2>> messages;\n\
    };\n\ntemplate<class M, class Combine, class Send, class Finish>\nauto reroot_messages(int\
    \ n, std::span<const std::pair<int, int>> edges,\n                     const M&\
    \ identity, Combine combine, Send send, Finish finish) {\n    using Size = std::size_t;\n\
    \    using R = std::decay_t<std::invoke_result_t<Finish&, int, const M&>>;\n \
    \   constexpr Size none = std::numeric_limits<Size>::max();\n    if (n < 0) throw\
    \ std::invalid_argument(\"negative rerooting forest size\");\n    if (edges.size()\
    \ > (n ? static_cast<Size>(n - 1) : 0))\n        throw std::invalid_argument(\"\
    rerooting requires a forest\");\n    std::vector<std::vector<Size>> adj(n);\n\
    \    for (Size i = 0; i < edges.size(); ++i) {\n        const auto [u, v] = edges[i];\n\
    \        if (u < 0 || u >= n || v < 0 || v >= n)\n            throw std::out_of_range(\"\
    rerooting endpoint outside forest\");\n        adj[u].push_back(2 * i);\n    \
    \    adj[v].push_back(2 * i + 1);\n    }\n    const auto to = [&](Size arc) {\n\
    \        const auto [u, v] = edges[arc / 2];\n        return arc % 2 ? u : v;\n\
    \    };\n    std::vector<Size> parent(n, none);\n    std::vector<bool> seen(n);\n\
    \    std::vector<int> order;\n    order.reserve(n);\n    for (int root = 0; root\
    \ < n; ++root) {\n        if (seen[root]) continue;\n        Size start = order.size();\n\
    \        order.push_back(root);\n        seen[root] = true;\n        for (; start\
    \ < order.size(); ++start) {\n            const int v = order[start];\n      \
    \      for (Size a : adj[v]) {\n                if (a == parent[v]) continue;\n\
    \                const int w = to(a);\n                if (seen[w]) throw std::invalid_argument(\"\
    rerooting requires a forest\");\n                seen[w] = true;\n           \
    \     parent[w] = a ^ 1;\n                order.push_back(w);\n            }\n\
    \        }\n    }\n\n    const auto join = [&](const M& a, const M& b) -> M {\
    \ return combine(a, b); };\n    RerootMessageResult<M, R> result;\n    result.messages.assign(edges.size(),\
    \ std::array<M, 2>{identity, identity});\n    const auto value = [&](Size arc)\
    \ -> M& { return result.messages[arc / 2][arc % 2]; };\n    for (auto i = order.rbegin();\
    \ i != order.rend(); ++i) {\n        const int v = *i;\n        const Size p =\
    \ parent[v];\n        if (p == none) continue;\n        M acc = identity;\n  \
    \      for (Size a : adj[v]) if (a != p) acc = join(acc, value(a ^ 1));\n    \
    \    value(p) = send(p / 2, v, to(p), std::as_const(acc));\n    }\n\n    std::vector<M>\
    \ all(n, identity), prefix;\n    for (int v : order) {\n        const auto& outgoing\
    \ = adj[v];\n        const Size k = outgoing.size();\n        prefix.resize(k\
    \ + 1, identity);\n        prefix[0] = identity;\n        for (Size j = 0; j <\
    \ k; ++j) prefix[j + 1] = join(prefix[j], value(outgoing[j] ^ 1));\n        all[v]\
    \ = prefix[k];\n        M suffix = identity;\n        for (Size j = k; j-- > 0;)\
    \ {\n            const Size a = outgoing[j];\n            if (a != parent[v])\
    \ {\n                const M without = join(prefix[j], suffix);\n            \
    \    value(a) = send(a / 2, v, to(a), without);\n            }\n            suffix\
    \ = join(value(a ^ 1), suffix);\n        }\n    }\n    result.vertices.reserve(n);\n\
    \    for (int v = 0; v < n; ++v) {\n        const M& acc = std::as_const(all)[v];\n\
    \        result.vertices.push_back(finish(v, acc));\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/RerootMessages.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/RerootMessages.hpp.html\n#include\
    \ <array>\n#include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <type_traits>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\ntemplate<class M, class R>\nstruct RerootMessageResult {\n    std::vector<R>\
    \ vertices;\n    std::vector<std::array<M, 2>> messages;\n};\n\ntemplate<class\
    \ M, class Combine, class Send, class Finish>\nauto reroot_messages(int n, std::span<const\
    \ std::pair<int, int>> edges,\n                     const M& identity, Combine\
    \ combine, Send send, Finish finish) {\n    using Size = std::size_t;\n    using\
    \ R = std::decay_t<std::invoke_result_t<Finish&, int, const M&>>;\n    constexpr\
    \ Size none = std::numeric_limits<Size>::max();\n    if (n < 0) throw std::invalid_argument(\"\
    negative rerooting forest size\");\n    if (edges.size() > (n ? static_cast<Size>(n\
    \ - 1) : 0))\n        throw std::invalid_argument(\"rerooting requires a forest\"\
    );\n    std::vector<std::vector<Size>> adj(n);\n    for (Size i = 0; i < edges.size();\
    \ ++i) {\n        const auto [u, v] = edges[i];\n        if (u < 0 || u >= n ||\
    \ v < 0 || v >= n)\n            throw std::out_of_range(\"rerooting endpoint outside\
    \ forest\");\n        adj[u].push_back(2 * i);\n        adj[v].push_back(2 * i\
    \ + 1);\n    }\n    const auto to = [&](Size arc) {\n        const auto [u, v]\
    \ = edges[arc / 2];\n        return arc % 2 ? u : v;\n    };\n    std::vector<Size>\
    \ parent(n, none);\n    std::vector<bool> seen(n);\n    std::vector<int> order;\n\
    \    order.reserve(n);\n    for (int root = 0; root < n; ++root) {\n        if\
    \ (seen[root]) continue;\n        Size start = order.size();\n        order.push_back(root);\n\
    \        seen[root] = true;\n        for (; start < order.size(); ++start) {\n\
    \            const int v = order[start];\n            for (Size a : adj[v]) {\n\
    \                if (a == parent[v]) continue;\n                const int w =\
    \ to(a);\n                if (seen[w]) throw std::invalid_argument(\"rerooting\
    \ requires a forest\");\n                seen[w] = true;\n                parent[w]\
    \ = a ^ 1;\n                order.push_back(w);\n            }\n        }\n  \
    \  }\n\n    const auto join = [&](const M& a, const M& b) -> M { return combine(a,\
    \ b); };\n    RerootMessageResult<M, R> result;\n    result.messages.assign(edges.size(),\
    \ std::array<M, 2>{identity, identity});\n    const auto value = [&](Size arc)\
    \ -> M& { return result.messages[arc / 2][arc % 2]; };\n    for (auto i = order.rbegin();\
    \ i != order.rend(); ++i) {\n        const int v = *i;\n        const Size p =\
    \ parent[v];\n        if (p == none) continue;\n        M acc = identity;\n  \
    \      for (Size a : adj[v]) if (a != p) acc = join(acc, value(a ^ 1));\n    \
    \    value(p) = send(p / 2, v, to(p), std::as_const(acc));\n    }\n\n    std::vector<M>\
    \ all(n, identity), prefix;\n    for (int v : order) {\n        const auto& outgoing\
    \ = adj[v];\n        const Size k = outgoing.size();\n        prefix.resize(k\
    \ + 1, identity);\n        prefix[0] = identity;\n        for (Size j = 0; j <\
    \ k; ++j) prefix[j + 1] = join(prefix[j], value(outgoing[j] ^ 1));\n        all[v]\
    \ = prefix[k];\n        M suffix = identity;\n        for (Size j = k; j-- > 0;)\
    \ {\n            const Size a = outgoing[j];\n            if (a != parent[v])\
    \ {\n                const M without = join(prefix[j], suffix);\n            \
    \    value(a) = send(a / 2, v, to(a), without);\n            }\n            suffix\
    \ = join(value(a ^ 1), suffix);\n        }\n    }\n    result.vertices.reserve(n);\n\
    \    for (int v = 0; v < n; ++v) {\n        const M& acc = std::as_const(all)[v];\n\
    \        result.vertices.push_back(finish(v, acc));\n    }\n    return result;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/RerootMessages.hpp
  requiredBy:
  - tests/reroot_messages.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-tree-path-composite-sum.test.cpp
documentation_of: daily/tree/RerootMessages.hpp
layout: document
title: "\u9806\u5E8F\u3092\u4FDD\u3064\u68EE\u306E\u5168\u65B9\u4F4D\u6728 DP"
---

無向森と、結合・送信・答えの規則に対して、各辺を両方向に流れるメッセージと、各頂点の集約結果を求める。
各頂点の集約順は、入力した辺の添字の昇順です。根を変えても順序を回転しないので、
連結文字列や写像合成のような非可換な結合を扱えます。

## API

`eez::daily::reroot_messages(n, edges, identity, combine, send, finish)` を呼び出します。
`edges` は 0-index の端点対の `std::span<const std::pair<int,int>>` です。
空の森・孤立点・非連結を扱えます。範囲外の端点は `std::out_of_range`、
負の頂点数や閉路を含む入力（自己ループ・平行辺を含む）は `std::invalid_argument`。森として辺数が多すぎる場合は端点より先に拒否する。

- `combine(left, right)`：コピー構築・代入が可能なモノイド値 M を順に結合する。結合律と単位元だけを仮定します。
- `send(edge_id, from, to, acc_without_to)`：from に届くメッセージのうち、
  to から来た1本だけを除いて集約した値から、from→to のメッセージ M を作ります。
- `finish(v, acc_all)`：v に届く全メッセージを集約した値から、頂点 v の答えを作ります。
  戻り型は M と異なってもよい。結果の型は戻り値を値型にしたもので、参照を返す場合も結果にはその値を保存する。孤立点に渡す値は単位元。
- 結果の `vertices[v]` に各頂点の答え、`messages[i][0]` に入力辺 i の左端→右端、
  `messages[i][1]` に右端→左端のメッセージが入ります。

コールバックに渡すモノイド値は読み取り専用。内部の一時値を参照することがあるため、呼び出し後まで参照を保持しない。`finish` は頂点番号の昇順に呼ぶが、`send` の呼び出し順を答えの計算に使わない。逆元やデフォルト構築は不要です。

```cpp
#include "daily/tree/RerootMessages.hpp"
#include <cassert>
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

int main() {
    const std::vector<std::pair<int, int>> edges{ {0, 1}, {1, 2} };
    const auto result = eez::daily::reroot_messages(4, edges, 0, std::plus<>(),
        [](std::size_t, int, int, int others) { return others + 1; },
        [](int, int others) { return others + 1; });
    assert((result.vertices == std::vector<int>{3, 3, 3, 1}));
    assert(result.messages[0][0] == 1 && result.messages[0][1] == 2);
}
```

## 計算量

まず子から親への値を計算し、次に親から子への値を計算します。
各頂点で前からの累積と後ろからの累積を保つため、送り先の辺を除いても元の順序を維持できます。
時間・領域は $O(N+M)$（頂点数 $N$、辺数 $M$、値のコピーと各コールバックを 1 回 $O(1)$ とした場合）。
`send` は辺ごとに2回、`finish` は頂点ごとに1回だけ呼び出します。探索に再帰は不要です。

検証：[Tree Path Composite Sum](https://judge.yosupo.jp/problem/tree_path_composite_sum)。
非可換な順序・両方向の出力は別の小規模オラクルで検証します。
