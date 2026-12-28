---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_34.cpp
    title: tests/multiset_expansion_34.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_34_samples.cpp
    title: tests/multiset_expansion_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UncountedBallotMajority.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UncountedBallotMajority.hpp
  bundledCode: "#line 2 \"daily/algorithm/UncountedBallotMajority.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UncountedBallotMajority.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::array<std::uint64_t, 3> uncounted_ballot_majority(unsigned\
    \ total, unsigned first,\n                                                   \
    \           unsigned second, unsigned percent) {\n    using U = std::uint64_t;\n\
    \    if (U(first) + second > total || percent > 100)\n        throw std::invalid_argument(\"\
    ballot count\");\n    unsigned n = total - first - second;\n    if (n > 62)\n\
    \        throw std::length_error(\"remaining votes\");\n    std::vector<U> d(n\
    \ + 1);\n    d[0] = 1;\n    for (unsigned i = 1; i <= n; ++i)\n        for (unsigned\
    \ j = i; j; --j)\n            d[j] += d[j - 1];\n    U w = 0, all = U{1} << n;\n\
    \    for (unsigned j = 0; j <= n; ++j)\n        if (U(first) + j > total / 2)\n\
    \            w += d[j];\n    return {w, all, w > (all / 100) * percent + (all\
    \ % 100) * percent / 100};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UncountedBallotMajority.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UncountedBallotMajority.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::daily {\ninline std::array<std::uint64_t, 3> uncounted_ballot_majority(unsigned\
    \ total, unsigned first,\n                                                   \
    \           unsigned second, unsigned percent) {\n    using U = std::uint64_t;\n\
    \    if (U(first) + second > total || percent > 100)\n        throw std::invalid_argument(\"\
    ballot count\");\n    unsigned n = total - first - second;\n    if (n > 62)\n\
    \        throw std::length_error(\"remaining votes\");\n    std::vector<U> d(n\
    \ + 1);\n    d[0] = 1;\n    for (unsigned i = 1; i <= n; ++i)\n        for (unsigned\
    \ j = i; j; --j)\n            d[j] += d[j - 1];\n    U w = 0, all = U{1} << n;\n\
    \    for (unsigned j = 0; j <= n; ++j)\n        if (U(first) + j > total / 2)\n\
    \            w += d[j];\n    return {w, all, w > (all / 100) * percent + (all\
    \ % 100) * percent / 100};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UncountedBallotMajority.hpp
  requiredBy:
  - tests/multiset_expansion_34_samples.cpp
  - tests/multiset_expansion_34.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UncountedBallotMajority.hpp
layout: document
title: "\u4E8C\u5019\u88DC\u306E\u958B\u7968\u9014\u4E2D\u3067\u3001\u72EC\u7ACB\u306A\
  \u6B8B\u7968\u306B\u3088\u308B\u904E\u534A\u6570\u78BA\u7387\u3092\u53B3\u5BC6\u306B\
  \u6C42\u3081\u308B"
---

総票数、開票済みの二候補の票数を与える。未開票の各票は公平な独立二択で、同数は勝利に含めない。 勝利票列数と全票列数、勝率が指定百分率を厳密に超えるかを返す。

## API

`uncounted_ballot_majority(total,first,second,percent)`。未開票62票以下、閾値0〜100。返却の3要素は勝利列数・全列数・閾値超過0/1。

~~~cpp
#include "daily/algorithm/UncountedBallotMajority.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=uncounted_ballot_majority(3,1,1,50);assert(z[0]==1 && z[1]==2 && !z[2]);
}
~~~

## 正当性と計算量

未開票 $U$ 枚で第一候補が $k$ 票得るパターン数をPascalの加法で求める。過半数になる項を合計する。百分率との比較は全列数を100で割って積のあふれを防ぐ。

未開票数 $U$ に対して時間 $O(U^2)$、空間 $O(U)$。
