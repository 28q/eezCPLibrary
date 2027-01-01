---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_33.cpp
    title: tests/multiset_expansion_33.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_33_samples.cpp
    title: tests/multiset_expansion_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CommonAndPrivateRoundStock.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonAndPrivateRoundStock.hpp
  bundledCode: "#line 2 \"daily/algorithm/CommonAndPrivateRoundStock.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonAndPrivateRoundStock.hpp.html\n\
    #include <cstdint>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline std::uint32_t common_and_private_round_stock(std::uint32_t\
    \ pool, std::span<const std::uint32_t> a,\n                                  \
    \                  std::uint32_t mod = 998244353) {\n    using U = std::uint64_t;\n\
    \    auto n = a.size();\n    if (!n || n > 1000000 || !mod)\n        throw std::invalid_argument(\"\
    stock/mod\");\n    U tot = std::accumulate(a.begin(), a.end(), U(pool)), q = tot\
    \ / n, r = tot % n, f = 0;\n    for (auto x : a) {\n        if (x > q + 1)\n \
    \           return 0;\n        f += x > q;\n    }\n    if (f > r)\n        return\
    \ 0;\n    U z = 1 % mod;\n    for (U i = 0; i < f; ++i)\n        z = z * (r -\
    \ i) % mod;\n    for (U i = 2; i <= n - f; ++i)\n        z = z * i % mod;\n  \
    \  return static_cast<std::uint32_t>(z);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonAndPrivateRoundStock.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CommonAndPrivateRoundStock.hpp.html\n\
    #include <cstdint>\n#include <numeric>\n#include <span>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline std::uint32_t common_and_private_round_stock(std::uint32_t\
    \ pool, std::span<const std::uint32_t> a,\n                                  \
    \                  std::uint32_t mod = 998244353) {\n    using U = std::uint64_t;\n\
    \    auto n = a.size();\n    if (!n || n > 1000000 || !mod)\n        throw std::invalid_argument(\"\
    stock/mod\");\n    U tot = std::accumulate(a.begin(), a.end(), U(pool)), q = tot\
    \ / n, r = tot % n, f = 0;\n    for (auto x : a) {\n        if (x > q + 1)\n \
    \           return 0;\n        f += x > q;\n    }\n    if (f > r)\n        return\
    \ 0;\n    U z = 1 % mod;\n    for (U i = 0; i < f; ++i)\n        z = z * (r -\
    \ i) % mod;\n    for (U i = 2; i <= n - f; ++i)\n        z = z * i % mod;\n  \
    \  return static_cast<std::uint32_t>(z);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CommonAndPrivateRoundStock.hpp
  requiredBy:
  - tests/multiset_expansion_33.cpp
  - tests/multiset_expansion_33_samples.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CommonAndPrivateRoundStock.hpp
layout: document
title: "\u5171\u6709\u30FB\u500B\u5225\u306E\u975E\u8CA0\u6574\u6570\u6B8B\u91CF\u3092\
  \u5DE1\u56DE\u9806\u306B\u5168\u6D88\u8CBB\u3067\u304D\u308B\u9806\u5217\u6570"
---

担当者は自分の順に、共用か自分専用の箱から一つ消費する。途中で手を飛ばさず全在庫を使い切る。 条件を満たす巡回順の総数を、指定法で返す。

## API

`common_and_private_round_stock(pool,private_stock,mod=998244353)`。担当者1〜100万人、法は正の32ビット整数。

~~~cpp
#include "daily/algorithm/CommonAndPrivateRoundStock.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>s{2,0,0};assert(common_and_private_round_stock(2,s)==2);
}
~~~

## 正当性と計算量

総個数を人数で割ると全員の担当手数は商か商+1。専用在庫が手数以下の場合に限り専用を先に消費して残りを共有で埋められる。手数を一つ多く必要とする人を先頭の余り枠に置き、それ以外を残席に並べる。

時間 $O(N)$、空間 $O(1)$。
