---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_36.cpp
    title: tests/multiset_expansion_36.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_36_samples.cpp
    title: tests/multiset_expansion_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MissingMarkedUpPriceRank.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MissingMarkedUpPriceRank.hpp
  bundledCode: "#line 2 \"daily/algorithm/MissingMarkedUpPriceRank.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MissingMarkedUpPriceRank.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t missing_marked_up_price_rank(std::uint32_t d, std::uint32_t\
    \ t, std::uint64_t k) {\n    using U = std::uint64_t;\n    U p = U(d) + t;\n \
    \   if (!k || !d || !t || p > std::numeric_limits<std::uint32_t>::max())\n   \
    \     throw std::invalid_argument(\"positive bounded scale\");\n    auto q = (k\
    \ - 1) / t, r = (k - 1) % t + 1, tail = (p * r - 1) / t;\n    if (q > (std::numeric_limits<U>::max()\
    \ - tail) / p)\n        throw std::overflow_error(\"rank\");\n    return q * p\
    \ + tail;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MissingMarkedUpPriceRank.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MissingMarkedUpPriceRank.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t missing_marked_up_price_rank(std::uint32_t d, std::uint32_t\
    \ t, std::uint64_t k) {\n    using U = std::uint64_t;\n    U p = U(d) + t;\n \
    \   if (!k || !d || !t || p > std::numeric_limits<std::uint32_t>::max())\n   \
    \     throw std::invalid_argument(\"positive bounded scale\");\n    auto q = (k\
    \ - 1) / t, r = (k - 1) % t + 1, tail = (p * r - 1) / t;\n    if (q > (std::numeric_limits<U>::max()\
    \ - tail) / p)\n        throw std::overflow_error(\"rank\");\n    return q * p\
    \ + tail;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MissingMarkedUpPriceRank.hpp
  requiredBy:
  - tests/multiset_expansion_36.cpp
  - tests/multiset_expansion_36_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MissingMarkedUpPriceRank.hpp
layout: document
title: "\u4E00\u5B9A\u5272\u5408\u3092\u4E0A\u4E57\u305B\u3057\u3066\u5207\u308A\u6368\
  \u3066\u305F\u4FA1\u683C\u306B\u73FE\u308C\u306A\u3044\u7B2C $k$ \u306E\u6B63\u6574\
  \u6570\u3092\u6C42\u3081\u308B"
---

正の元値 $i$ に対し表示価格は $\lfloor(D+T)i/D\rfloor$ となる。 どの元値からも現れない正整数を小さい順に並べた第 $k$ 項を返す。

## API

`missing_marked_up_price_rank(d,t,k)`。すべて正、$D+T\le2^{32}-1$。答えが64ビットを超える場合のみoverflow_error。

~~~cpp
#include "daily/algorithm/MissingMarkedUpPriceRank.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(missing_marked_up_price_rank(100,10,1)==10);
}
~~~

## 正当性と計算量

幅 $D+T$ にちょうど $T$ 個の欠番がある。さらに $x$ 以下に現れる正価格の数は $\lceil D(x+1)/(D+T)\rceil-1$ なので、第 $k$ 欠番は $\lceil k(D+T)/T\rceil-1$。商と余りに分けて積の桁あふれを防ぐ。

時間・空間 $O(1)$。
