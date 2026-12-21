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
    - https://28q.github.io/eezCPLibrary/daily/dp/MinimaxSequencePartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MinimaxSequencePartition.hpp
  bundledCode: "#line 2 \"daily/dp/MinimaxSequencePartition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/dp/MinimaxSequencePartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct MinimaxSequencePartitionResult\
    \ {\n    std::uint64_t maximum_sum;\n    std::vector<std::size_t> cuts; // includes\
    \ 0 and N\n};\n\ninline MinimaxSequencePartitionResult minimax_sequence_partition(\n\
    \    std::span<const std::uint64_t> a, std::size_t k) {\n    const auto n = a.size();\n\
    \    if (k > n || (!k && n)) throw std::invalid_argument(\"minimax partition count\"\
    );\n    if (!n) return {0, {0}};\n    auto lo = *std::max_element(a.begin(), a.end());\n\
    \    const auto feasible = [&](std::uint64_t cap) {\n        std::size_t groups\
    \ = 1;\n        std::uint64_t sum = 0;\n        for (auto x : a) {\n         \
    \   if (x > cap) return false;\n            if (x > cap - sum) {\n           \
    \     if (++groups > k) return false;\n                sum = 0;\n            }\n\
    \            sum += x;\n        }\n        return true;\n    };\n    constexpr\
    \ auto limit = std::numeric_limits<std::uint64_t>::max();\n    std::uint64_t hi\
    \ = 0;\n    for (auto x : a) {\n        if (x > limit - hi) { hi = limit; break;\
    \ }\n        hi += x;\n    }\n    if (!feasible(hi)) throw std::overflow_error(\"\
    minimax partition sum\");\n    while (lo < hi) {\n        const auto mid = std::midpoint(lo,\
    \ hi);\n        if (feasible(mid)) hi = mid;\n        else lo = mid + 1;\n   \
    \ }\n\n    // Split as late as possible unless the suffix needs singleton groups.\n\
    \    std::vector<std::size_t> cuts{0};\n    std::uint64_t sum = 0;\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        if (a[i] > lo - sum || (cuts.size() < k && k -\
    \ cuts.size() == n - i)) {\n            cuts.push_back(i);\n            sum =\
    \ 0;\n        }\n        sum += a[i];\n    }\n    cuts.push_back(n);\n    return\
    \ {lo, std::move(cuts)};\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/MinimaxSequencePartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/dp/MinimaxSequencePartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct MinimaxSequencePartitionResult\
    \ {\n    std::uint64_t maximum_sum;\n    std::vector<std::size_t> cuts; // includes\
    \ 0 and N\n};\n\ninline MinimaxSequencePartitionResult minimax_sequence_partition(\n\
    \    std::span<const std::uint64_t> a, std::size_t k) {\n    const auto n = a.size();\n\
    \    if (k > n || (!k && n)) throw std::invalid_argument(\"minimax partition count\"\
    );\n    if (!n) return {0, {0}};\n    auto lo = *std::max_element(a.begin(), a.end());\n\
    \    const auto feasible = [&](std::uint64_t cap) {\n        std::size_t groups\
    \ = 1;\n        std::uint64_t sum = 0;\n        for (auto x : a) {\n         \
    \   if (x > cap) return false;\n            if (x > cap - sum) {\n           \
    \     if (++groups > k) return false;\n                sum = 0;\n            }\n\
    \            sum += x;\n        }\n        return true;\n    };\n    constexpr\
    \ auto limit = std::numeric_limits<std::uint64_t>::max();\n    std::uint64_t hi\
    \ = 0;\n    for (auto x : a) {\n        if (x > limit - hi) { hi = limit; break;\
    \ }\n        hi += x;\n    }\n    if (!feasible(hi)) throw std::overflow_error(\"\
    minimax partition sum\");\n    while (lo < hi) {\n        const auto mid = std::midpoint(lo,\
    \ hi);\n        if (feasible(mid)) hi = mid;\n        else lo = mid + 1;\n   \
    \ }\n\n    // Split as late as possible unless the suffix needs singleton groups.\n\
    \    std::vector<std::size_t> cuts{0};\n    std::uint64_t sum = 0;\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        if (a[i] > lo - sum || (cuts.size() < k && k -\
    \ cuts.size() == n - i)) {\n            cuts.push_back(i);\n            sum =\
    \ 0;\n        }\n        sum += a[i];\n    }\n    cuts.push_back(n);\n    return\
    \ {lo, std::move(cuts)};\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/dp/MinimaxSequencePartition.hpp
  requiredBy:
  - tests/daily_partition_and_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/dp/MinimaxSequencePartition.hpp
layout: document
title: "\u533A\u9593\u548C\u306E\u6700\u5927\u5024\u3092\u6700\u5C0F\u5316\u3059\u308B\
  \u5206\u5272"
---

非負整数列と分割数 $K$ に対して、列を $K$ 個の非空連続区間に分け、区間和の最大値を最小化する。

## API

- `eez::daily::minimax_sequence_partition(a,k)`：入力は `std::span<const std::uint64_t>`。`maximum_sum` に最小値、`cuts` に $0,N$ を含む昇順の区切り位置を返す。隣接する位置で半開区間を表す。
- 空列には $K=0$ を指定し、最大和0と区切り `{0}` を返す。最適値が符号なし64ビットに収まらない場合は `std::overflow_error`（列全体の和があふれても、答えが収まる場合は求められる）。

## 制約（適用条件）

- 空でない列は $1\le K\le N$（不正な $K$ は `std::invalid_argument`）。各区間和ではなく、その最大値を最小化する。非負なので、容量内で高々 $K$ 区間に分けられれば細分してちょうど $K$ 区間にできる。
- $U$ を「列全体の和」と「符号なし64ビットの最大値」の小さい方とし、$U\ge2$ で時間 $O(N\log U)$。1回の容量判定は $O(N)$ で、二分探索は高々64段。$U\le1$ では時間 $O(N)$。結果領域は $O(K)$、結果を除く作業領域は $O(1)$。
