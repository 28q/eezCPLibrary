---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/algorithm/SortedPairSumIndex.hpp
    title: "\u4E8C\u5217\u304B\u3089\u4E00\u3064\u305A\u3064\u9078\u3076\u548C\u306E\
      \u9806\u4F4D\u3068\u500B\u6570"
  - icon: ':warning:'
    path: daily/algorithm/SubarraySumIndex.hpp
    title: "\u90E8\u5206\u914D\u5217\u306E\u548C\u306E\u500B\u6570\u30FB\u9806\u5E8F\
      \u7D71\u8A08"
  - icon: ':warning:'
    path: daily/algorithm/SubarraySumThreshold.hpp
    title: "\u548C\u304C\u95BE\u5024\u4EE5\u4E0A\u30FB\u4EE5\u4E0B\u306B\u306A\u308B\
      \u6700\u77ED\u533A\u9593\u3068\u6700\u9577\u533A\u9593"
  - icon: ':warning:'
    path: daily/algorithm/TopKSubarraySums.hpp
    title: "\u548C\u304C\u5927\u304D\u3044\u9806\u306B K \u500B\u306E\u90E8\u5206\u914D\
      \u5217\u3068\u7AEF\u70B9"
  - icon: ':warning:'
    path: daily/dp/IntervalSumPartitionCount.hpp
    title: "\u5404\u533A\u9593\u306E\u548C\u306B\u7BC4\u56F2\u6761\u4EF6\u304C\u3042\
      \u308B\u5206\u5272\u306E\u6570"
  - icon: ':warning:'
    path: daily/optimization/BoundedLengthMaxSubarray.hpp
    title: "\u9577\u3055\u5236\u7D04\u3064\u304D\u6700\u5927\u90E8\u5206\u914D\u5217\
      \u548C"
  - icon: ':warning:'
    path: tests/daily_pair_ranks_and_dynamic_gcd.cpp
    title: tests/daily_pair_ranks_and_dynamic_gcd.cpp
  - icon: ':warning:'
    path: tests/daily_signed_sequence_dp.cpp
    title: tests/daily_signed_sequence_dp.cpp
  - icon: ':warning:'
    path: tests/daily_spliced_runs_and_thresholds.cpp
    title: tests/daily_spliced_runs_and_thresholds.cpp
  - icon: ':warning:'
    path: tests/daily_temporal_and_subarray_order.cpp
    title: tests/daily_temporal_and_subarray_order.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/detail/SignedPrefixSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/SignedPrefixSum.hpp
  bundledCode: "#line 2 \"daily/algorithm/detail/SignedPrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/SignedPrefixSum.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily::signed_prefix_detail {\nusing I = std::int64_t;\n\
    constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \ninline I checked_add(I x, I y) {\n    if ((y > 0 && x > hi - y) || (y < 0 &&\
    \ x < lo - y))\n        throw std::overflow_error(\"signed prefix sum\");\n  \
    \  return x + y;\n}\n\n// Compares x-y to k without forming a potentially overflowing\
    \ difference.\ninline bool difference_less(I x, I y, I k) {\n    if (y > 0 &&\
    \ x < lo + y) return true;\n    if (y < 0 && x > hi + y) return false;\n    return\
    \ x - y < k;\n}\ninline bool difference_greater(I x, I y, I k) {\n    if (y >\
    \ 0 && x < lo + y) return false;\n    if (y < 0 && x > hi + y) return true;\n\
    \    return x - y > k;\n}\ninline I checked_difference(I x, I y) {\n    if ((y\
    \ > 0 && x < lo + y) || (y < 0 && x > hi + y))\n        throw std::overflow_error(\"\
    signed subarray sum\");\n    return x - y;\n}\ninline std::vector<I> prefix(std::span<const\
    \ I> a) {\n    std::vector<I> p{0};\n    for (auto x : a) p.push_back(checked_add(p.back(),\
    \ x));\n    return p;\n}\n} // namespace eez::daily::signed_prefix_detail\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/SignedPrefixSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/detail/SignedPrefixSum.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily::signed_prefix_detail {\nusing I = std::int64_t;\n\
    constexpr I lo = std::numeric_limits<I>::min(), hi = std::numeric_limits<I>::max();\n\
    \ninline I checked_add(I x, I y) {\n    if ((y > 0 && x > hi - y) || (y < 0 &&\
    \ x < lo - y))\n        throw std::overflow_error(\"signed prefix sum\");\n  \
    \  return x + y;\n}\n\n// Compares x-y to k without forming a potentially overflowing\
    \ difference.\ninline bool difference_less(I x, I y, I k) {\n    if (y > 0 &&\
    \ x < lo + y) return true;\n    if (y < 0 && x > hi + y) return false;\n    return\
    \ x - y < k;\n}\ninline bool difference_greater(I x, I y, I k) {\n    if (y >\
    \ 0 && x < lo + y) return false;\n    if (y < 0 && x > hi + y) return true;\n\
    \    return x - y > k;\n}\ninline I checked_difference(I x, I y) {\n    if ((y\
    \ > 0 && x < lo + y) || (y < 0 && x > hi + y))\n        throw std::overflow_error(\"\
    signed subarray sum\");\n    return x - y;\n}\ninline std::vector<I> prefix(std::span<const\
    \ I> a) {\n    std::vector<I> p{0};\n    for (auto x : a) p.push_back(checked_add(p.back(),\
    \ x));\n    return p;\n}\n} // namespace eez::daily::signed_prefix_detail\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/detail/SignedPrefixSum.hpp
  requiredBy:
  - tests/daily_spliced_runs_and_thresholds.cpp
  - tests/daily_temporal_and_subarray_order.cpp
  - tests/daily_pair_ranks_and_dynamic_gcd.cpp
  - tests/daily_signed_sequence_dp.cpp
  - daily/optimization/BoundedLengthMaxSubarray.hpp
  - daily/dp/IntervalSumPartitionCount.hpp
  - daily/algorithm/SubarraySumIndex.hpp
  - daily/algorithm/TopKSubarraySums.hpp
  - daily/algorithm/SortedPairSumIndex.hpp
  - daily/algorithm/SubarraySumThreshold.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/detail/SignedPrefixSum.hpp
layout: document
title: "\u7B26\u53F7\u4ED8\u304D\u7D2F\u7A4D\u548C\u306E\u5185\u90E8\u88DC\u52A9"
---

## 内部 API

`eez::daily::signed_prefix_detail` は区間和ライブラリの内部実装。単体の公開 API ではない。

- `prefix(a)` は、初項が0で長さが $$N+1$$ の符号付き64ビット累積和を作る。途中の累積和が64ビットの範囲外なら `std::overflow_error`。
- `checked_add(x,y)`、`checked_difference(x,y)` は、和・差を計算する前にあふれを検査する。
- `difference_less(x,y,k)`、`difference_greater(x,y,k)` は、差 $$x-y$$ が64ビットに収まらない場合でも正しく比較する。

## 計算量

累積和は $$O(N)$$ 時間・領域（空入力でも初項0を一つ返す）。補助の加減算・比較は $$O(1)$$。
