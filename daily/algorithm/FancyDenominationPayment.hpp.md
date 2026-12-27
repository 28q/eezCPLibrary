---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_26.cpp
    title: tests/multiset_expansion_26.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_26_samples.cpp
    title: tests/multiset_expansion_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FancyDenominationPayment.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FancyDenominationPayment.hpp
  bundledCode: "#line 2 \"daily/algorithm/FancyDenominationPayment.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FancyDenominationPayment.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct FancyPayment {\n    std::uint64_t extra, ones, large;\n};\ninline\
    \ FancyPayment fancy_denomination_payment(std::uint64_t m, std::uint64_t k, std::uint64_t\
    \ ones,\n                                               std::uint64_t large) {\n\
    \    using U = std::uint64_t;\n    if (!k || std::max({m, ones, large}) > 1000000000000000000ULL)\n\
    \        throw std::invalid_argument(\"coin limits\");\n    U up = m / k, cut\
    \ = m > ones ? (m - ones) / k : 0;\n    FancyPayment z{m + 1, 0, 0};\n    for\
    \ (U v : {U{0}, up, std::min(large, up), cut, std::min(cut + 1, up)}) {\n    \
    \    U o = m - v * k, c = (v > large ? v - large : 0) + (o > ones ? o - ones :\
    \ 0);\n        if (c < z.extra)\n            z = {c, o, v};\n    }\n    return\
    \ z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FancyDenominationPayment.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FancyDenominationPayment.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct FancyPayment {\n    std::uint64_t extra, ones, large;\n};\ninline\
    \ FancyPayment fancy_denomination_payment(std::uint64_t m, std::uint64_t k, std::uint64_t\
    \ ones,\n                                               std::uint64_t large) {\n\
    \    using U = std::uint64_t;\n    if (!k || std::max({m, ones, large}) > 1000000000000000000ULL)\n\
    \        throw std::invalid_argument(\"coin limits\");\n    U up = m / k, cut\
    \ = m > ones ? (m - ones) / k : 0;\n    FancyPayment z{m + 1, 0, 0};\n    for\
    \ (U v : {U{0}, up, std::min(large, up), cut, std::min(cut + 1, up)}) {\n    \
    \    U o = m - v * k, c = (v > large ? v - large : 0) + (o > ones ? o - ones :\
    \ 0);\n        if (c < z.extra)\n            z = {c, o, v};\n    }\n    return\
    \ z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FancyDenominationPayment.hpp
  requiredBy:
  - tests/multiset_expansion_26.cpp
  - tests/multiset_expansion_26_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FancyDenominationPayment.hpp
layout: document
title: "\u4E8C\u3064\u306E\u984D\u9762\u306E\u901A\u5E38\u30B3\u30A4\u30F3\u3067\u4E0D\
  \u8DB3\u3059\u308B\u5206\u3092\u88DC\u3044\u3001\u3061\u3087\u3046\u3069\u652F\u6255\
  \u3046\u8FFD\u52A0\u30B3\u30A4\u30F3\u679A\u6570\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

額面1と $K$ の通常コインが所定枚数あり、同じ二額面の追加コインを無制限に使える。釣り銭なしで指定額を支払う。 必要な追加枚数と、支払う1額面・$K$ 額面の総枚数を返す。

## API

`fancy_denomination_payment(amount,k,ones,large)`。金額・在庫 $10^{18}$ 以下、$K$ は正。

~~~cpp
#include "daily/algorithm/FancyDenominationPayment.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=fancy_denomination_payment(17,5,2,1); assert(z.extra==2 && z.ones+5*z.large==17);
}
~~~

## 正当性と計算量

$K$ 額面を $t$ 枚使うと必要な追加は $\max(0,t-A_K)+\max(0,M-Kt-A_1)$。二つの折れ線の和なので、整数範囲の端と二つの折点の前後で最小を得る。購入不要な在庫を無理に使い切る必要はない。

時間・空間 $O(1)$。
