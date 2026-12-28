---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_32.cpp
    title: tests/multiset_expansion_32.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_32_samples.cpp
    title: tests/multiset_expansion_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentSecondBidMean.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentSecondBidMean.hpp
  bundledCode: "#line 2 \"daily/algorithm/IndependentSecondBidMean.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentSecondBidMean.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline long\
    \ double\nindependent_second_bid_mean(std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> ranges) {\n    using U = std::uint64_t;\n    if (ranges.size()\
    \ < 2)\n        throw std::invalid_argument(\"need two bidders\");\n    U lo =\
    \ std::numeric_limits<std::uint32_t>::max(), hi = 0;\n    for (auto [l, r] : ranges)\
    \ {\n        if (l > r)\n            throw std::invalid_argument(\"bid interval\"\
    );\n        lo = std::min<U>(lo, l);\n        hi = std::max<U>(hi, r);\n    }\n\
    \    if (hi - lo > 100000)\n        throw std::length_error(\"bid support\");\n\
    \    long double ans = lo;\n    for (U x = lo + 1; x <= hi; ++x) {\n        long\
    \ double z = 1, o = 0, t = 0;\n        for (auto [l, r] : ranges) {\n        \
    \    long double p = x <= l ? 1 : x > r ? 0 : static_cast<long double>(r - x +\
    \ 1) / (U(r) - l + 1);\n            t += o * p;\n            o = o * (1 - p) +\
    \ z * p;\n            z *= 1 - p;\n        }\n        ans += t;\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentSecondBidMean.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentSecondBidMean.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline long\
    \ double\nindependent_second_bid_mean(std::span<const std::pair<std::uint32_t,\
    \ std::uint32_t>> ranges) {\n    using U = std::uint64_t;\n    if (ranges.size()\
    \ < 2)\n        throw std::invalid_argument(\"need two bidders\");\n    U lo =\
    \ std::numeric_limits<std::uint32_t>::max(), hi = 0;\n    for (auto [l, r] : ranges)\
    \ {\n        if (l > r)\n            throw std::invalid_argument(\"bid interval\"\
    );\n        lo = std::min<U>(lo, l);\n        hi = std::max<U>(hi, r);\n    }\n\
    \    if (hi - lo > 100000)\n        throw std::length_error(\"bid support\");\n\
    \    long double ans = lo;\n    for (U x = lo + 1; x <= hi; ++x) {\n        long\
    \ double z = 1, o = 0, t = 0;\n        for (auto [l, r] : ranges) {\n        \
    \    long double p = x <= l ? 1 : x > r ? 0 : static_cast<long double>(r - x +\
    \ 1) / (U(r) - l + 1);\n            t += o * p;\n            o = o * (1 - p) +\
    \ z * p;\n            z *= 1 - p;\n        }\n        ans += t;\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IndependentSecondBidMean.hpp
  requiredBy:
  - tests/multiset_expansion_32_samples.cpp
  - tests/multiset_expansion_32.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IndependentSecondBidMean.hpp
layout: document
title: "\u72EC\u7ACB\u306A\u6574\u6570\u4E00\u69D8\u5165\u672D\u306E\u6B21\u70B9\u843D\
  \u672D\u984D\u306E\u671F\u5F85\u5024\u3092\u6C42\u3081\u308B"
---

各人が自分の閉区間から一様・独立に一つの整数を出す。落札額は大きい方から二番目で、最高値が同額二人ならその値を落札額とする。 落札額の期待値を返す。

## API

`independent_second_bid_mean(ranges)`。二人以上、各上限・下限は非負32ビット、全体の値幅は10万以下。

~~~cpp
#include "daily/algorithm/IndependentSecondBidMean.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {2,2},{4,4},{4,4} };assert(independent_second_bid_mean(a)==4);
}
~~~

## 正当性と計算量

落札額が $x$ 以上である確率は、少なくとも二人が $x$ 以上となる確率。各人を順に導入して、達成人数0・1・2以上の三状態の確率を更新する。整数値の裾確率を足すと期待値になる。

人数 $N$、全入札範囲の幅 $W$ で時間 $O(N(W+1))$、空間 $O(1)$。long doubleによる数値計算。
