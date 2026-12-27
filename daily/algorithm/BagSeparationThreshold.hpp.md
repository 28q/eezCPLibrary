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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BagSeparationThreshold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BagSeparationThreshold.hpp
  bundledCode: "#line 2 \"daily/algorithm/BagSeparationThreshold.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BagSeparationThreshold.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::int32_t> bag_separation_threshold(std::span<const std::int32_t> up,\n \
    \                                                                      std::span<const\
    \ std::int32_t> down) {\n    if (up.size() > 1000000 || down.size() > 1000000)\n\
    \        throw std::length_error(\"bag size\");\n    if (down.empty())\n     \
    \   return {0, up.empty() ? 0 : *std::min_element(up.begin(), up.end())};\n  \
    \  if (up.empty())\n        return {0, *std::max_element(down.begin(), down.end())};\n\
    \    std::vector<std::int32_t> v(up.begin(), up.end());\n    v.insert(v.end(),\
    \ down.begin(), down.end());\n    std::sort(v.begin(), v.end());\n    auto t =\
    \ v[down.size() - 1];\n    std::uint64_t cost = 0;\n    for (auto x : up)\n  \
    \      if (x < t)\n            cost += std::int64_t(t) - x;\n    for (auto x :\
    \ down)\n        if (x > t)\n            cost += std::int64_t(x) - t;\n    return\
    \ {cost, t};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BagSeparationThreshold.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BagSeparationThreshold.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\ninline std::pair<std::uint64_t,\
    \ std::int32_t> bag_separation_threshold(std::span<const std::int32_t> up,\n \
    \                                                                      std::span<const\
    \ std::int32_t> down) {\n    if (up.size() > 1000000 || down.size() > 1000000)\n\
    \        throw std::length_error(\"bag size\");\n    if (down.empty())\n     \
    \   return {0, up.empty() ? 0 : *std::min_element(up.begin(), up.end())};\n  \
    \  if (up.empty())\n        return {0, *std::max_element(down.begin(), down.end())};\n\
    \    std::vector<std::int32_t> v(up.begin(), up.end());\n    v.insert(v.end(),\
    \ down.begin(), down.end());\n    std::sort(v.begin(), v.end());\n    auto t =\
    \ v[down.size() - 1];\n    std::uint64_t cost = 0;\n    for (auto x : up)\n  \
    \      if (x < t)\n            cost += std::int64_t(t) - x;\n    for (auto x :\
    \ down)\n        if (x > t)\n            cost += std::int64_t(x) - t;\n    return\
    \ {cost, t};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BagSeparationThreshold.hpp
  requiredBy:
  - tests/multiset_expansion_26_samples.cpp
  - tests/multiset_expansion_26.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BagSeparationThreshold.hpp
layout: document
title: "\u4E00\u65B9\u306E\u6700\u5C0F\u5024\u3092\u4ED6\u65B9\u306E\u6700\u5927\u5024\
  \u4EE5\u4E0A\u306B\u3059\u308B\u6700\u5C0F\u5358\u4F4D\u5909\u66F4\u6570\u3092\u6C42\
  \u3081\u308B"
---

二つの整数袋の各要素に対して1ずつ増減できる。上側の袋の全値が下側の袋の全値以上になるようにする。 最小変更数と、上側を下から・下側を上から切りそろえる共通の閾値を返す。

## API

`bag_separation_threshold(upper,lower)`。符号付き32ビット。各袋100万件以下。空の袋があれば費用0。

~~~cpp
#include "daily/algorithm/BagSeparationThreshold.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::int32_t> a{2,3},b{3,5}; assert(bag_separation_threshold(a,b).first==3);
}
~~~

## 正当性と計算量

閾値 $t$ の費用は上側で $t$ に足りない値と下側で $t$ を超える値の不足・超過の和。$t$ を1増やしたときの費用差は、両袋を合わせた $t$ 以下の個数から下側の袋数を引いたもの。従って合わせた値のうち下側の個数番目を選ぶと最小。

時間 $O(N\log N)$、空間 $O(N)$（両袋合計 $N$）。
