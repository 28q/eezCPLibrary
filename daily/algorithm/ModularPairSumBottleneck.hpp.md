---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_35.cpp
    title: tests/multiset_expansion_35.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_35_samples.cpp
    title: tests/multiset_expansion_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ModularPairSumBottleneck.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ModularPairSumBottleneck.hpp
  bundledCode: "#line 2 \"daily/algorithm/ModularPairSumBottleneck.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ModularPairSumBottleneck.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint32_t, std::vector<std::pair<std::size_t,\
    \ std::size_t>>>\nmodular_pair_sum_bottleneck(std::span<const std::uint32_t> a,\
    \ std::uint32_t m) {\n    using U = std::uint64_t;\n    auto n = a.size();\n \
    \   if (!m || n % 2)\n        throw std::invalid_argument(\"modulus or parity\"\
    );\n    std::vector<std::size_t> o(n);\n    std::iota(o.begin(), o.end(), 0);\n\
    \    for (auto v : a)\n        if (v >= m)\n            throw std::invalid_argument(\"\
    residue\");\n    std::sort(o.begin(), o.end(), [&](auto i, auto j) { return a[i]\
    \ < a[j]; });\n    auto sum = [&](auto i, auto j) { return U(a[o[i]]) + a[o[j]];\
    \ };\n    std::size_t lo = 0, hi = n / 2;\n    while (lo < hi) {\n        auto\
    \ k = lo + (hi - lo + 1) / 2;\n        bool ok = true;\n        for (std::size_t\
    \ i = 0; i < k; ++i)\n            if (sum(n - 2 * k + i, n - 1 - i) < m) {\n \
    \               ok = false;\n                break;\n            }\n        if\
    \ (ok)\n            lo = k;\n        else\n            hi = k - 1;\n    }\n  \
    \  std::vector<std::pair<std::size_t, std::size_t>> z;\n    std::uint32_t best\
    \ = 0;\n    const auto split = n - 2 * lo;\n    for (auto [l, r] : std::array{std::pair{std::size_t(0),\
    \ split}, std::pair{split, n}})\n        while (l < r) {\n            --r;\n \
    \           z.emplace_back(o[l], o[r]);\n            best = std::max(best, static_cast<std::uint32_t>(sum(l,\
    \ r) % m));\n            ++l;\n        }\n    return {best, std::move(z)};\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ModularPairSumBottleneck.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ModularPairSumBottleneck.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint32_t, std::vector<std::pair<std::size_t,\
    \ std::size_t>>>\nmodular_pair_sum_bottleneck(std::span<const std::uint32_t> a,\
    \ std::uint32_t m) {\n    using U = std::uint64_t;\n    auto n = a.size();\n \
    \   if (!m || n % 2)\n        throw std::invalid_argument(\"modulus or parity\"\
    );\n    std::vector<std::size_t> o(n);\n    std::iota(o.begin(), o.end(), 0);\n\
    \    for (auto v : a)\n        if (v >= m)\n            throw std::invalid_argument(\"\
    residue\");\n    std::sort(o.begin(), o.end(), [&](auto i, auto j) { return a[i]\
    \ < a[j]; });\n    auto sum = [&](auto i, auto j) { return U(a[o[i]]) + a[o[j]];\
    \ };\n    std::size_t lo = 0, hi = n / 2;\n    while (lo < hi) {\n        auto\
    \ k = lo + (hi - lo + 1) / 2;\n        bool ok = true;\n        for (std::size_t\
    \ i = 0; i < k; ++i)\n            if (sum(n - 2 * k + i, n - 1 - i) < m) {\n \
    \               ok = false;\n                break;\n            }\n        if\
    \ (ok)\n            lo = k;\n        else\n            hi = k - 1;\n    }\n  \
    \  std::vector<std::pair<std::size_t, std::size_t>> z;\n    std::uint32_t best\
    \ = 0;\n    const auto split = n - 2 * lo;\n    for (auto [l, r] : std::array{std::pair{std::size_t(0),\
    \ split}, std::pair{split, n}})\n        while (l < r) {\n            --r;\n \
    \           z.emplace_back(o[l], o[r]);\n            best = std::max(best, static_cast<std::uint32_t>(sum(l,\
    \ r) % m));\n            ++l;\n        }\n    return {best, std::move(z)};\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ModularPairSumBottleneck.hpp
  requiredBy:
  - tests/multiset_expansion_35.cpp
  - tests/multiset_expansion_35_samples.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ModularPairSumBottleneck.hpp
layout: document
title: "\u5168\u8981\u7D20\u3092\u4E8C\u4EBA\u7D44\u306B\u5206\u3051\u3001\u7D44\u548C\
  \u306E\u5270\u4F59\u306E\u6700\u5927\u5024\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

法 $M$ と $[0,M)$ にある偶数個の値を、要素を余らせずペアにする。 各ペアの和を $M$ で割った余りの最大値を最小化し、元の添字の組も返す。

## API

`modular_pair_sum_bottleneck(values,m)`。正の32ビット法、ペアの添字は0始まり。空なら0。

~~~cpp
#include "daily/algorithm/ModularPairSumBottleneck.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t>a{1,1,5,8};auto z=modular_pair_sum_bottleneck(a,9);assert(z.first==4 && z.second.size()==2);
}
~~~

## 正当性と計算量

昇順に並べると、通常和が法をまたがない組を左、またぐ組を右に集め、各側の両端を組にする最適解がある（下記の公式解説 図5・6の二組交換補題）。境界を左に動かすと左側の対応する和も右側の対応する和も増えない。右側が増えた分の組では、法をまたいだ後の剰余は元の左側の最大和以下である。よって、右側の全組が法をまたげる最も左の境界を二分探索する。

時間 $O(N\log N)$、空間 $O(N)$。詳しい交換補題は [AGC032 公式解説](https://img.atcoder.jp/agc032/editorial.pdf) 。
