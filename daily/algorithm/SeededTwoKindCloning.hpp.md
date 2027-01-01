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
  - tests/multiset_expansion_33.cpp
  - tests/multiset_expansion_33_samples.cpp
  timestamp: '2026-12-28 18:01:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SeededTwoKindCloning.hpp
layout: document
title: "\u4E8C\u6210\u5206\u306E\u6574\u6570\u52A0\u7B97\u898F\u5247\u306B\u3088\u308B\
  \u6307\u5B9A\u30D9\u30AF\u30C8\u30EB\u306E\u5230\u9054\u5224\u5B9A"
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
