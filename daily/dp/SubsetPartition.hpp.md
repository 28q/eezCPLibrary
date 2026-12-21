---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_partition_and_order.cpp
    title: tests/daily_partition_and_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/dp/SubsetPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/SubsetPartition.hpp
  bundledCode: "#line 2 \"daily/dp/SubsetPartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/SubsetPartition.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct SubsetPartitionResult {\n\
    \    long long cost;\n    std::vector<std::size_t> blocks;\n};\n\n// block_cost(mask)\
    \ returns optional<long long>; nullopt forbids the block.\ntemplate<class Cost>\n\
    std::optional<SubsetPartitionResult> subset_partition(int n, Cost block_cost)\
    \ {\n    if (n < 0 || n > 20) throw std::invalid_argument(\"subset partition size\"\
    );\n    const auto size = std::size_t{1} << n;\n    std::vector<std::optional<long\
    \ long>> cost(size), dp(size);\n    std::vector<std::size_t> choice(size);\n \
    \   for (std::size_t s = 1; s < size; ++s) cost[s] = block_cost(s);\n    dp[0]\
    \ = 0;\n    for (std::size_t s = 1; s < size; ++s) {\n        const auto first\
    \ = s & (std::size_t{0} - s);\n        const auto rest = s ^ first;\n        for\
    \ (auto t = rest;; t = (t - 1) & rest) {\n            const auto b = t | first;\n\
    \            if (cost[b] && dp[s ^ b]) {\n                const auto x = *cost[b],\
    \ y = *dp[s ^ b];\n                if ((x > 0 && y > std::numeric_limits<long\
    \ long>::max() - x) ||\n                    (x < 0 && y < std::numeric_limits<long\
    \ long>::min() - x))\n                    throw std::overflow_error(\"subset partition\
    \ cost\");\n                const auto z = x + y;\n                if (!dp[s]\
    \ || z < *dp[s]) {\n                    dp[s] = z;\n                    choice[s]\
    \ = b;\n                }\n            }\n            if (!t) break;\n       \
    \ }\n    }\n    if (!dp.back()) return std::nullopt;\n    SubsetPartitionResult\
    \ result{*dp.back(), {}};\n    for (auto s = size - 1; s; s ^= choice[s]) result.blocks.push_back(choice[s]);\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/SubsetPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/SubsetPartition.hpp.html\n#include\
    \ <cstddef>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\n\nstruct SubsetPartitionResult {\n    long\
    \ long cost;\n    std::vector<std::size_t> blocks;\n};\n\n// block_cost(mask)\
    \ returns optional<long long>; nullopt forbids the block.\ntemplate<class Cost>\n\
    std::optional<SubsetPartitionResult> subset_partition(int n, Cost block_cost)\
    \ {\n    if (n < 0 || n > 20) throw std::invalid_argument(\"subset partition size\"\
    );\n    const auto size = std::size_t{1} << n;\n    std::vector<std::optional<long\
    \ long>> cost(size), dp(size);\n    std::vector<std::size_t> choice(size);\n \
    \   for (std::size_t s = 1; s < size; ++s) cost[s] = block_cost(s);\n    dp[0]\
    \ = 0;\n    for (std::size_t s = 1; s < size; ++s) {\n        const auto first\
    \ = s & (std::size_t{0} - s);\n        const auto rest = s ^ first;\n        for\
    \ (auto t = rest;; t = (t - 1) & rest) {\n            const auto b = t | first;\n\
    \            if (cost[b] && dp[s ^ b]) {\n                const auto x = *cost[b],\
    \ y = *dp[s ^ b];\n                if ((x > 0 && y > std::numeric_limits<long\
    \ long>::max() - x) ||\n                    (x < 0 && y < std::numeric_limits<long\
    \ long>::min() - x))\n                    throw std::overflow_error(\"subset partition\
    \ cost\");\n                const auto z = x + y;\n                if (!dp[s]\
    \ || z < *dp[s]) {\n                    dp[s] = z;\n                    choice[s]\
    \ = b;\n                }\n            }\n            if (!t) break;\n       \
    \ }\n    }\n    if (!dp.back()) return std::nullopt;\n    SubsetPartitionResult\
    \ result{*dp.back(), {}};\n    for (auto s = size - 1; s; s ^= choice[s]) result.blocks.push_back(choice[s]);\n\
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/SubsetPartition.hpp
  requiredBy:
  - tests/daily_partition_and_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/SubsetPartition.hpp
layout: document
title: "\u90E8\u5206\u96C6\u5408\u306E\u6700\u5C0F\u8CBB\u7528\u5206\u5272"
---

各非空部分集合の費用が与えられる。全要素を重複のないブロックに分け、費用総和が最小となる分割を求める。

## API

- `subset_partition(n, block_cost)`：要素 $i$ をマスクの第 $i$ ビットで表す。`block_cost(mask)` は `optional<long long>` の費用を返し、`std::nullopt` でブロックを禁止できる。
  この関数は空でないマスクごとに1回だけ呼ばれ、空マスクでは呼ばれない。
- 結果の `cost` は最小費用、`blocks` はブロックのマスク。分割不能なら `nullopt`。空集合の費用は $0$ で `blocks` は空。

## 制約（適用条件）

- $0\leq N\leq20$。範囲外なら `std::invalid_argument`。負の費用を許す。
  最適解に選ばれない候補でも、計算した部分和が `long long` の範囲を超えれば `std::overflow_error`。計算量のため、全ブロックが許されるときは $N$ が小さい場合に限る。
- 費用関数が $O(1)$ なら時間 $O(3^N)$、空間 $O(2^N)$。
