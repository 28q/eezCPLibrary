---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dp_optimization.cpp
    title: tests/daily_dp_optimization.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/BoundedKnapsack.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/BoundedKnapsack.hpp
  bundledCode: "#line 2 \"daily/dp/BoundedKnapsack.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/BoundedKnapsack.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <deque>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct BoundedKnapsackItem\
    \ { int weight, count; long long value; };\n\n// Maximum value for every upper-bound\
    \ capacity, with an empty choice allowed.\ninline std::vector<long long> bounded_knapsack(const\
    \ std::vector<BoundedKnapsackItem>& items, int capacity) {\n    if (capacity <\
    \ 0) throw std::invalid_argument(\"bounded knapsack capacity\");\n    std::vector<long\
    \ long> dp;\n    if (!std::in_range<std::size_t>(capacity) || static_cast<std::size_t>(capacity)\
    \ >= dp.max_size())\n        throw std::length_error(\"bounded knapsack capacity\"\
    );\n    const auto c = static_cast<std::size_t>(capacity);\n    dp.resize(c +\
    \ 1);\n    long long bonus = 0;\n    for (auto [weight, count, value] : items)\
    \ {\n        if (weight < 0 || count < 0) throw std::invalid_argument(\"bounded\
    \ knapsack item\");\n        if (count == 0 || value <= 0 || weight > capacity)\
    \ continue;\n        if (weight == 0) {\n            bonus += value * count;\n\
    \            continue;\n        }\n        const auto w = static_cast<std::size_t>(weight);\n\
    \        const auto limit = static_cast<std::size_t>(std::min(count, capacity));\n\
    \        std::deque<std::pair<std::size_t, long long>> q;\n        for (std::size_t\
    \ r = 0; r < w; ++r) {\n            q.clear();\n            for (std::size_t t\
    \ = 0; t <= (c - r) / w; ++t) {\n                const auto j = r + t * w;\n \
    \               while (!q.empty() && t - q.front().first > limit) q.pop_front();\n\
    \                const auto evaluate = [&](const auto& e) {\n                \
    \    return e.second + value * static_cast<long long>(t - e.first);\n        \
    \        };\n                while (!q.empty() && evaluate(q.back()) <= dp[j])\
    \ q.pop_back();\n                q.emplace_back(t, dp[j]);\n                dp[j]\
    \ = evaluate(q.front());\n            }\n        }\n    }\n    for (auto& d :\
    \ dp) d += bonus;\n    return dp;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/BoundedKnapsack.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/BoundedKnapsack.hpp.html\n#include\
    \ <algorithm>\n#include <cstddef>\n#include <deque>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct BoundedKnapsackItem\
    \ { int weight, count; long long value; };\n\n// Maximum value for every upper-bound\
    \ capacity, with an empty choice allowed.\ninline std::vector<long long> bounded_knapsack(const\
    \ std::vector<BoundedKnapsackItem>& items, int capacity) {\n    if (capacity <\
    \ 0) throw std::invalid_argument(\"bounded knapsack capacity\");\n    std::vector<long\
    \ long> dp;\n    if (!std::in_range<std::size_t>(capacity) || static_cast<std::size_t>(capacity)\
    \ >= dp.max_size())\n        throw std::length_error(\"bounded knapsack capacity\"\
    );\n    const auto c = static_cast<std::size_t>(capacity);\n    dp.resize(c +\
    \ 1);\n    long long bonus = 0;\n    for (auto [weight, count, value] : items)\
    \ {\n        if (weight < 0 || count < 0) throw std::invalid_argument(\"bounded\
    \ knapsack item\");\n        if (count == 0 || value <= 0 || weight > capacity)\
    \ continue;\n        if (weight == 0) {\n            bonus += value * count;\n\
    \            continue;\n        }\n        const auto w = static_cast<std::size_t>(weight);\n\
    \        const auto limit = static_cast<std::size_t>(std::min(count, capacity));\n\
    \        std::deque<std::pair<std::size_t, long long>> q;\n        for (std::size_t\
    \ r = 0; r < w; ++r) {\n            q.clear();\n            for (std::size_t t\
    \ = 0; t <= (c - r) / w; ++t) {\n                const auto j = r + t * w;\n \
    \               while (!q.empty() && t - q.front().first > limit) q.pop_front();\n\
    \                const auto evaluate = [&](const auto& e) {\n                \
    \    return e.second + value * static_cast<long long>(t - e.first);\n        \
    \        };\n                while (!q.empty() && evaluate(q.back()) <= dp[j])\
    \ q.pop_back();\n                q.emplace_back(t, dp[j]);\n                dp[j]\
    \ = evaluate(q.front());\n            }\n        }\n    }\n    for (auto& d :\
    \ dp) d += bonus;\n    return dp;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/BoundedKnapsack.hpp
  requiredBy:
  - tests/daily_dp_optimization.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/BoundedKnapsack.hpp
layout: document
title: "\u500B\u6570\u4E0A\u9650\u4ED8\u304D\u30CA\u30C3\u30D7\u30B5\u30C3\u30AF"
---

重さ・価値・個数上限を持つ品物の列と最大容量に対して、各容量以下で得られる最大価値の表を求める。

## API

- `eez::daily::bounded_knapsack(items, capacity)`：品物を `BoundedKnapsackItem{weight,count,value}` で与える。返り値の長さは $W+1$。添字 $c$ には合計重量が $c$ 以下の選び方の最大価値を格納する。空の選び方を許す。
- 重さ $0$ の品物も扱う。価値が正なら個数上限まで採用し、それ以外は選ばない。選択個数の復元はしない。

## 制約（適用条件）

- 重さ・個数上限・最大容量 $W$ は非負整数。価値は負でもよい。実現可能な価値の和は符号付き64ビットに収まること。容量・重さ・個数上限が負なら `invalid_argument`。

## 計算量

$N,W\geq1$ で時間 $O(NW)$、空間 $O(W)$。$W=0$ では品物を1回走査、$N=0$ では長さ $W+1$ のゼロ列のみ構築。

## 使用例

~~~cpp
#include "daily/dp/BoundedKnapsack.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<BoundedKnapsackItem> items{ {0, 2, 5}, {2, 1, 7}};
    assert((bounded_knapsack(items, 4) == std::vector<long long>{10, 10, 17, 17, 17}));
}
~~~
