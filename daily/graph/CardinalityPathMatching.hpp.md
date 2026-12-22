---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/cardinality_path_matching.cpp
    title: tests/cardinality_path_matching.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/CardinalityPathMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CardinalityPathMatching.hpp
  bundledCode: "#line 2 \"daily/graph/CardinalityPathMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/CardinalityPathMatching.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nenum class MatchingTopology { path,\
    \ cycle };\nenum class MatchingObjective { maximum, minimum };\n\nnamespace cardinality_matching_detail\
    \ {\ninline std::vector<long long> path(std::span<const long long> w,\n      \
    \                             MatchingObjective objective) {\n    using W = long\
    \ long;\n    const int n = int(w.size());\n    std::vector<W> value(n);\n    std::vector<int>\
    \ prev(n), next(n);\n    std::vector<bool> live(n, true);\n    using Item = std::pair<W,int>;\n\
    \    std::vector<Item> items;\n    items.reserve(n);\n    for (int i = 0; i <\
    \ n; ++i) {\n        prev[i] = i - 1;\n        next[i] = i + 1 == n ? -1 : i +\
    \ 1;\n        value[i] = objective == MatchingObjective::maximum ? w[i] : -w[i];\n\
    \        items.emplace_back(value[i], i);\n    }\n    std::priority_queue<Item>\
    \ heap(std::less<Item>{}, std::move(items));\n    std::vector<W> result{0};\n\
    \    W sum = 0;\n    while (!heap.empty()) {\n        auto [cost, i] = heap.top();\n\
    \        heap.pop();\n        if (!live[i] || value[i] != cost) continue;\n  \
    \      sum += cost;\n        result.push_back(objective == MatchingObjective::maximum\
    \ ? sum : -sum);\n        int l = prev[i], r = next[i];\n        int a = l ==\
    \ -1 ? -1 : prev[l], b = r == -1 ? -1 : next[r];\n        if (l != -1) live[l]\
    \ = false;\n        if (r != -1) live[r] = false;\n        if (l == -1 || r ==\
    \ -1) {\n            live[i] = false;\n            if (a != -1) next[a] = b;\n\
    \            if (b != -1) prev[b] = a;\n        } else {\n            // Replace\
    \ consecutive (l,i,r) by one marginal representing\n            // the extra gain\
    \ of choosing l and r instead of i.\n            value[i] = value[l] + value[r]\
    \ - cost;\n            prev[i] = a;\n            next[i] = b;\n            if\
    \ (a != -1) next[a] = i;\n            if (b != -1) prev[b] = i;\n            heap.emplace(value[i],\
    \ i);\n        }\n    }\n    return result;\n}\n} // namespace cardinality_matching_detail\n\
    \n// result[k] is the optimum for choosing exactly k non-adjacent positions.\n\
    // A cycle also forbids choosing both endpoints when size >= 2.\n// The sum of\
    \ the absolute input weights must fit in long long.\ninline std::vector<long long>\
    \ cardinality_path_matching(\n    std::span<const long long> weights,\n    MatchingTopology\
    \ topology = MatchingTopology::path,\n    MatchingObjective objective = MatchingObjective::maximum)\
    \ {\n    using W = long long;\n    constexpr W max = std::numeric_limits<W>::max();\n\
    \    if (weights.size() > std::size_t(std::numeric_limits<int>::max()))\n    \
    \    throw std::length_error(\"too many matching positions\");\n    W bound =\
    \ 0;\n    for (W w : weights) {\n        if (w < -(max-bound) || w > max-bound)\n\
    \            throw std::overflow_error(\"matching weight bound\");\n        bound\
    \ += w < 0 ? -w : w;\n    }\n    using cardinality_matching_detail::path;\n  \
    \  const auto n = weights.size();\n    if (topology == MatchingTopology::path\
    \ || n < 2)\n        return path(weights, objective);\n    auto result = path(weights.subspan(1),\
    \ objective);\n    auto inner = path(weights.subspan(2, n > 2 ? n-3 : 0), objective);\n\
    \    for (std::size_t k = 0; k < inner.size(); ++k) {\n        W candidate = weights[0]\
    \ + inner[k];\n        if (k + 1 == result.size()) result.push_back(candidate);\n\
    \        else if (objective == MatchingObjective::maximum)\n            result[k+1]\
    \ = std::max(result[k+1], candidate);\n        else result[k+1] = std::min(result[k+1],\
    \ candidate);\n    }\n    return result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CardinalityPathMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/CardinalityPathMatching.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <limits>\n\
    #include <queue>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nenum class MatchingTopology { path,\
    \ cycle };\nenum class MatchingObjective { maximum, minimum };\n\nnamespace cardinality_matching_detail\
    \ {\ninline std::vector<long long> path(std::span<const long long> w,\n      \
    \                             MatchingObjective objective) {\n    using W = long\
    \ long;\n    const int n = int(w.size());\n    std::vector<W> value(n);\n    std::vector<int>\
    \ prev(n), next(n);\n    std::vector<bool> live(n, true);\n    using Item = std::pair<W,int>;\n\
    \    std::vector<Item> items;\n    items.reserve(n);\n    for (int i = 0; i <\
    \ n; ++i) {\n        prev[i] = i - 1;\n        next[i] = i + 1 == n ? -1 : i +\
    \ 1;\n        value[i] = objective == MatchingObjective::maximum ? w[i] : -w[i];\n\
    \        items.emplace_back(value[i], i);\n    }\n    std::priority_queue<Item>\
    \ heap(std::less<Item>{}, std::move(items));\n    std::vector<W> result{0};\n\
    \    W sum = 0;\n    while (!heap.empty()) {\n        auto [cost, i] = heap.top();\n\
    \        heap.pop();\n        if (!live[i] || value[i] != cost) continue;\n  \
    \      sum += cost;\n        result.push_back(objective == MatchingObjective::maximum\
    \ ? sum : -sum);\n        int l = prev[i], r = next[i];\n        int a = l ==\
    \ -1 ? -1 : prev[l], b = r == -1 ? -1 : next[r];\n        if (l != -1) live[l]\
    \ = false;\n        if (r != -1) live[r] = false;\n        if (l == -1 || r ==\
    \ -1) {\n            live[i] = false;\n            if (a != -1) next[a] = b;\n\
    \            if (b != -1) prev[b] = a;\n        } else {\n            // Replace\
    \ consecutive (l,i,r) by one marginal representing\n            // the extra gain\
    \ of choosing l and r instead of i.\n            value[i] = value[l] + value[r]\
    \ - cost;\n            prev[i] = a;\n            next[i] = b;\n            if\
    \ (a != -1) next[a] = i;\n            if (b != -1) prev[b] = i;\n            heap.emplace(value[i],\
    \ i);\n        }\n    }\n    return result;\n}\n} // namespace cardinality_matching_detail\n\
    \n// result[k] is the optimum for choosing exactly k non-adjacent positions.\n\
    // A cycle also forbids choosing both endpoints when size >= 2.\n// The sum of\
    \ the absolute input weights must fit in long long.\ninline std::vector<long long>\
    \ cardinality_path_matching(\n    std::span<const long long> weights,\n    MatchingTopology\
    \ topology = MatchingTopology::path,\n    MatchingObjective objective = MatchingObjective::maximum)\
    \ {\n    using W = long long;\n    constexpr W max = std::numeric_limits<W>::max();\n\
    \    if (weights.size() > std::size_t(std::numeric_limits<int>::max()))\n    \
    \    throw std::length_error(\"too many matching positions\");\n    W bound =\
    \ 0;\n    for (W w : weights) {\n        if (w < -(max-bound) || w > max-bound)\n\
    \            throw std::overflow_error(\"matching weight bound\");\n        bound\
    \ += w < 0 ? -w : w;\n    }\n    using cardinality_matching_detail::path;\n  \
    \  const auto n = weights.size();\n    if (topology == MatchingTopology::path\
    \ || n < 2)\n        return path(weights, objective);\n    auto result = path(weights.subspan(1),\
    \ objective);\n    auto inner = path(weights.subspan(2, n > 2 ? n-3 : 0), objective);\n\
    \    for (std::size_t k = 0; k < inner.size(); ++k) {\n        W candidate = weights[0]\
    \ + inner[k];\n        if (k + 1 == result.size()) result.push_back(candidate);\n\
    \        else if (objective == MatchingObjective::maximum)\n            result[k+1]\
    \ = std::max(result[k+1], candidate);\n        else result[k+1] = std::min(result[k+1],\
    \ candidate);\n    }\n    return result;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/CardinalityPathMatching.hpp
  requiredBy:
  - tests/cardinality_path_matching.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/CardinalityPathMatching.hpp
layout: document
title: "\u30D1\u30B9\u30FB\u30B5\u30A4\u30AF\u30EB\u306E\u500B\u6570\u5225\u6700\u9069\
  \u30DE\u30C3\u30C1\u30F3\u30B0 (CardinalityPathMatching)"
---

辺重み付きのパスまたはサイクルに対し、頂点を共有しない辺をちょうど $k$ 本選んだときの重み和の最大値または最小値を、実現可能なすべての $k$ について求める。
入力は経路または環をたどる順の辺重み。端点番号の配列は渡さない。数列から隣り合わない位置をちょうど $k$ 個選ぶ問題にも使える。

たとえば、時間順に並ぶ作業のうち同時に採用できないのが隣同士だけなら、
採用枠がいくつの場合でも使える最適値の表を 1 回の計算で作れます。

```cpp
#include "daily/graph/CardinalityPathMatching.hpp"

int main() {
    using namespace eez::daily;
    std::vector<long long> weights{6, 10, 6};
    auto best = cardinality_path_matching(weights); // {0, 10, 12}
    auto ring = cardinality_path_matching(weights, MatchingTopology::cycle);
    auto low = cardinality_path_matching(weights, MatchingTopology::path,
                                         MatchingObjective::minimum);
    return best != std::vector<long long>{0, 10, 12}
        || ring != std::vector<long long>{0, 10} || low[1] != 6;
}
```

## API

```text
std::vector<long long> cardinality_path_matching(
    std::span<const long long> weights,
    MatchingTopology topology = MatchingTopology::path,
    MatchingObjective objective = MatchingObjective::maximum);
```

名前空間は `eez::daily`。上記の関数宣言は説明用です。
`objective` は `maximum` または `minimum`、`topology` は `path` または `cycle`。
サイクルでは 2 要素以上のときだけ、先頭と末尾を隣り合うものとみなします。
1 要素ならどちらでもその要素を選べます。自己ループを選ぶ意味ではありません。

結果の `result[k]` は、ちょうど $k$ 個選んだときの最適値。高々 $k$ 個ではなく、負の重みがある最大化などでは結果表が単調とは限らない。
`result[0]` は常に 0。N 要素のパスでは `ceil(N/2)` 個まで、
2 要素以上のサイクルでは `floor(N/2)` 個まで結果を返します。
空列の結果は最大化・最小化とも `{0}`。選べない個数は配列に入らず、位置は復元しない。

負の重みや同じ重みを含められます。
全要素の絶対値の合計が `LLONG_MAX` を超える場合は `std::overflow_error` を送出します。
絶対値を符号付き64ビットに表せない `LLONG_MIN` は単独でもその範囲を外れる。
要素数が `int` の上限を超える場合は `std::length_error` を送出します。

## 仕組みと計算量

最大化では、現在の候補のうち重み最大の位置をヒープから取ります。
最適解でその左右のうち片方だけを選んでいるなら、
最大の位置に置き換えても選択数は変わらず、重みは減りません。
中央も両隣も選ばない非空の最適解では、選んだ位置を一つ中央に置き換えても、個数は同じで重みは減らない。

したがって、最大の位置を取る場合と、両隣をまとめて取る場合だけを考えます。
最大の位置の重みを答えに加え、両隣があるときは 3 位置を仮の 1 位置に縮めます。
仮の重みを「両隣の重みの和 − 最大の位置の重み」にすれば、
この仮の位置を選ぶことが、中央の 1 個を両隣の 2 個に置き換える操作に対応します。
最小化は符号を反転して処理し、サイクルは先頭を選ぶかどうかでパスに分けます。

要素数 $N\ge2$ に対して時間 $$O(N\log N)$$、領域 $$O(N)$$。$N\le1$ は定数時間・領域。C++20 で動作し、AVX2 は不要です。
