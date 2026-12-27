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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedFinalistWinDepth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedFinalistWinDepth.hpp
  bundledCode: "#line 2 \"daily/algorithm/BalancedFinalistWinDepth.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedFinalistWinDepth.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline unsigned\
    \ balanced_finalist_win_depth(std::uint64_t n) {\n    if (!n)\n        throw std::invalid_argument(\"\
    empty bracket\");\n    std::uint64_t a = 1, b = 2;\n    unsigned h = 0;\n    while\
    \ (b <= n) {\n        ++h;\n        if (a > n - b)\n            break;\n     \
    \   auto c = a + b;\n        a = b;\n        b = c;\n    }\n    return h;\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedFinalistWinDepth.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedFinalistWinDepth.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n\nnamespace eez::daily {\ninline unsigned\
    \ balanced_finalist_win_depth(std::uint64_t n) {\n    if (!n)\n        throw std::invalid_argument(\"\
    empty bracket\");\n    std::uint64_t a = 1, b = 2;\n    unsigned h = 0;\n    while\
    \ (b <= n) {\n        ++h;\n        if (a > n - b)\n            break;\n     \
    \   auto c = a + b;\n        a = b;\n        b = c;\n    }\n    return h;\n}\n\
    } // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BalancedFinalistWinDepth.hpp
  requiredBy:
  - tests/multiset_expansion_28.cpp
  - tests/multiset_expansion_28_samples.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BalancedFinalistWinDepth.hpp
layout: document
title: "\u5BFE\u6226\u524D\u306E\u52DD\u6570\u5DEE\u304C\u9AD8\u3005\u4E00\u306E\u52DD\
  \u3061\u629C\u304D\u5927\u4F1A\u3067\u3001\u512A\u52DD\u8005\u306E\u6700\u591A\u8A66\
  \u5408\u6570\u3092\u6C42\u3081\u308B"
---

一敗脱落の大会に $N$ 人が参加する。各試合の直前、二人の既勝数の差は1以下でなければならない。 組み合わせと勝者を任意に選んだときの優勝者の最大勝数を返す。

## API

`balanced_finalist_win_depth(n)`。人数は正の64ビット整数。一人なら0。

~~~cpp
#include "daily/algorithm/BalancedFinalistWinDepth.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(balanced_finalist_win_depth(10)==4);
}
~~~

## 正当性と計算量

優勝者が $h$ 勝するのに必要な最少人数は $L_0=1,L_1=2,L_h=L_{h-1}+L_{h-2}$。最後の対戦前の相手も少なくとも $h-2$ 勝が必要だからである。高さを揃えた組合せでは葉数 $L_h$ から $2^h$ まで全て可能：子の高さを $(h-1,h-2)$ か $(h-1,h-1)$ とした二つの和区間が隣接または重なる。従って最大の $h$ は $L_h\le N$ で決まる。

時間 $O(\log N)$、空間 $O(1)$。
