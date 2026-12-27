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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualTableDrawSchedule.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualTableDrawSchedule.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualTableDrawSchedule.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualTableDrawSchedule.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\nclass EqualTableDrawSchedule\
    \ {\n    std::uint32_t n_;\n\n  public:\n    explicit EqualTableDrawSchedule(std::uint32_t\
    \ n) : n_(n) {\n        if (!n)\n            throw std::invalid_argument(\"positive\
    \ team count\");\n    }\n    std::uint32_t draws() const { return n_ % 2 ? 0 :\
    \ n_ / 2; }\n    int result(std::uint32_t i, std::uint32_t j) const {\n      \
    \  if (i >= n_ || j >= n_ || i == j)\n            throw std::out_of_range(\"distinct\
    \ teams\");\n        std::uint64_t d = (std::uint64_t(j) + n_ - i) % n_;\n   \
    \     return 2 * d < n_ ? 1 : 2 * d == n_ ? 0 : -1;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualTableDrawSchedule.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualTableDrawSchedule.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\nclass EqualTableDrawSchedule\
    \ {\n    std::uint32_t n_;\n\n  public:\n    explicit EqualTableDrawSchedule(std::uint32_t\
    \ n) : n_(n) {\n        if (!n)\n            throw std::invalid_argument(\"positive\
    \ team count\");\n    }\n    std::uint32_t draws() const { return n_ % 2 ? 0 :\
    \ n_ / 2; }\n    int result(std::uint32_t i, std::uint32_t j) const {\n      \
    \  if (i >= n_ || j >= n_ || i == j)\n            throw std::out_of_range(\"distinct\
    \ teams\");\n        std::uint64_t d = (std::uint64_t(j) + n_ - i) % n_;\n   \
    \     return 2 * d < n_ ? 1 : 2 * d == n_ ? 0 : -1;\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualTableDrawSchedule.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualTableDrawSchedule.hpp
layout: document
title: "\u5168\u30C1\u30FC\u30E0\u304C\u540C\u70B9\u306B\u306A\u308B\u7DCF\u5F53\u305F\
  \u308A\u306E\u7D50\u679C\u3092\u6700\u5C11\u5F15\u304D\u5206\u3051\u6570\u3067\u69CB\
  \u6210\u3059\u308B"
---

全チームが他の各チームと一試合ずつ対戦する。勝ちは3点、引き分けは双方1点、負けは0点。 全員同点となる結果のうち引き分けが最少のものを定数時間で個別照会できる形で返す。

## API

`EqualTableDrawSchedule(n)` の `draws()` は引分数、`result(i,j)` は $i$ の勝ち・引分・負けを1,0,-1で返す。チーム数は正、同一チームとの対戦は例外。

~~~cpp
#include "daily/algorithm/EqualTableDrawSchedule.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    EqualTableDrawSchedule t(4); assert(t.draws()==2 && t.result(0,2)==0 && t.result(0,1)==1);
}
~~~

## 正当性と計算量

チームを円に並べ、時計回りの短い側が勝つ。正反対なら引き分け。全員の勝・分・負数が等しい。引分数を $d$ とすると、総得点 $3N(N-1)/2-d$ は $N$ の倍数でなければならず、偶数チームでは $d\equiv N/2\pmod N$、奇数では0件が最小。

準備・一対戦の照会ともに時間・空間 $O(1)$。
