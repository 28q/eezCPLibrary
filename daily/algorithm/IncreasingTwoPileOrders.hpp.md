---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/multiset_expansion_18.cpp
    title: tests/multiset_expansion_18.cpp
  - icon: ':warning:'
    path: tests/multiset_expansion_18_samples.cpp
    title: tests/multiset_expansion_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingTwoPileOrders.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingTwoPileOrders.hpp
  bundledCode: "#line 2 \"daily/algorithm/IncreasingTwoPileOrders.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingTwoPileOrders.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct IncreasingPileRemainder {\n    std::uint64_t orders, left, right;\n\
    };\ninline IncreasingPileRemainder increasing_two_pile_orders(std::uint64_t l,\
    \ std::uint64_t r) {\n    using U = std::uint64_t;\n    if (l > 1000000000000000000ULL\
    \ || r > 1000000000000000000ULL)\n        throw std::out_of_range(\"pile <= 1e18\"\
    );\n    auto last = [](auto ok) {\n        U a = 0, b = 2000000001;\n        while\
    \ (b - a > 1) {\n            U m = (a + b) / 2;\n            if (ok(m))\n    \
    \            a = m;\n            else\n                b = m;\n        }\n   \
    \     return a;\n    };\n    U d = l >= r ? l - r : r - l, k = last([&](U n) {\
    \ return n * (n + 1) / 2 <= d; });\n    (l >= r ? l : r) -= k * (k + 1) / 2;\n\
    \    bool left_first = l >= r;\n    U a = left_first ? l : r, b = left_first ?\
    \ r : l;\n    auto use = [&](U n) {\n        U h = (n + 1) / 2, j = n / 2;\n \
    \       return std::pair<U, U>{h * (k + h), j * (k + j + 1)};\n    };\n    U n\
    \ = last([&](U n) {\n        auto [x, y] = use(n);\n        return x <= a && y\
    \ <= b;\n    });\n    auto [x, y] = use(n);\n    return {k + n, l - (left_first\
    \ ? x : y), r - (left_first ? y : x)};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingTwoPileOrders.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingTwoPileOrders.hpp.html\n\
    #include <cstdint>\n#include <stdexcept>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct IncreasingPileRemainder {\n    std::uint64_t orders, left, right;\n\
    };\ninline IncreasingPileRemainder increasing_two_pile_orders(std::uint64_t l,\
    \ std::uint64_t r) {\n    using U = std::uint64_t;\n    if (l > 1000000000000000000ULL\
    \ || r > 1000000000000000000ULL)\n        throw std::out_of_range(\"pile <= 1e18\"\
    );\n    auto last = [](auto ok) {\n        U a = 0, b = 2000000001;\n        while\
    \ (b - a > 1) {\n            U m = (a + b) / 2;\n            if (ok(m))\n    \
    \            a = m;\n            else\n                b = m;\n        }\n   \
    \     return a;\n    };\n    U d = l >= r ? l - r : r - l, k = last([&](U n) {\
    \ return n * (n + 1) / 2 <= d; });\n    (l >= r ? l : r) -= k * (k + 1) / 2;\n\
    \    bool left_first = l >= r;\n    U a = left_first ? l : r, b = left_first ?\
    \ r : l;\n    auto use = [&](U n) {\n        U h = (n + 1) / 2, j = n / 2;\n \
    \       return std::pair<U, U>{h * (k + h), j * (k + j + 1)};\n    };\n    U n\
    \ = last([&](U n) {\n        auto [x, y] = use(n);\n        return x <= a && y\
    \ <= b;\n    });\n    auto [x, y] = use(n);\n    return {k + n, l - (left_first\
    \ ? x : y), r - (left_first ? y : x)};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncreasingTwoPileOrders.hpp
  requiredBy:
  - tests/multiset_expansion_18.cpp
  - tests/multiset_expansion_18_samples.cpp
  timestamp: '2026-12-27 17:38:39+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncreasingTwoPileOrders.hpp
layout: document
title: "\u5927\u304D\u3044\u5C71\u304B\u3089\u9806\u306B\u6CE8\u6587\u91CF\u30921\u305A\
  \u3064\u5897\u3084\u3057\u3066\u53D6\u308A\u3001\u505C\u6B62\u6642\u306E\u4E21\u5C71\
  \u3092\u6C42\u3081\u308B"
---

左右の山に非負整数個の品がある。第 $i$ 回には現在多い山（同数なら左）だけから $i$ 個を取り、足りなければ停止する。 成功した回数と残った左右の個数を返す。

## API

`increasing_two_pile_orders(left,right)`。各山は $10^{18}$ 個以下。

~~~cpp
#include "daily/algorithm/IncreasingTwoPileOrders.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto a=increasing_two_pile_orders(4,4); assert(a.orders==3 && a.left==0 && a.right==2);
}
~~~

## 正当性と計算量

まず差以下の最大三角数ぶんを多い山から連続して取る。差は次の注文量より小さくなり、ここからは多い方、少ない方の順が交互になる。同数なら一回目は左。初項 $a$ から2ずつ増す注文を $c$ 回受ける総量は $c(a+c-1)$。両山の累計が枚数内という単調条件で残りの回数を二分探索する。

最大初期量 $V$ に対し時間 $O(\log V)$、空間 $O(1)$。
