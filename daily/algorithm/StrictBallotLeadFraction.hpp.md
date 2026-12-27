---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_18.cpp
    title: tests/multiset_expansion_18.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_18_samples.cpp
    title: tests/multiset_expansion_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrictBallotLeadFraction.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictBallotLeadFraction.hpp
  bundledCode: "#line 2 \"daily/algorithm/StrictBallotLeadFraction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictBallotLeadFraction.hpp.html\n\
    #include <cstdint>\n#include <numeric>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t, std::uint64_t> strict_ballot_lead_fraction(std::uint32_t\
    \ a, std::uint32_t b) {\n    if (!a && !b)\n        return {1, 1};\n    if (a\
    \ <= b)\n        return {0, 1};\n    std::uint64_t n = a - b, d = std::uint64_t(a)\
    \ + b, g = std::gcd(n, d);\n    return {n / g, d / g};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictBallotLeadFraction.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StrictBallotLeadFraction.hpp.html\n\
    #include <cstdint>\n#include <numeric>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::pair<std::uint64_t, std::uint64_t> strict_ballot_lead_fraction(std::uint32_t\
    \ a, std::uint32_t b) {\n    if (!a && !b)\n        return {1, 1};\n    if (a\
    \ <= b)\n        return {0, 1};\n    std::uint64_t n = a - b, d = std::uint64_t(a)\
    \ + b, g = std::gcd(n, d);\n    return {n / g, d / g};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrictBallotLeadFraction.hpp
  requiredBy:
  - tests/multiset_expansion_18_samples.cpp
  - tests/multiset_expansion_18.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrictBallotLeadFraction.hpp
layout: document
title: "\u4E8C\u5019\u88DC\u3078\u306E\u65E2\u77E5\u306E\u7968\u3092\u7121\u4F5C\u70BA\
  \u9806\u306B\u958B\u304D\u3001\u5168\u63A5\u982D\u8F9E\u3067\u5148\u884C\u3059\u308B\
  \u78BA\u7387\u3092\u5206\u6570\u3067\u8FD4\u3059"
---

二候補の票数が与えられ、全投票用紙を一様ランダムな順に開票する。最初の候補が毎回の開票直後に厳密にリードする必要がある。 条件を満たす確率の既約分子・分母を返す。

## API

`strict_ballot_lead_fraction(a,b)`。非負32ビット票数。空列については判定すべき非空接頭辞がないため確率1。

~~~cpp
#include "daily/algorithm/StrictBallotLeadFraction.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto [p,q]=strict_ballot_lead_fraction(7,3); assert(p==2 && q==5);
}
~~~

## 正当性と計算量

最終的に $a\le b$ なら非空列で成立しない。$a>b$ のとき先頭はA票で、以後の接頭辞は残り列でA票数がB票数以上という条件になる。反射原理で有効列数は $\binom{a+b-1}{b}-\binom{a+b-1}{b-1}$。全列数 $\binom{a+b}b$ で割れば $(a-b)/(a+b)$ となる。

既約化を含め時間 $O(\log(a+b))$、空間 $O(1)$。
