---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_38.cpp
    title: tests/multiset_expansion_38.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_38_samples.cpp
    title: tests/multiset_expansion_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingMixClosestTemperature.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingMixClosestTemperature.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingMixClosestTemperature.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingMixClosestTemperature.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline unsigned\
    \ alternating_mix_closest_temperature(unsigned h, unsigned c, unsigned t) {\n\
    \    using U = std::uint64_t;\n    if (h > 1000000 || c >= h || t < c || t > h)\n\
    \        throw std::invalid_argument(\"temperatures\");\n    if (2 * t <= h +\
    \ c)\n        return 2;\n    U d = 2 * t - h - c, e = h - t, k = e / d;\n    U\
    \ a = 2 * k + 1, b = a + 2;\n    return static_cast<unsigned>((e - k * d) * b\
    \ <= ((k + 1) * d - e) * a ? a : b);\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingMixClosestTemperature.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingMixClosestTemperature.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline unsigned\
    \ alternating_mix_closest_temperature(unsigned h, unsigned c, unsigned t) {\n\
    \    using U = std::uint64_t;\n    if (h > 1000000 || c >= h || t < c || t > h)\n\
    \        throw std::invalid_argument(\"temperatures\");\n    if (2 * t <= h +\
    \ c)\n        return 2;\n    U d = 2 * t - h - c, e = h - t, k = e / d;\n    U\
    \ a = 2 * k + 1, b = a + 2;\n    return static_cast<unsigned>((e - k * d) * b\
    \ <= ((k + 1) * d - e) * a ? a : b);\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AlternatingMixClosestTemperature.hpp
  requiredBy:
  - tests/multiset_expansion_38_samples.cpp
  - tests/multiset_expansion_38.cpp
  timestamp: '2026-12-28 18:17:03+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingMixClosestTemperature.hpp
layout: document
title: "\u4E8C\u3064\u306E\u6E29\u5EA6\u3092\u4EA4\u4E92\u306B\u4E00\u676F\u305A\u3064\
  \u6CE8\u304E\u3001\u76EE\u6A19\u5E73\u5747\u306B\u6700\u3082\u8FD1\u304F\u3059\u308B"
---

高温側から、等量を高温・低温の順に交互に注ぐ。1杯以上でいつでも終了できる。 平均温度と目標の絶対差を最小にする杯数。同率なら少ない方を返す。

## API

`alternating_mix_closest_temperature(hot,cold,target)`。$0\le C<H\le10^6, C\le T\le H$。

~~~cpp
#include "daily/algorithm/AlternatingMixClosestTemperature.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(alternating_mix_closest_temperature(41,15,30)==7);
}
~~~

## 正当性と計算量

偶数杯は常に二温度の中点。奇数 $2k+1$ 杯の平均は $H$ から中点へ単調に下がる。目標が中点より上なら、等しくなる実数解 $k=(H-T)/(2T-H-C)$ の切り下げとその次を分数のまま比較する。

時間・空間 $O(1)$。
