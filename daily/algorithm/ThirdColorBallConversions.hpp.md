---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_21.cpp
    title: tests/multiset_expansion_21.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_21_samples.cpp
    title: tests/multiset_expansion_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThirdColorBallConversions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThirdColorBallConversions.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThirdColorBallConversions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThirdColorBallConversions.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::array<std::optional<std::uint32_t>, 3>\n\
    third_color_ball_conversions(std::array<std::uint32_t, 3> v) {\n    std::array<std::optional<std::uint32_t>,\
    \ 3> z;\n    for (unsigned c = 0; c < 3; ++c) {\n        auto x = v[(c + 1) %\
    \ 3], y = v[(c + 2) % 3];\n        if (x > y)\n            std::swap(x, y);\n\
    \        if (x % 3 == y % 3 && (!y || x || v[c]))\n            z[c] = y;\n   \
    \ }\n    return z;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThirdColorBallConversions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThirdColorBallConversions.hpp.html\n\
    #include <array>\n#include <cstdint>\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::array<std::optional<std::uint32_t>, 3>\n\
    third_color_ball_conversions(std::array<std::uint32_t, 3> v) {\n    std::array<std::optional<std::uint32_t>,\
    \ 3> z;\n    for (unsigned c = 0; c < 3; ++c) {\n        auto x = v[(c + 1) %\
    \ 3], y = v[(c + 2) % 3];\n        if (x > y)\n            std::swap(x, y);\n\
    \        if (x % 3 == y % 3 && (!y || x || v[c]))\n            z[c] = y;\n   \
    \ }\n    return z;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThirdColorBallConversions.hpp
  requiredBy:
  - tests/multiset_expansion_21.cpp
  - tests/multiset_expansion_21_samples.cpp
  timestamp: '2026-12-27 18:11:16+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThirdColorBallConversions.hpp
layout: document
title: "\u7570\u8272\u4E8C\u7403\u3092\u7B2C\u4E09\u8272\u4E8C\u7403\u306B\u5909\u3048\
  \u3001\u8272\u3054\u3068\u306E\u5358\u8272\u5316\u6700\u77ED\u56DE\u6570\u3092\u6C42\
  \u3081\u308B"
---

三色の球の個数が与えられる。一手で異なる二色から一球ずつ取り、残り一色の球二個に変える。 各色を最終色にする最短手数を返し、不可能な色は解なしとする。

## API

`third_color_ball_conversions(counts)`。各色の個数は非負32ビットで、空の入力状態はどの目標色にも0手。

~~~cpp
#include "daily/algorithm/ThirdColorBallConversions.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto z=third_color_ball_conversions({1,2,2}); assert(z[0]==2 && !z[1] && !z[2]);
}
~~~

## 正当性と計算量

目標色以外の二色の個数を $x\le y$ とすると各操作で差は3の倍数だけ変わる。従って $x\equiv y\pmod3$ が必要で、$y$ は一手で高々1しか減らない。まず両色を $x$ 回消し、残る三個ずつを、目標色と一個を混ぜ、できた二球を残り二個と順に混ぜて目標色へ変える。これでちょうど $y$ 回。目標色も少ない方の色も0で他一色だけが残る開始状態は一手も動けない。

時間・空間 $O(1)$。
