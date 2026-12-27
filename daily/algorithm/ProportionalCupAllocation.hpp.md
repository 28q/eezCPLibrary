---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_25.cpp
    title: tests/multiset_expansion_25.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_25_samples.cpp
    title: tests/multiset_expansion_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalCupAllocation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProportionalCupAllocation.hpp
  bundledCode: "#line 2 \"daily/algorithm/ProportionalCupAllocation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalCupAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ProportionalCupPlan {\n    std::uint64_t numerator, denominator;\n\
    \    std::vector<std::size_t> cup;\n};\ninline ProportionalCupPlan proportional_cup_allocation(std::span<const\
    \ std::uint32_t> ratio,\n                                                    \
    \   std::span<const std::uint32_t> cap,\n                                    \
    \                   std::uint32_t stock) {\n    using U = std::uint64_t;\n   \
    \ auto n = ratio.size();\n    if (!n || n != cap.size() || n > 100000 || stock\
    \ > 1000000000)\n        throw std::invalid_argument(\"cup dimensions\");\n  \
    \  U total = 0;\n    std::vector<std::size_t> r(n), c(n);\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        if (!ratio[i] || cap[i] > 1000000000)\n      \
    \      throw std::out_of_range(\"ratio or capacity\");\n        total += ratio[i];\n\
    \        r[i] = c[i] = i;\n    }\n    if (total > 1000000000)\n        throw std::out_of_range(\"\
    ratio sum\");\n    std::sort(r.begin(), r.end(), [&](auto i, auto j) { return\
    \ ratio[i] < ratio[j]; });\n    std::sort(c.begin(), c.end(), [&](auto i, auto\
    \ j) { return cap[i] < cap[j]; });\n    ProportionalCupPlan z{stock, total, std::vector<std::size_t>(n)};\n\
    \    for (std::size_t i = 0; i < n; ++i) {\n        z.cup[r[i]] = c[i];\n    \
    \    if (U(cap[c[i]]) * z.denominator < z.numerator * ratio[r[i]]) {\n       \
    \     z.numerator = cap[c[i]];\n            z.denominator = ratio[r[i]];\n   \
    \     }\n    }\n    auto d = std::gcd(z.numerator, z.denominator);\n    z.numerator\
    \ /= d;\n    z.denominator /= d;\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProportionalCupAllocation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ProportionalCupAllocation.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct ProportionalCupPlan {\n    std::uint64_t numerator, denominator;\n\
    \    std::vector<std::size_t> cup;\n};\ninline ProportionalCupPlan proportional_cup_allocation(std::span<const\
    \ std::uint32_t> ratio,\n                                                    \
    \   std::span<const std::uint32_t> cap,\n                                    \
    \                   std::uint32_t stock) {\n    using U = std::uint64_t;\n   \
    \ auto n = ratio.size();\n    if (!n || n != cap.size() || n > 100000 || stock\
    \ > 1000000000)\n        throw std::invalid_argument(\"cup dimensions\");\n  \
    \  U total = 0;\n    std::vector<std::size_t> r(n), c(n);\n    for (std::size_t\
    \ i = 0; i < n; ++i) {\n        if (!ratio[i] || cap[i] > 1000000000)\n      \
    \      throw std::out_of_range(\"ratio or capacity\");\n        total += ratio[i];\n\
    \        r[i] = c[i] = i;\n    }\n    if (total > 1000000000)\n        throw std::out_of_range(\"\
    ratio sum\");\n    std::sort(r.begin(), r.end(), [&](auto i, auto j) { return\
    \ ratio[i] < ratio[j]; });\n    std::sort(c.begin(), c.end(), [&](auto i, auto\
    \ j) { return cap[i] < cap[j]; });\n    ProportionalCupPlan z{stock, total, std::vector<std::size_t>(n)};\n\
    \    for (std::size_t i = 0; i < n; ++i) {\n        z.cup[r[i]] = c[i];\n    \
    \    if (U(cap[c[i]]) * z.denominator < z.numerator * ratio[r[i]]) {\n       \
    \     z.numerator = cap[c[i]];\n            z.denominator = ratio[r[i]];\n   \
    \     }\n    }\n    auto d = std::gcd(z.numerator, z.denominator);\n    z.numerator\
    \ /= d;\n    z.denominator /= d;\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ProportionalCupAllocation.hpp
  requiredBy:
  - tests/multiset_expansion_25_samples.cpp
  - tests/multiset_expansion_25.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ProportionalCupAllocation.hpp
layout: document
title: "\u5927\u304D\u3055\u306E\u7570\u306A\u308B\u30AB\u30C3\u30D7\u3092\u4E00\u4EBA\
  \u4E00\u3064\u305A\u3064\u914D\u308A\u3001\u6307\u5B9A\u6BD4\u7387\u3092\u4FDD\u3064\
  \u6700\u5927\u5171\u901A\u91CF\u3092\u6C42\u3081\u308B"
---

各人の希望比率、各カップの容量、飲料の総在庫が与えられる。受取量は個人比率に共通の実数倍率を掛けた量とし、カップを自由に割り当てる。 実現可能な最大倍率を正確な分数で、対応するカップの割当とともに返す。

## API

`proportional_cup_allocation(ratios,capacities,stock)`。件数は同じ正数で10万以下、正比率の和・各容量・在庫は $10^9$ 以下。

~~~cpp
#include "daily/algorithm/ProportionalCupAllocation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{2,1},b{3,5}; auto z=proportional_cup_allocation(a,b,20); assert(z.numerator==5 && z.denominator==2);
}
~~~

## 正当性と計算量

固定倍率で必要量を昇順に並べたとき、各容量の昇順との対応で入らない位置があれば、それより大きい要求に割り当てるカップが足りない。従って昇順の対応が全倍率に対して最善。容量対比率の最小と、総在庫対比率和の小さい方が最大倍率となる。

時間 $O(N\log N)$、空間 $O(N)$。
