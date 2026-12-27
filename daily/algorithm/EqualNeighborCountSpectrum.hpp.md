---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_28.cpp
    title: tests/multiset_expansion_28.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_28_samples.cpp
    title: tests/multiset_expansion_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EqualNeighborCountSpectrum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualNeighborCountSpectrum.hpp
  bundledCode: "#line 2 \"daily/algorithm/EqualNeighborCountSpectrum.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualNeighborCountSpectrum.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::uint64_t>\nequal_neighbor_count_spectrum(std::span<const std::uint32_t>\
    \ counts) {\n    using U = std::uint64_t;\n    U n = 0, m = 0, k = 0;\n    for\
    \ (auto x : counts) {\n        if (x > std::numeric_limits<U>::max() - n)\n  \
    \          throw std::overflow_error(\"inventory\");\n        n += x;\n      \
    \  m = std::max<U>(m, x);\n        k += x != 0;\n    }\n    auto other = n - m;\n\
    \    return {m > other ? m - other - 1 : 0, n - k};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualNeighborCountSpectrum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/EqualNeighborCountSpectrum.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::uint64_t>\nequal_neighbor_count_spectrum(std::span<const std::uint32_t>\
    \ counts) {\n    using U = std::uint64_t;\n    U n = 0, m = 0, k = 0;\n    for\
    \ (auto x : counts) {\n        if (x > std::numeric_limits<U>::max() - n)\n  \
    \          throw std::overflow_error(\"inventory\");\n        n += x;\n      \
    \  m = std::max<U>(m, x);\n        k += x != 0;\n    }\n    auto other = n - m;\n\
    \    return {m > other ? m - other - 1 : 0, n - k};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EqualNeighborCountSpectrum.hpp
  requiredBy:
  - tests/multiset_expansion_28.cpp
  - tests/multiset_expansion_28_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EqualNeighborCountSpectrum.hpp
layout: document
title: "\u5728\u5EAB\u3092\u81EA\u7531\u306B\u4E26\u3079\u305F\u3068\u304D\u306E\u96A3\
  \u63A5\u4E00\u81F4\u6570\u304C\u53D6\u308A\u5F97\u308B\u6574\u6570\u533A\u9593\u3092\
  \u6C42\u3081\u308B"
---

記号種ごとの在庫数が与えられ、それら全てを一本の列に自由に並べる。同じ記号が隣接する位置の個数を数える。 実現できる最小値と最大値を返す。両端の間の整数も全て可能である。

## API

`equal_neighbor_count_spectrum(counts)`。各在庫は非負32ビット、総量が64ビットを超えれば例外。空列では[0,0]。

~~~cpp
#include "daily/algorithm/EqualNeighborCountSpectrum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{5,1,1};auto z=equal_neighbor_count_spectrum(a);assert(z.first==2 && z.second==4);
}
~~~

## 正当性と計算量

隣接一致数は長さから連の数を引いた値。種類別に固めると連数最小、最多種を他種で隔てると連数最大になる。最多種が支配的でなければ隣り合わない列が作れる。最大連数の配分から、連数が複数ある最多種の連数を一つ減らしても、どの種も他の連数+1を超えない。よって種類数までの途中の全連数も実現する。

種類数 $C$ に対し時間 $O(C)$、空間 $O(1)$。
