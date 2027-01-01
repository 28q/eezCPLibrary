---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_26.cpp
    title: tests/multiset_expansion_26.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_26_samples.cpp
    title: tests/multiset_expansion_26_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumLargerNumeratorRemainder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumLargerNumeratorRemainder.hpp
  bundledCode: "#line 2 \"daily/algorithm/MaximumLargerNumeratorRemainder.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumLargerNumeratorRemainder.hpp.html\n\
    #include <algorithm>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct LargerNumeratorRemainder {\n\
    \    unsigned remainder, numerator, denominator;\n};\ninline std::optional<LargerNumeratorRemainder>\n\
    maximum_larger_numerator_remainder(std::span<const unsigned> a) {\n    if (a.empty())\n\
    \        return std::nullopt;\n    unsigned v = *std::max_element(a.begin(), a.end());\n\
    \    if (v > 1000000)\n        throw std::out_of_range(\"value limit\");\n   \
    \ std::vector<unsigned> prev(v + 1);\n    for (auto x : a) {\n        if (!x)\n\
    \            throw std::invalid_argument(\"positive value\");\n        prev[x]\
    \ = x;\n    }\n    for (unsigned i = 1; i <= v; ++i)\n        if (!prev[i])\n\
    \            prev[i] = prev[i - 1];\n    LargerNumeratorRemainder z{0, a.front(),\
    \ a.front()};\n    for (unsigned d = 1; d <= v; ++d)\n        if (prev[d] == d)\
    \ {\n            for (unsigned top = 2 * d; top <= v + d; top += d) {\n      \
    \          auto x = prev[std::min(v, top - 1)];\n                if (x >= top\
    \ - d && x % d > z.remainder)\n                    z = {x % d, x, d};\n      \
    \      }\n        }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumLargerNumeratorRemainder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumLargerNumeratorRemainder.hpp.html\n\
    #include <algorithm>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct LargerNumeratorRemainder {\n\
    \    unsigned remainder, numerator, denominator;\n};\ninline std::optional<LargerNumeratorRemainder>\n\
    maximum_larger_numerator_remainder(std::span<const unsigned> a) {\n    if (a.empty())\n\
    \        return std::nullopt;\n    unsigned v = *std::max_element(a.begin(), a.end());\n\
    \    if (v > 1000000)\n        throw std::out_of_range(\"value limit\");\n   \
    \ std::vector<unsigned> prev(v + 1);\n    for (auto x : a) {\n        if (!x)\n\
    \            throw std::invalid_argument(\"positive value\");\n        prev[x]\
    \ = x;\n    }\n    for (unsigned i = 1; i <= v; ++i)\n        if (!prev[i])\n\
    \            prev[i] = prev[i - 1];\n    LargerNumeratorRemainder z{0, a.front(),\
    \ a.front()};\n    for (unsigned d = 1; d <= v; ++d)\n        if (prev[d] == d)\
    \ {\n            for (unsigned top = 2 * d; top <= v + d; top += d) {\n      \
    \          auto x = prev[std::min(v, top - 1)];\n                if (x >= top\
    \ - d && x % d > z.remainder)\n                    z = {x % d, x, d};\n      \
    \      }\n        }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MaximumLargerNumeratorRemainder.hpp
  requiredBy:
  - tests/multiset_expansion_26.cpp
  - tests/multiset_expansion_26_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumLargerNumeratorRemainder.hpp
layout: document
title: "\u5206\u5B50\u304C\u5206\u6BCD\u4EE5\u4E0A\u3068\u306A\u308B\u888B\u5185\u306E\
  \u4E8C\u5024\u3092\u9078\u3073\u3001\u4F59\u308A\u3092\u6700\u5927\u5316\u3059\u308B"
---

明示された正整数の袋から分子・分母を選ぶ。同じ要素を二度用いてよいが、分子は分母以上でなければならない。 整数除算の余りの最大値と、それを達成する分子・分母を返す。空なら解なし。

## API

`maximum_larger_numerator_remainder(values)`。値は1〜100万。個数ではなく値域を使う。

~~~cpp
#include "daily/algorithm/MaximumLargerNumeratorRemainder.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned> a{3,4,5}; auto z=maximum_larger_numerator_remainder(a); assert(z && z->remainder==2);
}
~~~

## 正当性と計算量

各分母 $d$ について、商が $q$ の帯 $[qd,(q+1)d)$ では分子が大きいほど余りが大きい。各帯上端の直前に存在する最大値を前処理で引く。異なる分母全体の帯数は調和和で抑えられる。

最大入力値 $V$ として時間 $O(N+V\log(V+1))$、空間 $O(V)$。
