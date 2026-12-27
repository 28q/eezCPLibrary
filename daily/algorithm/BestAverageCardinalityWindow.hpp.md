---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_20.cpp
    title: tests/multiset_expansion_20.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_20_samples.cpp
    title: tests/multiset_expansion_20_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BestAverageCardinalityWindow.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestAverageCardinalityWindow.hpp
  bundledCode: "#line 2 \"daily/algorithm/BestAverageCardinalityWindow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BestAverageCardinalityWindow.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct BestAverageCount {\n    std::int64_t\
    \ numerator;\n    std::uint64_t denominator, ways;\n};\ninline BestAverageCount\
    \ best_average_cardinality_window(std::vector<std::int64_t> v, unsigned a, unsigned\
    \ b) {\n    using U = std::uint64_t;\n    if (!a || a > b || b > v.size() || v.size()\
    \ > 50)\n        throw std::invalid_argument(\"1<=a<=b<=n<=50\");\n    for (auto\
    \ x : v)\n        if (x < -1000000000000000LL || x > 1000000000000000LL)\n   \
    \         throw std::out_of_range(\"value bound\");\n    std::sort(v.rbegin(),\
    \ v.rend());\n    std::int64_t sum = std::accumulate(v.begin(), v.begin() + a,\
    \ std::int64_t(0)),\n                 g = std::gcd(sum, std::int64_t(a));\n  \
    \  auto x = v[a - 1];\n    auto total = static_cast<unsigned>(std::count(v.begin(),\
    \ v.end(), x)),\n         take = static_cast<unsigned>(std::count(v.begin(), v.begin()\
    \ + a, x));\n    std::vector<U> comb(total + 1);\n    comb[0] = 1;\n    for (unsigned\
    \ i = 1; i <= total; ++i)\n        for (unsigned j = i; j; --j)\n            comb[j]\
    \ += comb[j - 1];\n    U ways = comb[take];\n    if (v[0] == x)\n        for (unsigned\
    \ h = a + 1; h <= std::min(total, b); ++h)\n            ways += comb[h];\n   \
    \ return {sum / g, U(a / g), ways};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestAverageCardinalityWindow.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BestAverageCardinalityWindow.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <numeric>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct BestAverageCount {\n    std::int64_t\
    \ numerator;\n    std::uint64_t denominator, ways;\n};\ninline BestAverageCount\
    \ best_average_cardinality_window(std::vector<std::int64_t> v, unsigned a, unsigned\
    \ b) {\n    using U = std::uint64_t;\n    if (!a || a > b || b > v.size() || v.size()\
    \ > 50)\n        throw std::invalid_argument(\"1<=a<=b<=n<=50\");\n    for (auto\
    \ x : v)\n        if (x < -1000000000000000LL || x > 1000000000000000LL)\n   \
    \         throw std::out_of_range(\"value bound\");\n    std::sort(v.rbegin(),\
    \ v.rend());\n    std::int64_t sum = std::accumulate(v.begin(), v.begin() + a,\
    \ std::int64_t(0)),\n                 g = std::gcd(sum, std::int64_t(a));\n  \
    \  auto x = v[a - 1];\n    auto total = static_cast<unsigned>(std::count(v.begin(),\
    \ v.end(), x)),\n         take = static_cast<unsigned>(std::count(v.begin(), v.begin()\
    \ + a, x));\n    std::vector<U> comb(total + 1);\n    comb[0] = 1;\n    for (unsigned\
    \ i = 1; i <= total; ++i)\n        for (unsigned j = i; j; --j)\n            comb[j]\
    \ += comb[j - 1];\n    U ways = comb[take];\n    if (v[0] == x)\n        for (unsigned\
    \ h = a + 1; h <= std::min(total, b); ++h)\n            ways += comb[h];\n   \
    \ return {sum / g, U(a / g), ways};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BestAverageCardinalityWindow.hpp
  requiredBy:
  - tests/multiset_expansion_20.cpp
  - tests/multiset_expansion_20_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BestAverageCardinalityWindow.hpp
layout: document
title: "\u9078\u629E\u6570\u304C\u533A\u9593\u5185\u306B\u3042\u308B\u90E8\u5206\u96C6\
  \u5408\u306E\u6700\u826F\u5E73\u5747\u5024\u3068\u305D\u306E\u9054\u6210\u96C6\u5408\
  \u6570\u3092\u6C42\u3081\u308B"
---

整数価値の品から $A$ 個以上 $B$ 個以下を選ぶ。品は同じ価値でも添字で区別する。 平均値の最大を既約分数で表し、それを達成する集合数を正確に返す。

## API

`best_average_cardinality_window(values,a,b)`。$1\le A\le B\le N\le50$、価値の絶対値は $10^{15}$ 以下。和・組合せ数とも整数で計算する。

~~~cpp
#include "daily/algorithm/BestAverageCardinalityWindow.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=best_average_cardinality_window({6,6,6,2},2,3); assert(z.numerator==6 && z.denominator==1 && z.ways==4);
}
~~~

## 正当性と計算量

平均は大きい順に $A$ 個を取れば最大。境界値が最高値より低いなら、さらに取ると平均が下がるため、境界と同値の品の選択だけが自由。境界値が最高値なら、最高値の品だけを $A$ から許される上限まで取る全選び方を数える。

時間 $O(N^2)$、空間 $O(N)$。
