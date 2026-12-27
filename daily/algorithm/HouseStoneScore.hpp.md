---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_23.cpp
    title: tests/multiset_expansion_23.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_23_samples.cpp
    title: tests/multiset_expansion_23_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/HouseStoneScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HouseStoneScore.hpp
  bundledCode: "#line 2 \"daily/algorithm/HouseStoneScore.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/HouseStoneScore.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::array<std::size_t, 2>\nhouse_stone_score(std::uint32_t h, std::uint32_t\
    \ s, std::span<const std::pair<std::int32_t, std::int32_t>> a,\n             \
    \     std::span<const std::pair<std::int32_t, std::int32_t>> b) {\n    using U\
    \ = std::uint64_t;\n    if (h > 1000000000 || s > 1000000000)\n        throw std::out_of_range(\"\
    radius limit\");\n    U rad = U(h + s) * (h + s);\n    auto dist = [](auto p)\
    \ {\n        auto [x, y] = p;\n        if (x < -1000000000 || x > 1000000000 ||\
    \ y < -1000000000 || y > 1000000000)\n            throw std::out_of_range(\"coordinate\
    \ limit\");\n        return U(std::int64_t(x) * x + std::int64_t(y) * y);\n  \
    \  };\n    std::array<std::size_t, 2> ret{};\n    std::array<U, 2> near{rad, rad};\n\
    \    std::array sides{a, b};\n    for (unsigned k = 0; k < 2; ++k)\n        for\
    \ (auto p : sides[k])\n            near[k] = std::min(near[k], dist(p));\n   \
    \ for (unsigned k = 0; k < 2; ++k)\n        for (auto p : sides[k])\n        \
    \    ret[k] += dist(p) <= near[k ^ 1];\n    return ret;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HouseStoneScore.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/HouseStoneScore.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::array<std::size_t, 2>\nhouse_stone_score(std::uint32_t h, std::uint32_t\
    \ s, std::span<const std::pair<std::int32_t, std::int32_t>> a,\n             \
    \     std::span<const std::pair<std::int32_t, std::int32_t>> b) {\n    using U\
    \ = std::uint64_t;\n    if (h > 1000000000 || s > 1000000000)\n        throw std::out_of_range(\"\
    radius limit\");\n    U rad = U(h + s) * (h + s);\n    auto dist = [](auto p)\
    \ {\n        auto [x, y] = p;\n        if (x < -1000000000 || x > 1000000000 ||\
    \ y < -1000000000 || y > 1000000000)\n            throw std::out_of_range(\"coordinate\
    \ limit\");\n        return U(std::int64_t(x) * x + std::int64_t(y) * y);\n  \
    \  };\n    std::array<std::size_t, 2> ret{};\n    std::array<U, 2> near{rad, rad};\n\
    \    std::array sides{a, b};\n    for (unsigned k = 0; k < 2; ++k)\n        for\
    \ (auto p : sides[k])\n            near[k] = std::min(near[k], dist(p));\n   \
    \ for (unsigned k = 0; k < 2; ++k)\n        for (auto p : sides[k])\n        \
    \    ret[k] += dist(p) <= near[k ^ 1];\n    return ret;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/HouseStoneScore.hpp
  requiredBy:
  - tests/multiset_expansion_23.cpp
  - tests/multiset_expansion_23_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/HouseStoneScore.hpp
layout: document
title: "\u5186\u306B\u89E6\u308C\u308B\u77F3\u306E\u3046\u3061\u76F8\u624B\u306E\u6700\
  \u3082\u8FD1\u3044\u77F3\u3088\u308A\u9060\u304F\u306A\u3044\u81EA\u8ECD\u306E\u500B\
  \u6570\u3092\u6570\u3048\u308B"
---

二チームの同半径の円盤が平面上に置かれる。中心が原点の円に少しでも触れる円盤だけを対象にする。 各チームで相手のどの有効な円盤よりも遠くない円盤の個数を返す。

## API

`house_stone_score(house_radius,stone_radius,red,yellow)`。半径と座標絶対値は $10^9$ 以下。同距離なら相手より遠くないとして双方に数える。

~~~cpp
#include "daily/algorithm/HouseStoneScore.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<std::int32_t,std::int32_t>> a{ {1,0},{3,0} }, b{ {2,0} }; auto r=house_stone_score(2,1,a,b); assert(r[0]==1 && r[1]==0);
}
~~~

## 正当性と計算量

円盤の中心と原点の距離が半径和以下なら有効。相手の有効な距離の最小値を求めて、自軍の有効な距離がそれ以下のものを数えればよい。距離は平方で比較し浮動小数点を使わない。

時間 $O(N+M)$、空間 $O(1)$。
