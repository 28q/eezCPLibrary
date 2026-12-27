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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ToleranceBarrelStaves.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToleranceBarrelStaves.hpp
  bundledCode: "#line 2 \"daily/algorithm/ToleranceBarrelStaves.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ToleranceBarrelStaves.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> tolerance_barrel_staves(std::span<const\
    \ std::uint32_t> a, std::size_t k,\n                                         \
    \                   std::uint64_t tol) {\n    if (!k || a.size() % k || a.size()\
    \ > 1000000)\n        throw std::invalid_argument(\"equal barrel size\");\n  \
    \  if (a.empty())\n        return 0;\n    std::vector<std::uint32_t> p(a.begin(),\
    \ a.end());\n    std::sort(p.begin(), p.end());\n    std::size_t m = 0, n = a.size()\
    \ / k;\n    while (m < p.size() && std::uint64_t(p[m] - p[0]) <= tol)\n      \
    \  ++m;\n    if (m < n)\n        return std::nullopt;\n    std::uint64_t sum =\
    \ 0;\n    for (std::size_t j = 0; j < n; ++j)\n        sum += p[std::min(j * k,\
    \ m - n + j)];\n    return sum;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToleranceBarrelStaves.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ToleranceBarrelStaves.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::uint64_t> tolerance_barrel_staves(std::span<const\
    \ std::uint32_t> a, std::size_t k,\n                                         \
    \                   std::uint64_t tol) {\n    if (!k || a.size() % k || a.size()\
    \ > 1000000)\n        throw std::invalid_argument(\"equal barrel size\");\n  \
    \  if (a.empty())\n        return 0;\n    std::vector<std::uint32_t> p(a.begin(),\
    \ a.end());\n    std::sort(p.begin(), p.end());\n    std::size_t m = 0, n = a.size()\
    \ / k;\n    while (m < p.size() && std::uint64_t(p[m] - p[0]) <= tol)\n      \
    \  ++m;\n    if (m < n)\n        return std::nullopt;\n    std::uint64_t sum =\
    \ 0;\n    for (std::size_t j = 0; j < n; ++j)\n        sum += p[std::min(j * k,\
    \ m - n + j)];\n    return sum;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ToleranceBarrelStaves.hpp
  requiredBy:
  - tests/multiset_expansion_25_samples.cpp
  - tests/multiset_expansion_25.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ToleranceBarrelStaves.hpp
layout: document
title: "\u540C\u6570\u306E\u677F\u306B\u5206\u3051\u3001\u6700\u77ED\u677F\u306E\u5DEE\
  \u3092\u6291\u3048\u306A\u304C\u3089\u5404\u7D44\u306E\u6700\u77ED\u677F\u306E\u7DCF\
  \u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

全板を $N$ 組へ同じ本数ずつ分ける。各組の容量はその組の最短板の長さで、全組の容量の差は $L$ 以下でなければならない。 容量総和の最大値を返す。条件を満たせないなら解なし。

## API

`tolerance_barrel_staves(values,per_group,tolerance)`。板数100万以下、長さ非負32ビット、組の大きさ正で割り切れること。

~~~cpp
#include "daily/algorithm/ToleranceBarrelStaves.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,2,4,8}; assert(tolerance_barrel_staves(a,2,3)==5);
}
~~~

## 正当性と計算量

全体の最短板は必ず一組の最短板なので、許容値は全体最小から $L$ 以内。昇順の板のうちこれを満たす個数を $M$ とする。0始まりで $j$ 番目の最短板の添字は、これ以前の組に入る板数から $jK$ 以下、あとに必要な最短板数から $M-N+j$ 以下。二上限の小さい方を選ぶと隣接添字差は1以上 $K$ 以下で、間の板を直前の組に入れ余った大きい板で満たせる。

時間 $O(S\log S)$、空間 $O(S)$（$S$ は板数）。
