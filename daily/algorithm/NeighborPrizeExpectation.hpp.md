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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborPrizeExpectation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborPrizeExpectation.hpp
  bundledCode: "#line 2 \"daily/algorithm/NeighborPrizeExpectation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborPrizeExpectation.hpp.html\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline long double neighbor_prize_expectation(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> a,\n                              \
    \                std::uint32_t k) {\n    if (!k)\n        throw std::invalid_argument(\"\
    nonzero divisor\");\n    auto pr = [&](auto p) {\n        auto [l, h] = p;\n \
    \       if (!l || h < l)\n            throw std::invalid_argument(\"positive interval\"\
    );\n        return static_cast<long double>(h / k - (l - 1) / k) / (std::uint64_t(h)\
    \ - l + 1);\n    };\n    if (a.empty())\n        return 0;\n    if (a.size() ==\
    \ 1)\n        return pr(a[0]);\n    auto prev = pr(a.back());\n    long double\
    \ z = 0;\n    for (auto v : a) {\n        auto p = pr(v);\n        z += p + prev\
    \ - p * prev;\n        prev = p;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborPrizeExpectation.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborPrizeExpectation.hpp.html\n\
    #include <cstdint>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline long double neighbor_prize_expectation(std::span<const\
    \ std::pair<std::uint32_t, std::uint32_t>> a,\n                              \
    \                std::uint32_t k) {\n    if (!k)\n        throw std::invalid_argument(\"\
    nonzero divisor\");\n    auto pr = [&](auto p) {\n        auto [l, h] = p;\n \
    \       if (!l || h < l)\n            throw std::invalid_argument(\"positive interval\"\
    );\n        return static_cast<long double>(h / k - (l - 1) / k) / (std::uint64_t(h)\
    \ - l + 1);\n    };\n    if (a.empty())\n        return 0;\n    if (a.size() ==\
    \ 1)\n        return pr(a[0]);\n    auto prev = pr(a.back());\n    long double\
    \ z = 0;\n    for (auto v : a) {\n        auto p = pr(v);\n        z += p + prev\
    \ - p * prev;\n        prev = p;\n    }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NeighborPrizeExpectation.hpp
  requiredBy:
  - tests/multiset_expansion_25.cpp
  - tests/multiset_expansion_25_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NeighborPrizeExpectation.hpp
layout: document
title: "\u8F2A\u4E0A\u306E\u72EC\u7ACB\u306A\u6574\u6570\u62BD\u9078\u3067\u3001\u96A3\
  \u306E\u3069\u3061\u3089\u304B\u306B\u6307\u5B9A\u500D\u6570\u304C\u51FA\u308B\u8FBA\
  \u6570\u306E\u671F\u5F85\u5024\u3092\u6C42\u3081\u308B"
---

各参加者が、自分の正整数閉区間から独立かつ一様に値を一つ選ぶ。円順に並ぶ各隣接辺に対し、端点の少なくとも一方が $K$ の倍数なら1点。 全辺の合計点の期待値を返す。二人なら円周の二辺を別に数える。

## API

`neighbor_prize_expectation(intervals,k)`。任意の正の $k$、正32ビット端点。原題は素数で、少なくとも片方が倍数という条件と積が倍数という条件が同値。

~~~cpp
#include "daily/algorithm/NeighborPrizeExpectation.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::uint32_t,std::uint32_t>>a{ {1,2},{1,2} }; assert(neighbor_prize_expectation(a,2)==1.5L);
}
~~~

## 正当性と計算量

各人の倍数当選確率は区間の倍数個数をその長さで割った値。異なる二人の辺は独立抽選なので、双方外れの確率を1から引く。辺同士の独立性は不要で、線形性により各辺の期待値を足せる。一人の自己辺だけは同一試行なので別扱いする。

時間 $O(N)$、空間 $O(1)$。
