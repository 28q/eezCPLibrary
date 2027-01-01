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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualQuotientRemainderPairs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualQuotientRemainderPairs.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualQuotientRemainderPairs.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualQuotientRemainderPairs.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t equal_quotient_remainder_pairs(std::uint64_t x, std::uint64_t\
    \ y) {\n    if (x > 1000000000000ULL)\n        throw std::out_of_range(\"numerator\
    \ limit\");\n    std::uint64_t z = 0;\n    for (std::uint64_t q = 1; q < y &&\
    \ x / q >= q + 2; ++q)\n        z += std::min(y, x / q - 1) - q;\n    return z;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualQuotientRemainderPairs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualQuotientRemainderPairs.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t equal_quotient_remainder_pairs(std::uint64_t x, std::uint64_t\
    \ y) {\n    if (x > 1000000000000ULL)\n        throw std::out_of_range(\"numerator\
    \ limit\");\n    std::uint64_t z = 0;\n    for (std::uint64_t q = 1; q < y &&\
    \ x / q >= q + 2; ++q)\n        z += std::min(y, x / q - 1) - q;\n    return z;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualQuotientRemainderPairs.hpp
  requiredBy:
  - tests/multiset_expansion_24.cpp
  - tests/multiset_expansion_24_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualQuotientRemainderPairs.hpp
layout: document
title: "\u5546\u3068\u4F59\u308A\u304C\u4E00\u81F4\u3059\u308B\u6B63\u6574\u6570\u5BFE\
  \u3092\u4E8C\u3064\u306E\u4E0A\u9650\u306E\u5185\u5074\u3067\u6570\u3048\u308B"
---

正整数 $a\le X$ と $b\le Y$ を独立に選び、$a$ を $b$ で割った商と余りが同じになることを要求する。 該当する順序付き対の個数を返す。

## API

`equal_quotient_remainder_pairs(x,y)`。各上限は64ビット非負、$X\le10^{12}$。範囲が空なら0。

~~~cpp
#include "daily/algorithm/EqualQuotientRemainderPairs.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(equal_quotient_remainder_pairs(12,4)==5);
}
~~~

## 正当性と計算量

共通の商・余りを $q$ とすると $a=q(b+1)$ かつ $1\le q<b$。一つの $q$ につき $q+1\le b\le\min(Y,\lfloor X/q\rfloor-1)$ の個数を足す。この区間が空になると以降も空で、$q$ は平方根以下までしか現れない。

時間 $O(\min(Y,\sqrt X)+1)$、空間 $O(1)$。
