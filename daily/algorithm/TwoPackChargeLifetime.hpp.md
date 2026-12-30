---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_28.cpp
    title: tests/multiset_expansion_28.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_28_samples.cpp
    title: tests/multiset_expansion_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPackChargeLifetime.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPackChargeLifetime.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoPackChargeLifetime.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPackChargeLifetime.hpp.html\n\
    #include <cstdint>\n\nnamespace eez::daily {\ninline std::uint64_t two_pack_charge_lifetime(std::uint32_t\
    \ a, std::uint32_t b) {\n    if (!a || !b || (a == 1 && b == 1))\n        return\
    \ 0;\n    return std::uint64_t(a) + b - (a % 3 == b % 3 ? 3 : 2);\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPackChargeLifetime.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPackChargeLifetime.hpp.html\n\
    #include <cstdint>\n\nnamespace eez::daily {\ninline std::uint64_t two_pack_charge_lifetime(std::uint32_t\
    \ a, std::uint32_t b) {\n    if (!a || !b || (a == 1 && b == 1))\n        return\
    \ 0;\n    return std::uint64_t(a) + b - (a % 3 == b % 3 ? 3 : 2);\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoPackChargeLifetime.hpp
  requiredBy:
  - tests/multiset_expansion_28.cpp
  - tests/multiset_expansion_28_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoPackChargeLifetime.hpp
layout: document
title: "\u4E8C\u8CC7\u6E90\u306E\u4EA4\u4E92\u5145\u653E\u96FB\u306B\u3088\u308B\u6700\
  \u5927\u7D99\u7D9A\u6642\u9593"
---

毎分、一方の電池を1充電し、他方から2消費する。開始時に両方が正で、消費側に2以上ある分だけ動かせる。消費側が0になる最後の一分も数える。 どちらを充電するかを自由に選んだ最大分数を返す。

## API

`two_pack_charge_lifetime(a,b)`。初期残量は非負32ビット、既に0があれば時間0。

~~~cpp
#include "daily/algorithm/TwoPackChargeLifetime.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(two_pack_charge_lifetime(4,4)==5);
}
~~~

## 正当性と計算量

和は毎分1減り、差の3での剰余は不変。大きい方を消費し続けると最大残量2以下まで両方正で保て、最後は(0,2)か(0,3)となる。(1,1)は初期状態以外では入れない。二本の残量が3を法として等しいときだけ終端和3、他は2。これ以上は消費できない。

時間・空間 $O(1)$。
