---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_33.cpp
    title: tests/multiset_expansion_33.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_33_samples.cpp
    title: tests/multiset_expansion_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SeededTwoKindCloning.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeededTwoKindCloning.hpp
  bundledCode: "#line 2 \"daily/algorithm/SeededTwoKindCloning.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SeededTwoKindCloning.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::pair<std::uint64_t, std::uint64_t>> seeded_two_kind_cloning(std::uint64_t\
    \ a,\n                                                                       \
    \               std::uint64_t b) {\n    if (!a)\n        return std::nullopt;\n\
    \    auto x = a - 1;\n    if (b < x || ((b - x) & 1) || (!x && b))\n        return\
    \ std::nullopt;\n    return std::pair{x, (b - x) / 2};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeededTwoKindCloning.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SeededTwoKindCloning.hpp.html\n\
    #include <cstdint>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::pair<std::uint64_t, std::uint64_t>> seeded_two_kind_cloning(std::uint64_t\
    \ a,\n                                                                       \
    \               std::uint64_t b) {\n    if (!a)\n        return std::nullopt;\n\
    \    auto x = a - 1;\n    if (b < x || ((b - x) & 1) || (!x && b))\n        return\
    \ std::nullopt;\n    return std::pair{x, (b - x) / 2};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SeededTwoKindCloning.hpp
  requiredBy:
  - tests/multiset_expansion_33_samples.cpp
  - tests/multiset_expansion_33.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SeededTwoKindCloning.hpp
layout: document
title: "\u4E8C\u3064\u306E\u8907\u88FD\u898F\u5247\u3067\u76EE\u6A19\u306E\u5143\u54C1\
  \u6570\u3068\u30B3\u30D4\u30FC\u6570\u3092\u4F5C\u308C\u308B\u304B\u6C42\u3081\u308B"
---

元品一つから開始。元品からは元品一つとコピー一つを増やせ、コピーからはコピー二つを増やせる。元手は消えず、廃棄できない。 到達できる場合に、元品規則とコピー規則を使う回数を返す。

## API

`seeded_two_kind_cloning(originals,copies)`。個数は符号なし64ビット。

~~~cpp
#include "daily/algorithm/SeededTwoKindCloning.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=seeded_two_kind_cloning(4,7);assert(z && z->first==3 && z->second==2);
}
~~~

## 正当性と計算量

元品数により第一規則の回数は一意。残るコピー個数は非負偶数で、第二規則を使うには初回に作ったコピーが必要。第一規則を先に実行すれば十分。

時間・空間 $O(1)$。
