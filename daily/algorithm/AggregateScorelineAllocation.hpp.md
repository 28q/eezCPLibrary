---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_24.cpp
    title: tests/multiset_expansion_24.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_24_samples.cpp
    title: tests/multiset_expansion_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AggregateScorelineAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AggregateScorelineAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/AggregateScorelineAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AggregateScorelineAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct AggregateScorelinePlan\
    \ {\n    std::size_t draws;\n    std::vector<std::pair<std::uint32_t, std::uint32_t>>\
    \ matches;\n};\ninline AggregateScorelinePlan aggregate_scoreline_allocation(std::size_t\
    \ n, std::uint32_t a,\n                                                      \
    \       std::uint32_t b) {\n    if (!n || n > 1000000)\n        throw std::out_of_range(\"\
    match count\");\n    if (n == 1)\n        return {static_cast<std::size_t>(a ==\
    \ b), {std::pair{a, b}}};\n    std::size_t count = std::min<std::uint64_t>(n,\
    \ std::uint64_t(a) + b);\n    std::size_t wins = std::min<std::size_t>(a, count);\n\
    \    if (b && wins == count && wins)\n        --wins;\n    auto losses = count\
    \ - wins;\n    AggregateScorelinePlan z{n - count, std::vector<std::pair<std::uint32_t,\
    \ std::uint32_t>>(n)};\n    for (std::size_t i = 0; i < wins; ++i)\n        z.matches[i].first\
    \ = 1;\n    for (std::size_t i = wins; i < count; ++i)\n        z.matches[i].second\
    \ = 1;\n    if (wins)\n        z.matches[0].first += a - static_cast<unsigned>(wins);\n\
    \    if (losses)\n        z.matches[wins].second += b - static_cast<unsigned>(losses);\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AggregateScorelineAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AggregateScorelineAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct AggregateScorelinePlan\
    \ {\n    std::size_t draws;\n    std::vector<std::pair<std::uint32_t, std::uint32_t>>\
    \ matches;\n};\ninline AggregateScorelinePlan aggregate_scoreline_allocation(std::size_t\
    \ n, std::uint32_t a,\n                                                      \
    \       std::uint32_t b) {\n    if (!n || n > 1000000)\n        throw std::out_of_range(\"\
    match count\");\n    if (n == 1)\n        return {static_cast<std::size_t>(a ==\
    \ b), {std::pair{a, b}}};\n    std::size_t count = std::min<std::uint64_t>(n,\
    \ std::uint64_t(a) + b);\n    std::size_t wins = std::min<std::size_t>(a, count);\n\
    \    if (b && wins == count && wins)\n        --wins;\n    auto losses = count\
    \ - wins;\n    AggregateScorelinePlan z{n - count, std::vector<std::pair<std::uint32_t,\
    \ std::uint32_t>>(n)};\n    for (std::size_t i = 0; i < wins; ++i)\n        z.matches[i].first\
    \ = 1;\n    for (std::size_t i = wins; i < count; ++i)\n        z.matches[i].second\
    \ = 1;\n    if (wins)\n        z.matches[0].first += a - static_cast<unsigned>(wins);\n\
    \    if (losses)\n        z.matches[wins].second += b - static_cast<unsigned>(losses);\n\
    \    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AggregateScorelineAllocation.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AggregateScorelineAllocation.hpp
layout: document
title: "\u4E8C\u30C1\u30FC\u30E0\u306E\u7DCF\u5F97\u70B9\u3092\u8A66\u5408\u306B\u914D\
  \u308A\u3001\u540C\u70B9\u8A66\u5408\u3092\u6700\u5C11\u306B\u3059\u308B"
---

二チームが $N$ 試合で取った総得点を与える。各試合の二人の得点は任意の非負整数。 引き分けになる試合の最小数と、総得点に一致する全試合の得点を返す。

## API

`aggregate_scoreline_allocation(n,a,b)`。試合数1〜100万、各総得点は32ビット非負。

~~~cpp
#include "daily/algorithm/AggregateScorelineAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto s=aggregate_scoreline_allocation(4,1,1); assert(s.draws==2 && s.matches.size()==4);
}
~~~

## 正当性と計算量

引き分けでない各試合には最低1得点が要る。得点が足りなければ1点ずつ別の試合に置くとこの下界に一致。足りる場合は、得点を持つ各側に少なくとも一つの勝ち試合を与えて各試合を1対0か0対1にする。残りはその側の勝ち試合へ集めれば全て非引分のまま。1試合の場合は得点が既に決まる。

時間 $O(N)$、返却配列以外の空間 $O(1)$。
