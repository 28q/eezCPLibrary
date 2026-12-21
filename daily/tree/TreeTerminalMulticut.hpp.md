---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_tree_terminal_multicut.cpp
    title: tests/daily_tree_terminal_multicut.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreeTerminalMulticut.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeTerminalMulticut.hpp
  bundledCode: "#line 2 \"daily/tree/TreeTerminalMulticut.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreeTerminalMulticut.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <map>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct TerminalMulticutEdge { int u, v; long long\
    \ cost; };\nstruct TerminalMulticut { long long cost = 0; std::vector<std::size_t>\
    \ removed_edges; };\n\n// A label of -1 denotes a nonterminal. Terminals of one\
    \ label need not be connected.\ninline TerminalMulticut minimum_tree_terminal_multicut(\n\
    \    std::span<const int> labels, std::span<const TerminalMulticutEdge> edges)\
    \ {\n    if (labels.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"tree terminal multicut too large\");\n    const\
    \ int n = static_cast<int>(labels.size());\n    const long long inf = std::numeric_limits<long\
    \ long>::max();\n    long long total = 0;\n    std::vector<std::vector<std::pair<int,std::size_t>>>\
    \ neighbors(n);\n    for (std::size_t e = 0; e < edges.size(); ++e) {\n      \
    \  const auto [u,v,w] = edges[e];\n        if (u < 0 || u >= n || v < 0 || v >=\
    \ n)\n            throw std::out_of_range(\"tree terminal multicut endpoint\"\
    );\n        if (w < 0) throw std::invalid_argument(\"negative tree terminal multicut\
    \ cost\");\n        if (w >= inf - total) throw std::overflow_error(\"tree terminal\
    \ multicut cost sum\");\n        total += w;\n        neighbors[u].emplace_back(v,e);\n\
    \        neighbors[v].emplace_back(u,e);\n    }\n    std::map<int,int> distinct;\n\
    \    std::vector<int> label(n,-1), parent(n,-2), order, roots;\n    for (int v\
    \ = 0; v < n; ++v) {\n        const int x = labels[v];\n        if (x < -1) throw\
    \ std::invalid_argument(\"invalid tree terminal multicut label\");\n        if\
    \ (x >= 0) label[v] = distinct.try_emplace(x,static_cast<int>(distinct.size())).first->second;\n\
    \    }\n    const int k = static_cast<int>(std::max<std::size_t>(1,distinct.size()));\n\
    \    const auto width = static_cast<std::size_t>(k);\n    if (labels.size() >\
    \ std::vector<long long>().max_size()/width)\n        throw std::length_error(\"\
    tree terminal multicut table too large\");\n    std::vector<std::size_t> incoming(n,edges.size());\n\
    \    for (int root = 0; root < n; ++root) if (parent[root] == -2) {\n        parent[root]\
    \ = -1;\n        roots.push_back(root);\n        std::size_t i = order.size();\n\
    \        order.push_back(root);\n        while (i < order.size()) {\n        \
    \    const int u = order[i++];\n            for (auto [v,e] : neighbors[u]) if\
    \ (e != incoming[u]) {\n                if (parent[v] != -2) throw std::invalid_argument(\"\
    expected a forest\");\n                parent[v] = u;\n                incoming[v]\
    \ = e;\n                order.push_back(v);\n            }\n        }\n    }\n\
    \n    std::vector<long long> table(labels.size()*width), best(n);\n    std::vector<int>\
    \ best_label(n), chosen(n);\n    auto dp = [&](int u,int c) -> long long& { return\
    \ table[static_cast<std::size_t>(u)*width+c]; };\n    for (auto it = order.rbegin();\
    \ it != order.rend(); ++it) {\n        const int u = *it;\n        best[u] = inf;\n\
    \        for (int c = 0; c < k; ++c) {\n            long long value = label[u]\
    \ >= 0 && c != label[u] ? inf : 0;\n            if (value != inf) for (auto [v,e]\
    \ : neighbors[u]) if (parent[v] == u)\n                value += std::min(dp(v,c),best[v]+edges[e].cost);\n\
    \            dp(u,c) = value;\n            if (value < best[u]) { best[u] = value;\
    \ best_label[u] = c; }\n        }\n    }\n\n    TerminalMulticut answer;\n   \
    \ for (int v : roots) { answer.cost += best[v]; chosen[v] = best_label[v]; }\n\
    \    for (int v : order) if (parent[v] != -1) {\n        const int c = chosen[parent[v]];\n\
    \        const auto e = incoming[v];\n        if (dp(v,c) > best[v]+edges[e].cost)\
    \ {\n            chosen[v] = best_label[v];\n            answer.removed_edges.push_back(e);\n\
    \        } else {\n            chosen[v] = c;\n        }\n    }\n    return answer;\n\
    }\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeTerminalMulticut.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreeTerminalMulticut.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <map>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct TerminalMulticutEdge { int u, v; long long\
    \ cost; };\nstruct TerminalMulticut { long long cost = 0; std::vector<std::size_t>\
    \ removed_edges; };\n\n// A label of -1 denotes a nonterminal. Terminals of one\
    \ label need not be connected.\ninline TerminalMulticut minimum_tree_terminal_multicut(\n\
    \    std::span<const int> labels, std::span<const TerminalMulticutEdge> edges)\
    \ {\n    if (labels.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"tree terminal multicut too large\");\n    const\
    \ int n = static_cast<int>(labels.size());\n    const long long inf = std::numeric_limits<long\
    \ long>::max();\n    long long total = 0;\n    std::vector<std::vector<std::pair<int,std::size_t>>>\
    \ neighbors(n);\n    for (std::size_t e = 0; e < edges.size(); ++e) {\n      \
    \  const auto [u,v,w] = edges[e];\n        if (u < 0 || u >= n || v < 0 || v >=\
    \ n)\n            throw std::out_of_range(\"tree terminal multicut endpoint\"\
    );\n        if (w < 0) throw std::invalid_argument(\"negative tree terminal multicut\
    \ cost\");\n        if (w >= inf - total) throw std::overflow_error(\"tree terminal\
    \ multicut cost sum\");\n        total += w;\n        neighbors[u].emplace_back(v,e);\n\
    \        neighbors[v].emplace_back(u,e);\n    }\n    std::map<int,int> distinct;\n\
    \    std::vector<int> label(n,-1), parent(n,-2), order, roots;\n    for (int v\
    \ = 0; v < n; ++v) {\n        const int x = labels[v];\n        if (x < -1) throw\
    \ std::invalid_argument(\"invalid tree terminal multicut label\");\n        if\
    \ (x >= 0) label[v] = distinct.try_emplace(x,static_cast<int>(distinct.size())).first->second;\n\
    \    }\n    const int k = static_cast<int>(std::max<std::size_t>(1,distinct.size()));\n\
    \    const auto width = static_cast<std::size_t>(k);\n    if (labels.size() >\
    \ std::vector<long long>().max_size()/width)\n        throw std::length_error(\"\
    tree terminal multicut table too large\");\n    std::vector<std::size_t> incoming(n,edges.size());\n\
    \    for (int root = 0; root < n; ++root) if (parent[root] == -2) {\n        parent[root]\
    \ = -1;\n        roots.push_back(root);\n        std::size_t i = order.size();\n\
    \        order.push_back(root);\n        while (i < order.size()) {\n        \
    \    const int u = order[i++];\n            for (auto [v,e] : neighbors[u]) if\
    \ (e != incoming[u]) {\n                if (parent[v] != -2) throw std::invalid_argument(\"\
    expected a forest\");\n                parent[v] = u;\n                incoming[v]\
    \ = e;\n                order.push_back(v);\n            }\n        }\n    }\n\
    \n    std::vector<long long> table(labels.size()*width), best(n);\n    std::vector<int>\
    \ best_label(n), chosen(n);\n    auto dp = [&](int u,int c) -> long long& { return\
    \ table[static_cast<std::size_t>(u)*width+c]; };\n    for (auto it = order.rbegin();\
    \ it != order.rend(); ++it) {\n        const int u = *it;\n        best[u] = inf;\n\
    \        for (int c = 0; c < k; ++c) {\n            long long value = label[u]\
    \ >= 0 && c != label[u] ? inf : 0;\n            if (value != inf) for (auto [v,e]\
    \ : neighbors[u]) if (parent[v] == u)\n                value += std::min(dp(v,c),best[v]+edges[e].cost);\n\
    \            dp(u,c) = value;\n            if (value < best[u]) { best[u] = value;\
    \ best_label[u] = c; }\n        }\n    }\n\n    TerminalMulticut answer;\n   \
    \ for (int v : roots) { answer.cost += best[v]; chosen[v] = best_label[v]; }\n\
    \    for (int v : order) if (parent[v] != -1) {\n        const int c = chosen[parent[v]];\n\
    \        const auto e = incoming[v];\n        if (dp(v,c) > best[v]+edges[e].cost)\
    \ {\n            chosen[v] = best_label[v];\n            answer.removed_edges.push_back(e);\n\
    \        } else {\n            chosen[v] = c;\n        }\n    }\n    return answer;\n\
    }\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/tree/TreeTerminalMulticut.hpp
  requiredBy:
  - tests/daily_tree_terminal_multicut.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreeTerminalMulticut.hpp
layout: document
title: "\u68EE\u306E\u30E9\u30D9\u30EB\u4ED8\u304D\u7AEF\u70B9\u3092\u5206\u96E2\u3059\
  \u308B\u6700\u5C0F\u8FBA\u30AB\u30C3\u30C8 (TreeTerminalMulticut)"
---

森、各辺の削除費用、一部の頂点のラベルが与えられる。異なるラベルの頂点が同じ連結成分に残らないように、削除費用の総和が最小の辺集合を求める。

## 問題例

色付きと未着色の頂点が混在する木から辺を取り除き、各連結成分に高々 1 種類の色が残るようにする。同じ色の頂点は分かれてもよい。

## API

- `minimum_tree_terminal_multicut(labels, edges)`: `labels[v] == -1` は未指定、非負整数は端点ラベル。辺の費用は非負。
- `TerminalMulticut::cost` は最小費用、`removed_edges` は削除する辺の入力添字。列の並びは添字順とは限りません。複数の最適解があれば一つ返す。
- 異なるラベルのみ分離する。同じラベルを接続する必要はなく、孤立頂点や端点のない連結成分も許す。
- 入力は無向森。閉路や `-1` 未満のラベルは `std::invalid_argument`。全辺費用の合計が `LLONG_MAX - 1` を超えると `std::overflow_error`（切る必要がない辺も含む）。

## 計算量

時間 $O(NK)$、領域 $O(NK)$。
$N$ は頂点数、$K$ はラベル種類数と 1 の最大値。任意のラベル間コストを扱うのではなく、辺の削除費用だけを持つ場合に特化しています。 C++20、AVX2 不要です。

各部分木で根を含む成分のラベルごとの最小費用を求める。子ごとに、根のラベルを揃えて辺を残すか、辺を切って子側のラベルを自由に選ぶかを比較する。

```cpp
#include "daily/tree/TreeTerminalMulticut.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<int> labels{-1, 0, 1, 1};
        const std::vector<TerminalMulticutEdge> edges{ {0,1,6}, {0,2,4}, {0,3,4} };
        const auto a = minimum_tree_terminal_multicut(labels,edges);
        assert(a.cost == 6 && a.removed_edges == std::vector<std::size_t>{0});
}
```
