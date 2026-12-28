---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_30.cpp
    title: tests/multiset_expansion_30.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_30_samples.cpp
    title: tests/multiset_expansion_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentGearRatioSpread.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentGearRatioSpread.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdjacentGearRatioSpread.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentGearRatioSpread.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,\
    \ std::uint64_t>>\nadjacent_gear_ratio_spread(std::span<const unsigned> front,\
    \ std::span<const unsigned> rear) {\n    using U = std::uint64_t;\n    using P\
    \ = std::pair<U, U>;\n    for (auto x : front)\n        if (!x || x > 10000)\n\
    \            throw std::out_of_range(\"front teeth\");\n    for (auto x : rear)\n\
    \        if (!x || x > 10000)\n            throw std::out_of_range(\"rear teeth\"\
    );\n    if (front.empty() || rear.empty())\n        return std::nullopt;\n   \
    \ if (front.size() > 1000000 / rear.size())\n        throw std::length_error(\"\
    gear pairs\");\n    std::vector<P> v;\n    for (auto x : front)\n        for (auto\
    \ y : rear)\n            v.emplace_back(y, x);\n    auto less = [](P a, P b) {\
    \ return a.first * b.second < b.first * a.second; };\n    std::sort(v.begin(),\
    \ v.end(), less);\n    std::optional<P> ans;\n    for (std::size_t i = 1; i <\
    \ v.size(); ++i)\n        if (less(v[i - 1], v[i])) {\n            P q{v[i].first\
    \ * v[i - 1].second, v[i].second * v[i - 1].first};\n            if (!ans || less(*ans,\
    \ q))\n                ans = q;\n        }\n    if (ans) {\n        auto g = std::gcd(ans->first,\
    \ ans->second);\n        ans->first /= g;\n        ans->second /= g;\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentGearRatioSpread.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentGearRatioSpread.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <numeric>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,\
    \ std::uint64_t>>\nadjacent_gear_ratio_spread(std::span<const unsigned> front,\
    \ std::span<const unsigned> rear) {\n    using U = std::uint64_t;\n    using P\
    \ = std::pair<U, U>;\n    for (auto x : front)\n        if (!x || x > 10000)\n\
    \            throw std::out_of_range(\"front teeth\");\n    for (auto x : rear)\n\
    \        if (!x || x > 10000)\n            throw std::out_of_range(\"rear teeth\"\
    );\n    if (front.empty() || rear.empty())\n        return std::nullopt;\n   \
    \ if (front.size() > 1000000 / rear.size())\n        throw std::length_error(\"\
    gear pairs\");\n    std::vector<P> v;\n    for (auto x : front)\n        for (auto\
    \ y : rear)\n            v.emplace_back(y, x);\n    auto less = [](P a, P b) {\
    \ return a.first * b.second < b.first * a.second; };\n    std::sort(v.begin(),\
    \ v.end(), less);\n    std::optional<P> ans;\n    for (std::size_t i = 1; i <\
    \ v.size(); ++i)\n        if (less(v[i - 1], v[i])) {\n            P q{v[i].first\
    \ * v[i - 1].second, v[i].second * v[i - 1].first};\n            if (!ans || less(*ans,\
    \ q))\n                ans = q;\n        }\n    if (ans) {\n        auto g = std::gcd(ans->first,\
    \ ans->second);\n        ans->first /= g;\n        ans->second /= g;\n    }\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdjacentGearRatioSpread.hpp
  requiredBy:
  - tests/multiset_expansion_30_samples.cpp
  - tests/multiset_expansion_30.cpp
  timestamp: '2026-12-28 17:11:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentGearRatioSpread.hpp
layout: document
title: "\u524D\u5F8C\u306E\u6B6F\u8ECA\u304B\u3089\u5F97\u3089\u308C\u308B\u96A3\u63A5\
  \u30AE\u30A2\u6BD4\u306E\u6700\u5927\u500D\u7387\u3092\u6709\u7406\u6570\u3067\u6C42\
  \u3081\u308B"
---

前側と後側の歯数候補から一つずつ選ぶ。得られる相異なる後歯数/前歯数を小さい順に並べる。 隣り合う二つの比の倍率の最大値を既約分数で返す。異なる比が二つ未満なら解なし。

## API

`adjacent_gear_ratio_spread(front,rear)`。各歯数1〜10000、前後の組は100万以下。

~~~cpp
#include "daily/algorithm/AdjacentGearRatioSpread.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<unsigned>a{2,4},b{2};auto s=adjacent_gear_ratio_spread(a,b);assert(s->first==2 && s->second==1);
}
~~~

## 正当性と計算量

歯数を交差乗算して比を浮動小数点なしで整列し、隣接する異なる比の商だけを比較する。四つの歯数の積が64ビットに収まるので倍率間の比較にも丸めがない。

組数 $T$ に対し前後の入力数を $F,R$ として時間 $O(F+R+T\log(T+1))$、空間 $O(T)$。
