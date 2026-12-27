---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_21.cpp
    title: tests/multiset_expansion_21.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_21_samples.cpp
    title: tests/multiset_expansion_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreePairProductBound.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreePairProductBound.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreePairProductBound.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreePairProductBound.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint32_t\
    \ three_pair_product_bound(std::uint32_t n, std::uint32_t mod = 998244353) {\n\
    \    if (n > 1000000000 || !mod)\n        throw std::invalid_argument(\"product\
    \ bound and modulus\");\n    using U = std::uint64_t;\n    U ans = 0;\n    for\
    \ (U b = 1; b * b <= n; ++b) {\n        U bigger = n / b - b;\n        ans = (ans\
    \ + 1 + 3 * (b - 1) + bigger * (3 + 6 * (b - 1))) % mod;\n    }\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreePairProductBound.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreePairProductBound.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline std::uint32_t\
    \ three_pair_product_bound(std::uint32_t n, std::uint32_t mod = 998244353) {\n\
    \    if (n > 1000000000 || !mod)\n        throw std::invalid_argument(\"product\
    \ bound and modulus\");\n    using U = std::uint64_t;\n    U ans = 0;\n    for\
    \ (U b = 1; b * b <= n; ++b) {\n        U bigger = n / b - b;\n        ans = (ans\
    \ + 1 + 3 * (b - 1) + bigger * (3 + 6 * (b - 1))) % mod;\n    }\n    return static_cast<std::uint32_t>(ans);\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreePairProductBound.hpp
  requiredBy:
  - tests/multiset_expansion_21.cpp
  - tests/multiset_expansion_21_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreePairProductBound.hpp
layout: document
title: "\u4E09\u3064\u306E\u7A4D\u306E\u3059\u3079\u3066\u304C\u4E0A\u9650\u4EE5\u4E0B\
  \u306B\u306A\u308B\u6B63\u6574\u6570\u306E\u9806\u5E8F\u4E09\u3064\u7D44\u3092\u6570\
  \u3048\u308B"
---

正整数三つ組 $(x,y,z)$ のそれぞれの二要素積が、すべて $N$ 以下であるものを数える。順番を区別し、等値も許す。 条件を満たす総数を指定法で返す。

## API

`three_pair_product_bound(n,mod=998244353)`。$0\le N\le10^9$、法は任意の正の32ビット整数。

~~~cpp
#include "daily/algorithm/ThreePairProductBound.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(three_pair_product_bound(5)==17 && three_pair_product_bound(5,4)==1);
}
~~~

## 正当性と計算量

値を小さい順 $a\le b\le c$ に並べると制約は $bc\le N$ 一つである。中央値は $b\le\sqrt N$。$c=b$ のとき $a=b$ の一通りと $a<b$ の順序3通り、$c>b$ のとき $a=b$ は3通りで $a<b$ は6通り。各中央値について $c$ の範囲を一括して足す。

時間 $O(\sqrt N)$、空間 $O(1)$。
