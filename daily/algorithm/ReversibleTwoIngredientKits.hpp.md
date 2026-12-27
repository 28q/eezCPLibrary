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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReversibleTwoIngredientKits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReversibleTwoIngredientKits.hpp
  bundledCode: "#line 2 \"daily/algorithm/ReversibleTwoIngredientKits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ReversibleTwoIngredientKits.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\nstruct TwoIngredientKits {\n    std::uint64_t first,\
    \ second;\n};\ninline TwoIngredientKits reversible_two_ingredient_kits(std::uint64_t\
    \ red, std::uint64_t blue,\n                                                 \
    \       std::uint32_t a, std::uint32_t b) {\n    using U = std::uint64_t;\n  \
    \  if (std::max(red, blue) > 1000000000000000000ULL || (!a && !b))\n        throw\
    \ std::invalid_argument(\"kit bounds\");\n    U base = std::min(a, b), d = std::max(a,\
    \ b) - base;\n    auto pack = [&](U t) -> std::optional<TwoIngredientKits> {\n\
    \        if (base && t > std::min(red, blue) / base)\n            return std::nullopt;\n\
    \        if (!d)\n            return TwoIngredientKits{t, 0};\n        U x = std::min(t,\
    \ (red - t * base) / d), y = t - x;\n        if (y > (blue - t * base) / d)\n\
    \            return std::nullopt;\n        return a > b ? TwoIngredientKits{x,\
    \ y} : TwoIngredientKits{y, x};\n    };\n    U lo = 0, hi = (red + blue) / (U(a)\
    \ + b) + 1;\n    while (hi - lo > 1) {\n        auto m = (lo + hi) / 2;\n    \
    \    if (pack(m))\n            lo = m;\n        else\n            hi = m;\n  \
    \  }\n    return *pack(lo);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReversibleTwoIngredientKits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ReversibleTwoIngredientKits.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <optional>\n#include <stdexcept>\n\
    \nnamespace eez::daily {\nstruct TwoIngredientKits {\n    std::uint64_t first,\
    \ second;\n};\ninline TwoIngredientKits reversible_two_ingredient_kits(std::uint64_t\
    \ red, std::uint64_t blue,\n                                                 \
    \       std::uint32_t a, std::uint32_t b) {\n    using U = std::uint64_t;\n  \
    \  if (std::max(red, blue) > 1000000000000000000ULL || (!a && !b))\n        throw\
    \ std::invalid_argument(\"kit bounds\");\n    U base = std::min(a, b), d = std::max(a,\
    \ b) - base;\n    auto pack = [&](U t) -> std::optional<TwoIngredientKits> {\n\
    \        if (base && t > std::min(red, blue) / base)\n            return std::nullopt;\n\
    \        if (!d)\n            return TwoIngredientKits{t, 0};\n        U x = std::min(t,\
    \ (red - t * base) / d), y = t - x;\n        if (y > (blue - t * base) / d)\n\
    \            return std::nullopt;\n        return a > b ? TwoIngredientKits{x,\
    \ y} : TwoIngredientKits{y, x};\n    };\n    U lo = 0, hi = (red + blue) / (U(a)\
    \ + b) + 1;\n    while (hi - lo > 1) {\n        auto m = (lo + hi) / 2;\n    \
    \    if (pack(m))\n            lo = m;\n        else\n            hi = m;\n  \
    \  }\n    return *pack(lo);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReversibleTwoIngredientKits.hpp
  requiredBy:
  - tests/multiset_expansion_24_samples.cpp
  - tests/multiset_expansion_24.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReversibleTwoIngredientKits.hpp
layout: document
title: "\u4E8C\u8272\u306E\u6750\u6599\u6BD4\u3092\u5165\u308C\u66FF\u3048\u3089\u308C\
  \u308B\u4E8C\u7A2E\u985E\u306E\u8D08\u7B54\u30BB\u30C3\u30C8\u3092\u6700\u591A\u6570\
  \u4F5C\u308B"
---

一セットには赤 $A$・青 $B$、または赤 $B$・青 $A$ が必要。二色それぞれの在庫が与えられる。 最多セット数と最初・二番目の配合で作る個数を返す。

## API

`reversible_two_ingredient_kits(red,blue,a,b)`。在庫各 $10^{18}$ 以下、配合は32ビット非負で両方0は禁止。

~~~cpp
#include "daily/algorithm/ReversibleTwoIngredientKits.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=reversible_two_ingredient_kits(10,12,5,2); assert(z.first+z.second==3);
}
~~~

## 正当性と計算量

一セットずつ両色から $\min(A,B)$ を仮に引くと、残りは1セットにつきどちらか一色から差分を引くだけになる。残在庫で賄える各色の差分単位数の和がセット数以上なら十分。この条件は個数で単調なので二分探索する。

在庫合計 $S$ として時間 $O(\log(S+2))$、空間 $O(1)$。
