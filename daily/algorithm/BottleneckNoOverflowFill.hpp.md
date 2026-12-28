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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckNoOverflowFill.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BottleneckNoOverflowFill.hpp
  bundledCode: "#line 2 \"daily/algorithm/BottleneckNoOverflowFill.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckNoOverflowFill.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BottleneckFill {\n    std::uint32_t numerator,\
    \ denominator;\n    std::vector<std::size_t> assignment;\n};\ninline std::optional<BottleneckFill>\
    \ bottleneck_no_overflow_fill(std::span<const std::uint32_t> amounts,\n      \
    \                                                           std::span<const std::uint32_t>\
    \ capacities) {\n    using U = std::uint64_t;\n    auto n = amounts.size();\n\
    \    if (capacities.size() != n)\n        throw std::invalid_argument(\"fill size\"\
    );\n    std::vector<std::size_t> a(n), c(n);\n    std::iota(a.begin(), a.end(),\
    \ std::size_t{});\n    std::iota(c.begin(), c.end(), std::size_t{});\n    for\
    \ (auto v : capacities)\n        if (!v)\n            throw std::invalid_argument(\"\
    zero capacity\");\n    std::sort(a.begin(), a.end(), [&](auto i, auto j) { return\
    \ amounts[i] < amounts[j]; });\n    std::sort(c.begin(), c.end(), [&](auto i,\
    \ auto j) { return capacities[i] < capacities[j]; });\n    BottleneckFill z{1,\
    \ 1, std::vector<std::size_t>(n)};\n    for (std::size_t k = 0; k < n; ++k) {\n\
    \        auto x = amounts[a[k]], y = capacities[c[k]];\n        if (x > y)\n \
    \           return std::nullopt;\n        z.assignment[a[k]] = c[k];\n       \
    \ if (U(x) * z.denominator < U(y) * z.numerator) {\n            auto g = std::gcd(x,\
    \ y);\n            z.numerator = x / g;\n            z.denominator = y / g;\n\
    \        }\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BottleneckNoOverflowFill.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BottleneckNoOverflowFill.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct BottleneckFill {\n    std::uint32_t numerator,\
    \ denominator;\n    std::vector<std::size_t> assignment;\n};\ninline std::optional<BottleneckFill>\
    \ bottleneck_no_overflow_fill(std::span<const std::uint32_t> amounts,\n      \
    \                                                           std::span<const std::uint32_t>\
    \ capacities) {\n    using U = std::uint64_t;\n    auto n = amounts.size();\n\
    \    if (capacities.size() != n)\n        throw std::invalid_argument(\"fill size\"\
    );\n    std::vector<std::size_t> a(n), c(n);\n    std::iota(a.begin(), a.end(),\
    \ std::size_t{});\n    std::iota(c.begin(), c.end(), std::size_t{});\n    for\
    \ (auto v : capacities)\n        if (!v)\n            throw std::invalid_argument(\"\
    zero capacity\");\n    std::sort(a.begin(), a.end(), [&](auto i, auto j) { return\
    \ amounts[i] < amounts[j]; });\n    std::sort(c.begin(), c.end(), [&](auto i,\
    \ auto j) { return capacities[i] < capacities[j]; });\n    BottleneckFill z{1,\
    \ 1, std::vector<std::size_t>(n)};\n    for (std::size_t k = 0; k < n; ++k) {\n\
    \        auto x = amounts[a[k]], y = capacities[c[k]];\n        if (x > y)\n \
    \           return std::nullopt;\n        z.assignment[a[k]] = c[k];\n       \
    \ if (U(x) * z.denominator < U(y) * z.numerator) {\n            auto g = std::gcd(x,\
    \ y);\n            z.numerator = x / g;\n            z.denominator = y / g;\n\
    \        }\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BottleneckNoOverflowFill.hpp
  requiredBy:
  - tests/multiset_expansion_32_samples.cpp
  - tests/multiset_expansion_32.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BottleneckNoOverflowFill.hpp
layout: document
title: "\u5168\u3066\u306E\u5BB9\u5668\u306B\u4E00\u500B\u305A\u3064\u4E2D\u8EAB\u3092\
  \u5165\u308C\u3001\u3042\u3075\u308C\u306A\u3044\u5272\u5F53\u3067\u6700\u4F4E\u5145\
  \u586B\u7387\u3092\u6700\u5927\u5316\u3059\u308B"
---

容量が正の容器と非負の内容量が同数ある。各内容物を分割せず一つの容器に割り当て、容量を超える割当は禁止する。 全容器の最低充填率が最大になる割当を、最適な既約分数とともに返す。解なしも区別する。

## API

`bottleneck_no_overflow_fill(amounts,capacities)`。容量・内容量は32ビット、空入力の率は1/1。assignmentは元の内容物番号から容器番号。

~~~cpp
#include "daily/algorithm/BottleneckNoOverflowFill.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{2,4},c{5,3};auto z=bottleneck_no_overflow_fill(a,c);assert(z && z->numerator==2 && z->denominator==3);
}
~~~

## 正当性と計算量

小さい内容物がより大きい容器に入る逆転を解消すると、小さい内容物は小さい容器に移り比率が改善し、大きい内容物の新比率も小さい内容物の旧比率以上。収容可能性も保たれる。従って昇順同士で割り当てるのが最適。

時間 $O(N\log N)$、空間 $O(N)$。比率は64ビットの交差積で比較する。
