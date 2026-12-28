---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_37.cpp
    title: tests/multiset_expansion_37.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_37_samples.cpp
    title: tests/multiset_expansion_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TernaryContestPairScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TernaryContestPairScore.hpp
  bundledCode: "#line 2 \"daily/algorithm/TernaryContestPairScore.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TernaryContestPairScore.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline std::int64_t ternary_contest_pair_score(std::array<std::uint32_t,\
    \ 3> a,\n                                               std::array<std::uint32_t,\
    \ 3> b) {\n    using I = std::int64_t;\n    if (I(a[0]) + a[1] + a[2] != I(b[0])\
    \ + b[1] + b[2])\n        throw std::invalid_argument(\"card counts\");\n    I\
    \ wins = std::min(a[2], b[1]);\n    return 2 * (wins - std::max<I>(0, I(b[2])\
    \ - a[0] - a[2] + wins));\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TernaryContestPairScore.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TernaryContestPairScore.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstdint>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\ninline std::int64_t ternary_contest_pair_score(std::array<std::uint32_t,\
    \ 3> a,\n                                               std::array<std::uint32_t,\
    \ 3> b) {\n    using I = std::int64_t;\n    if (I(a[0]) + a[1] + a[2] != I(b[0])\
    \ + b[1] + b[2])\n        throw std::invalid_argument(\"card counts\");\n    I\
    \ wins = std::min(a[2], b[1]);\n    return 2 * (wins - std::max<I>(0, I(b[2])\
    \ - a[0] - a[2] + wins));\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TernaryContestPairScore.hpp
  requiredBy:
  - tests/multiset_expansion_37.cpp
  - tests/multiset_expansion_37_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TernaryContestPairScore.hpp
layout: document
title: "\u4E09\u6BB5\u968E\u306E\u672D\u3092\u4E00\u5BFE\u4E00\u306B\u5BFE\u6226\u3055\
  \u305B\u3001\u7B26\u53F7\u4ED8\u304D\u5F97\u70B9\u3092\u6700\u5927\u5316\u3059\u308B"
---

双方に0,1,2の札が与えられる。札 $x,y$ の対戦で $x>y$ なら $xy$ 点、同値なら0点、それ以外は $-xy$ 点を得る。 一対一の全組合せのうち最大の合計点を返す。

## API

`ternary_contest_pair_score(first,second)`。配列は各値の枚数（非負32ビット）。総枚数が異なれば例外。

~~~cpp
#include "daily/algorithm/TernaryContestPairScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::array<std::uint32_t,3>a{0,2,1},b{1,1,1};assert(ternary_contest_pair_score(a,b)==0);
}
~~~

## 正当性と計算量

正得点は(2,1)、負得点は(1,2)だけで、絶対値は2。2対1を可能な限り作っても交換で損をしない。次いで相手の残りの2を自分の0または余った2で中和し、余った分だけが負となる。

時間・空間 $O(1)$。
