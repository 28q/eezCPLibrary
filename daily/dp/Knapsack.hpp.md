---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dp_toolkit.cpp
    title: tests/daily_dp_toolkit.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/Knapsack.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/Knapsack.hpp
  bundledCode: "#line 2 \"daily/dp/Knapsack.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/Knapsack.hpp.html\n\
    #include <cstddef>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct KnapsackItem { int weight; long long value; };\n\
    struct KnapsackResult {\n    long long value;\n    std::vector<int> multiplicities;\n\
    };\n\n// At most capacity; the empty choice is allowed. All item weights must\
    \ be positive.\ninline KnapsackResult knapsack(const std::vector<KnapsackItem>&\
    \ items, int capacity, bool unbounded = false) {\n    if (capacity < 0) throw\
    \ std::invalid_argument(\"knapsack capacity\");\n    if (!std::in_range<std::size_t>(capacity)\
    \ || static_cast<std::size_t>(capacity) >= std::vector<long long>{}.max_size())\n\
    \        throw std::length_error(\"knapsack table\");\n    const auto width =\
    \ std::size_t(capacity) + 1;\n    std::vector<long long> dp(width);\n    std::vector<std::vector<bool>>\
    \ chosen(items.size(), std::vector<bool>(width));\n    for (std::size_t i = 0;\
    \ i < items.size(); ++i) {\n        const auto [w, value] = items[i];\n      \
    \  if (w <= 0) throw std::invalid_argument(\"knapsack weight\");\n        if (w\
    \ > capacity || value <= 0) continue;\n        auto update = [&](std::size_t c)\
    \ {\n            const auto cand = dp[c - w] + value;\n            if (cand >\
    \ dp[c]) dp[c] = cand, chosen[i][c] = true;\n        };\n        if (unbounded)\
    \ for (auto c = std::size_t(w); c < width; ++c) update(c);\n        else for (auto\
    \ c = width; c-- > std::size_t(w);) update(c);\n    }\n    KnapsackResult result{dp[capacity],\
    \ std::vector<int>(items.size())};\n    int c = capacity;\n    for (auto i = items.size();\
    \ i-- > 0;)\n        while (chosen[i][c]) {\n            ++result.multiplicities[i];\n\
    \            c -= items[i].weight;\n            if (!unbounded) break;\n     \
    \   }\n    return result;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/Knapsack.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/Knapsack.hpp.html\n#include <cstddef>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct KnapsackItem { int weight; long long value; };\nstruct KnapsackResult\
    \ {\n    long long value;\n    std::vector<int> multiplicities;\n};\n\n// At most\
    \ capacity; the empty choice is allowed. All item weights must be positive.\n\
    inline KnapsackResult knapsack(const std::vector<KnapsackItem>& items, int capacity,\
    \ bool unbounded = false) {\n    if (capacity < 0) throw std::invalid_argument(\"\
    knapsack capacity\");\n    if (!std::in_range<std::size_t>(capacity) || static_cast<std::size_t>(capacity)\
    \ >= std::vector<long long>{}.max_size())\n        throw std::length_error(\"\
    knapsack table\");\n    const auto width = std::size_t(capacity) + 1;\n    std::vector<long\
    \ long> dp(width);\n    std::vector<std::vector<bool>> chosen(items.size(), std::vector<bool>(width));\n\
    \    for (std::size_t i = 0; i < items.size(); ++i) {\n        const auto [w,\
    \ value] = items[i];\n        if (w <= 0) throw std::invalid_argument(\"knapsack\
    \ weight\");\n        if (w > capacity || value <= 0) continue;\n        auto\
    \ update = [&](std::size_t c) {\n            const auto cand = dp[c - w] + value;\n\
    \            if (cand > dp[c]) dp[c] = cand, chosen[i][c] = true;\n        };\n\
    \        if (unbounded) for (auto c = std::size_t(w); c < width; ++c) update(c);\n\
    \        else for (auto c = width; c-- > std::size_t(w);) update(c);\n    }\n\
    \    KnapsackResult result{dp[capacity], std::vector<int>(items.size())};\n  \
    \  int c = capacity;\n    for (auto i = items.size(); i-- > 0;)\n        while\
    \ (chosen[i][c]) {\n            ++result.multiplicities[i];\n            c -=\
    \ items[i].weight;\n            if (!unbounded) break;\n        }\n    return\
    \ result;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/Knapsack.hpp
  requiredBy:
  - tests/daily_dp_toolkit.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/Knapsack.hpp
layout: document
title: "\u5BB9\u91CF\u5236\u7D04\u4ED8\u304D\u30CA\u30C3\u30D7\u30B5\u30C3\u30AF"
---

重さと価値を持つ品物の列と容量に対して、合計重量が容量以下になる選び方の最大価値と、品物ごとの採用個数を求める。

## API

- `eez::daily::knapsack(items, capacity, unbounded=false)`：`KnapsackItem{weight,value}` の列を渡す。既定では各品物を高々1個、`true` なら何個でも選べる。
- 結果の `value` は最大価値、`multiplicities[i]` は品物 $i$ の採用個数。

## 制約（適用条件）

- 容量 $W\geq0$、各品物の重さは正整数。範囲外の容量・重さには `invalid_argument`。空の選び方を許し、価値0以下の品物は選ばない。
- 実現可能な価値の和は符号付き64ビット整数に収まるとする。

## 計算量

品物数 $N$、容量 $W$ に対し、$N,W\ge1$ なら時間 $O(NW)$。追加領域は $O(N+W)$ 語と、復元表の $O(NW)$ ビット。
$W=0$ では $O(N)$、$N=0$ では $O(W)$ 時間。両方0のときは定数時間。

## 使用例

~~~cpp
#include "daily/dp/Knapsack.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<KnapsackItem> items{ {2, 3}, {3, 4}};
    const auto one = knapsack(items, 4);
    const auto many = knapsack(items, 4, true);
    assert(one.value == 4 && one.multiplicities[1] == 1);
    assert(many.value == 6 && many.multiplicities[0] == 2);
}
~~~
