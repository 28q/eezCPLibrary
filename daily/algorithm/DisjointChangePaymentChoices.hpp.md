---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_29.cpp
    title: tests/multiset_expansion_29.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_29_samples.cpp
    title: tests/multiset_expansion_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointChangePaymentChoices.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointChangePaymentChoices.hpp
  bundledCode: "#line 2 \"daily/algorithm/DisjointChangePaymentChoices.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointChangePaymentChoices.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t disjoint_change_payment_choices(std::span<const\
    \ std::uint64_t> coins,\n                                                    \
    \ std::uint64_t price) {\n    using U = std::uint64_t;\n    if (coins.empty()\
    \ || coins.size() > 64 || coins[0] != 1)\n        throw std::invalid_argument(\"\
    coin chain\");\n    std::array<U, 2> c{1, 0};\n    for (std::size_t i = 1; i <\
    \ coins.size(); ++i) {\n        if (coins[i] <= coins[i - 1] || coins[i] % coins[i\
    \ - 1])\n            throw std::invalid_argument(\"non-divisible coin chain\"\
    );\n        U r = coins[i] / coins[i - 1], d = price / coins[i - 1] % r;\n   \
    \     std::array<U, 2> x{};\n        for (unsigned carry = 0; carry < 2; ++carry)\
    \ {\n            auto s = d + carry;\n            if (s < r)\n               \
    \ x[0] += c[carry];\n            if (s)\n                x[1] += c[carry];\n \
    \       }\n        c = x;\n    }\n    return c[0] + c[1];\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointChangePaymentChoices.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointChangePaymentChoices.hpp.html\n\
    #include <array>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n#include\
    \ <stdexcept>\n\nnamespace eez::daily {\ninline std::uint64_t disjoint_change_payment_choices(std::span<const\
    \ std::uint64_t> coins,\n                                                    \
    \ std::uint64_t price) {\n    using U = std::uint64_t;\n    if (coins.empty()\
    \ || coins.size() > 64 || coins[0] != 1)\n        throw std::invalid_argument(\"\
    coin chain\");\n    std::array<U, 2> c{1, 0};\n    for (std::size_t i = 1; i <\
    \ coins.size(); ++i) {\n        if (coins[i] <= coins[i - 1] || coins[i] % coins[i\
    \ - 1])\n            throw std::invalid_argument(\"non-divisible coin chain\"\
    );\n        U r = coins[i] / coins[i - 1], d = price / coins[i - 1] % r;\n   \
    \     std::array<U, 2> x{};\n        for (unsigned carry = 0; carry < 2; ++carry)\
    \ {\n            auto s = d + carry;\n            if (s < r)\n               \
    \ x[0] += c[carry];\n            if (s)\n                x[1] += c[carry];\n \
    \       }\n        c = x;\n    }\n    return c[0] + c[1];\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DisjointChangePaymentChoices.hpp
  requiredBy:
  - tests/multiset_expansion_29_samples.cpp
  - tests/multiset_expansion_29.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointChangePaymentChoices.hpp
layout: document
title: "\u652F\u6255\u984D\u3068\u91E3\u92AD\u306B\u540C\u3058\u984D\u9762\u304C\u306A\
  \u3044\u6700\u5C11\u679A\u6570\u8868\u73FE\u306E\u652F\u6255\u984D\u3092\u6570\u3048\
  \u308B"
---

1から始まり各額面が次を割り切る通貨系と価格が与えられる。支払額と釣銭はそれぞれ最少枚数で払い、両者に共通の額面がない。 この条件で価格を精算する異なる支払額の数を正確に返す。

## API

`disjoint_change_payment_choices(coins,price)`。1〜64種の正64ビット額面、価格も非負64ビット。支払額自体は返さず、候補数は64ビット。

~~~cpp
#include "daily/algorithm/DisjointChangePaymentChoices.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{1,5,10};assert(disjoint_change_payment_choices(a,9)==3);
}
~~~

## 正当性と計算量

最少枚数表現は上位額面の取れる最大枚数を用いる混合基数表現に一致する。下位桁の価格と繰上りの和 $s$ を基数 $r$ で見ると、正の支払差 $s$（$s<r$）か負の釣銭差 $s-r$（$s>0$）だけ。零を二通りに数えず、各決定が支払・釣銭の桁を一意に定める。最上位は残額を支払うのみ。

額面数 $D$ に対し時間 $O(D)$、追加空間 $O(1)$。
