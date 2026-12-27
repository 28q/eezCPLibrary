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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleIncrementPair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleIncrementPair.hpp
  bundledCode: "#line 2 \"daily/algorithm/DivisibleIncrementPair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleIncrementPair.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct DivisiblePairAdditions {\n    std::uint64_t total, first, second;\n\
    };\ninline DivisiblePairAdditions divisible_increment_pair(std::uint32_t a, std::uint32_t\
    \ b) {\n    using U = std::uint64_t;\n    if (!a || !b || a > 1000000000 || b\
    \ > 1000000000)\n        throw std::out_of_range(\"positive values <=1e9\");\n\
    \    DivisiblePairAdditions best{std::numeric_limits<U>::max(), 0, 0};\n    for\
    \ (U s = a;;) {\n        U q = (b - 1) / s, x = s - a, y = (q + 1) * s - b;\n\
    \        if (x + y < best.total)\n            best = {x + y, x, y};\n        if\
    \ (!q)\n            break;\n        s = (b - 1) / q + 1;\n    }\n    return best;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleIncrementPair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleIncrementPair.hpp.html\n\
    #include <cstdint>\n#include <limits>\n#include <stdexcept>\n\nnamespace eez::daily\
    \ {\nstruct DivisiblePairAdditions {\n    std::uint64_t total, first, second;\n\
    };\ninline DivisiblePairAdditions divisible_increment_pair(std::uint32_t a, std::uint32_t\
    \ b) {\n    using U = std::uint64_t;\n    if (!a || !b || a > 1000000000 || b\
    \ > 1000000000)\n        throw std::out_of_range(\"positive values <=1e9\");\n\
    \    DivisiblePairAdditions best{std::numeric_limits<U>::max(), 0, 0};\n    for\
    \ (U s = a;;) {\n        U q = (b - 1) / s, x = s - a, y = (q + 1) * s - b;\n\
    \        if (x + y < best.total)\n            best = {x + y, x, y};\n        if\
    \ (!q)\n            break;\n        s = (b - 1) / q + 1;\n    }\n    return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DivisibleIncrementPair.hpp
  requiredBy:
  - tests/multiset_expansion_21.cpp
  - tests/multiset_expansion_21_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DivisibleIncrementPair.hpp
layout: document
title: "\u4E8C\u3064\u306E\u6B63\u6574\u6570\u306B\u52A0\u7B97\u3057\u3001\u5F8C\u8005\
  \u304C\u524D\u8005\u306E\u500D\u6570\u3068\u306A\u308B\u6700\u5C0F\u7DCF\u5897\u52A0\
  \u91CF\u3092\u6C42\u3081\u308B"
---

正整数 $A,B$ にそれぞれ任意の非負整数を足す。二つ目を一つ目の正の倍数にしたい。 最小の総増加量と二数それぞれの増加量を返す。

## API

`divisible_increment_pair(a,b)`。$1\le A,B\le10^9$。元から倍数なら両加算は0。

~~~cpp
#include "daily/algorithm/DivisibleIncrementPair.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=divisible_increment_pair(11,23); assert(z.total==2 && z.first==1 && z.second==1);
}
~~~

## 正当性と計算量

一つ目を $s\ge A$ と固定すると最小の二つ目は $s\lceil B/s\rceil$。この商が同じ区間では費用が $s$ とともに増える。$\lceil B/s\rceil=1+\lfloor(B-1)/s\rfloor$ を使い、商一定区間の左端だけを評価する。$s\ge B$ では最初の候補だけで十分。

時間 $O(\sqrt B)$、空間 $O(1)$。
