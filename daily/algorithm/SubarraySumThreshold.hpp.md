---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/SignedPrefixSum.hpp
    title: "\u7B26\u53F7\u4ED8\u304D\u7D2F\u7A4D\u548C\u306E\u5185\u90E8\u88DC\u52A9"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_spliced_runs_and_thresholds.cpp
    title: tests/daily_spliced_runs_and_thresholds.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumThreshold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySumThreshold.hpp
  bundledCode: "#line 2 \"daily/algorithm/SubarraySumThreshold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumThreshold.hpp.html\n\
    #line 2 \"daily/algorithm/detail/SignedPrefixSum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/SignedPrefixSum.hpp.html\n\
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
    \ x));\n    return p;\n}\n} // namespace eez::daily::signed_prefix_detail\n#line\
    \ 4 \"daily/algorithm/SubarraySumThreshold.hpp\"\n#include <cstddef>\n#line 6\
    \ \"daily/algorithm/SubarraySumThreshold.hpp\"\n#include <deque>\n#include <optional>\n\
    #line 10 \"daily/algorithm/SubarraySumThreshold.hpp\"\n\nnamespace eez::daily\
    \ {\n\nenum class SumThreshold { at_least,at_most };\nstruct SubarrayThresholdWitness\
    \ {\n    std::size_t l,r;\n    bool operator==(const SubarrayThresholdWitness&)\
    \ const=default;\n};\nstruct SubarrayThresholdExtrema {\n    std::optional<SubarrayThresholdWitness>\
    \ shortest,longest;\n};\n\n// Nonempty intervals satisfying the inclusive bound.\
    \ A tie in length\n// goes to the earliest interval. Only prefix sums must fit\
    \ int64_t.\ninline SubarrayThresholdExtrema subarray_sum_threshold(\n    std::span<const\
    \ std::int64_t> a,std::int64_t k,SumThreshold bound=SumThreshold::at_least) {\n\
    \    const auto p=signed_prefix_detail::prefix(a);\n    const bool lower=bound==SumThreshold::at_least;\n\
    \    auto good=[&](std::size_t l,std::size_t r) {\n        return lower?!signed_prefix_detail::difference_less(p[r],p[l],k)\n\
    \                    :!signed_prefix_detail::difference_greater(p[r],p[l],k);\n\
    \    };\n    auto better=[&](auto x,auto y) { return lower?p[x]<p[y]:p[x]>p[y];\
    \ };\n    SubarrayThresholdExtrema result;\n    {\n        std::deque<std::size_t>\
    \ candidates;\n        for (std::size_t r=0;r<p.size();++r) {\n            while\
    \ (!candidates.empty() && good(candidates.front(),r)) {\n                const\
    \ auto l=candidates.front();\n                candidates.pop_front();\n      \
    \          const auto old=result.shortest;\n                if (!old || r-l<old->r-old->l\
    \ || (r-l==old->r-old->l && l<old->l))\n                    result.shortest=SubarrayThresholdWitness{l,r};\n\
    \            }\n            while (!candidates.empty() && !better(candidates.back(),r))\
    \ candidates.pop_back();\n            candidates.push_back(r);\n        }\n  \
    \  }\n    std::vector<std::size_t> records;\n    for (std::size_t i=0;i+1<p.size();++i)\n\
    \        if (records.empty() || better(i,records.back())) records.push_back(i);\n\
    \    for (std::size_t r=p.size();--r;) {\n        while (!records.empty() && records.back()>=r)\
    \ records.pop_back();\n        while (!records.empty() && good(records.back(),r))\
    \ {\n            const auto l=records.back();\n            records.pop_back();\n\
    \            const auto old=result.longest;\n            if (!old || r-l>old->r-old->l\
    \ || (r-l==old->r-old->l && l<old->l))\n                result.longest=SubarrayThresholdWitness{l,r};\n\
    \        }\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubarraySumThreshold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubarraySumThreshold.hpp.html\n\
    #include \"detail/SignedPrefixSum.hpp\"\n#include <cstddef>\n#include <cstdint>\n\
    #include <deque>\n#include <optional>\n#include <span>\n#include <vector>\n\n\
    namespace eez::daily {\n\nenum class SumThreshold { at_least,at_most };\nstruct\
    \ SubarrayThresholdWitness {\n    std::size_t l,r;\n    bool operator==(const\
    \ SubarrayThresholdWitness&) const=default;\n};\nstruct SubarrayThresholdExtrema\
    \ {\n    std::optional<SubarrayThresholdWitness> shortest,longest;\n};\n\n// Nonempty\
    \ intervals satisfying the inclusive bound. A tie in length\n// goes to the earliest\
    \ interval. Only prefix sums must fit int64_t.\ninline SubarrayThresholdExtrema\
    \ subarray_sum_threshold(\n    std::span<const std::int64_t> a,std::int64_t k,SumThreshold\
    \ bound=SumThreshold::at_least) {\n    const auto p=signed_prefix_detail::prefix(a);\n\
    \    const bool lower=bound==SumThreshold::at_least;\n    auto good=[&](std::size_t\
    \ l,std::size_t r) {\n        return lower?!signed_prefix_detail::difference_less(p[r],p[l],k)\n\
    \                    :!signed_prefix_detail::difference_greater(p[r],p[l],k);\n\
    \    };\n    auto better=[&](auto x,auto y) { return lower?p[x]<p[y]:p[x]>p[y];\
    \ };\n    SubarrayThresholdExtrema result;\n    {\n        std::deque<std::size_t>\
    \ candidates;\n        for (std::size_t r=0;r<p.size();++r) {\n            while\
    \ (!candidates.empty() && good(candidates.front(),r)) {\n                const\
    \ auto l=candidates.front();\n                candidates.pop_front();\n      \
    \          const auto old=result.shortest;\n                if (!old || r-l<old->r-old->l\
    \ || (r-l==old->r-old->l && l<old->l))\n                    result.shortest=SubarrayThresholdWitness{l,r};\n\
    \            }\n            while (!candidates.empty() && !better(candidates.back(),r))\
    \ candidates.pop_back();\n            candidates.push_back(r);\n        }\n  \
    \  }\n    std::vector<std::size_t> records;\n    for (std::size_t i=0;i+1<p.size();++i)\n\
    \        if (records.empty() || better(i,records.back())) records.push_back(i);\n\
    \    for (std::size_t r=p.size();--r;) {\n        while (!records.empty() && records.back()>=r)\
    \ records.pop_back();\n        while (!records.empty() && good(records.back(),r))\
    \ {\n            const auto l=records.back();\n            records.pop_back();\n\
    \            const auto old=result.longest;\n            if (!old || r-l>old->r-old->l\
    \ || (r-l==old->r-old->l && l<old->l))\n                result.longest=SubarrayThresholdWitness{l,r};\n\
    \        }\n    }\n    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/SignedPrefixSum.hpp
  isVerificationFile: false
  path: daily/algorithm/SubarraySumThreshold.hpp
  requiredBy:
  - tests/daily_spliced_runs_and_thresholds.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubarraySumThreshold.hpp
layout: document
title: "\u548C\u304C\u95BE\u5024\u4EE5\u4E0A\u30FB\u4EE5\u4E0B\u306B\u306A\u308B\u6700\
  \u77ED\u533A\u9593\u3068\u6700\u9577\u533A\u9593"
---

符号付き整数列と閾値 $K$ が与えられる。
和が $K$ 以上、または $K$ 以下である非空部分配列のうち、最短と最長のものの両端を求める。

## API

- `subarray_sum_threshold(a,k,bound)`：比較は `SumThreshold::at_least`（既定）または `SumThreshold::at_most`。
- 結果の `shortest` と `longest` は半開区間 `{l,r}`。同じ長さでは左端が小さい区間を返す。条件を満たす非空区間が一つもなければ shortest・longest とも nullopt。空配列にも同じ規約を使う。

負の値を含んでよく、区間は空でない。先頭からの全累積和（長さ 0 の 0 を含む）は符号付き64ビットに収める。累積中に範囲を超えれば std::overflow_error。
差が型の範囲外になる場合は差を作らず大小だけを判定するので、両端の累積和が範囲内なら、部分配列和が符号付き64ビットの外でも判定できる。
各区間の和の値そのものや、条件を満たす区間数は返さない。

## 計算量

$N$ 要素に対して時間・領域 $O(N)$。
最短は、より有利な累積和を持つ新しい左端で古い左端を置き換える。
最長は、過去より有利な累積和を初めて取る左端だけを残し、右端の大きい順に候補を確認する。
