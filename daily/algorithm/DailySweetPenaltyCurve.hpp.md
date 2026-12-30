---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_25.cpp
    title: tests/multiset_expansion_25.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_25_samples.cpp
    title: tests/multiset_expansion_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DailySweetPenaltyCurve.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailySweetPenaltyCurve.hpp
  bundledCode: "#line 2 \"daily/algorithm/DailySweetPenaltyCurve.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DailySweetPenaltyCurve.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint64_t> daily_sweet_penalty_curve(std::span<const\
    \ std::uint32_t> a, std::size_t m) {\n    if (!m)\n        throw std::invalid_argument(\"\
    positive daily capacity\");\n    using U = std::uint64_t;\n    constexpr U top\
    \ = std::numeric_limits<U>::max();\n    std::vector<std::uint32_t> p(a.begin(),\
    \ a.end());\n    std::sort(p.begin(), p.end());\n    std::vector<U> z(a.size()\
    \ + 1);\n    U sum = 0;\n    for (std::size_t k = 1; k <= p.size(); ++k) {\n \
    \       if (p[k - 1] > top - sum)\n            throw std::overflow_error(\"prefix\
    \ sum\");\n        sum += p[k - 1];\n        U prev = k > m ? z[k - m] : 0;\n\
    \        if (prev > top - sum)\n            throw std::overflow_error(\"daily\
    \ score\");\n        z[k] = sum + prev;\n    }\n    return z;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DailySweetPenaltyCurve.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DailySweetPenaltyCurve.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint64_t> daily_sweet_penalty_curve(std::span<const\
    \ std::uint32_t> a, std::size_t m) {\n    if (!m)\n        throw std::invalid_argument(\"\
    positive daily capacity\");\n    using U = std::uint64_t;\n    constexpr U top\
    \ = std::numeric_limits<U>::max();\n    std::vector<std::uint32_t> p(a.begin(),\
    \ a.end());\n    std::sort(p.begin(), p.end());\n    std::vector<U> z(a.size()\
    \ + 1);\n    U sum = 0;\n    for (std::size_t k = 1; k <= p.size(); ++k) {\n \
    \       if (p[k - 1] > top - sum)\n            throw std::overflow_error(\"prefix\
    \ sum\");\n        sum += p[k - 1];\n        U prev = k > m ? z[k - m] : 0;\n\
    \        if (prev > top - sum)\n            throw std::overflow_error(\"daily\
    \ score\");\n        z[k] = sum + prev;\n    }\n    return z;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DailySweetPenaltyCurve.hpp
  requiredBy:
  - tests/multiset_expansion_25.cpp
  - tests/multiset_expansion_25_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DailySweetPenaltyCurve.hpp
layout: document
title: "\u9078\u629E\u9806\u306E\u7DDA\u5F62\u4FA1\u683C\u5897\u5206\u306B\u5BFE\u3059\
  \u308B\u5168\u9078\u629E\u500B\u6570\u5225\u306E\u6700\u5C0F\u7DCF\u8CBB\u7528"
---

各菓子は一個だけあり、一日に高々 $M$ 個を選べる。日 $d$ は1始まり、価値 $x$ の菓子をその日に選ぶ負担は $dx$。 ちょうど $k$ 個を選ぶ最小負担を $k=0,\ldots,N$ について返す。

## API

`daily_sweet_penalty_curve(values,m)`。$M$ は正、価値は32ビット非負。正確な答えが64ビットを超える場合は例外。

~~~cpp
#include "daily/algorithm/DailySweetPenaltyCurve.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,1,2}; assert((daily_sweet_penalty_curve(a,2)==std::vector<std::uint64_t>{0,1,3,7}));
}
~~~

## 正当性と計算量

安い方から $k$ 個を選び、その中では高いものを早い日に食べるのが交換法により最善。その $k$ 個にまず一日分を課し、大きい方から $M$ 個を除いた前方にはさらに同じ問題の費用が掛かる。整列した接頭和と $M$ 個前の答えだけで全件を計算できる。

時間 $O(N\log N)$、空間 $O(N)$。
