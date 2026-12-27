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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctPileDecrementGame.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctPileDecrementGame.hpp
  bundledCode: "#line 2 \"daily/algorithm/DistinctPileDecrementGame.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctPileDecrementGame.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline bool distinct_pile_decrement_first_wins(std::span<const\
    \ std::uint64_t> a) {\n    std::vector<std::uint64_t> p(a.begin(), a.end());\n\
    \    std::sort(p.begin(), p.end());\n    bool seen = false, odd = false;\n   \
    \ for (std::size_t i = 0; i < p.size(); ++i) {\n        odd ^= ((p[i] ^ i) & 1U)\
    \ != 0;\n        if (i && p[i] == p[i - 1]) {\n            if (seen || !p[i] ||\
    \ (i >= 2 && p[i - 2] == p[i] - 1))\n                return false;\n         \
    \   seen = true;\n        }\n    }\n    return odd;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctPileDecrementGame.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctPileDecrementGame.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <span>\n\
    #include <vector>\n\nnamespace eez::daily {\ninline bool distinct_pile_decrement_first_wins(std::span<const\
    \ std::uint64_t> a) {\n    std::vector<std::uint64_t> p(a.begin(), a.end());\n\
    \    std::sort(p.begin(), p.end());\n    bool seen = false, odd = false;\n   \
    \ for (std::size_t i = 0; i < p.size(); ++i) {\n        odd ^= ((p[i] ^ i) & 1U)\
    \ != 0;\n        if (i && p[i] == p[i - 1]) {\n            if (seen || !p[i] ||\
    \ (i >= 2 && p[i - 2] == p[i] - 1))\n                return false;\n         \
    \   seen = true;\n        }\n    }\n    return odd;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctPileDecrementGame.hpp
  requiredBy:
  - tests/multiset_expansion_25_samples.cpp
  - tests/multiset_expansion_25.cpp
  timestamp: '2026-12-27 18:38:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctPileDecrementGame.hpp
layout: document
title: "\u4E00\u5C71\u30921\u6E1B\u3089\u3057\u305F\u5F8C\u306B\u540C\u3058\u9AD8\u3055\
  \u304C\u3042\u308B\u3068\u6557\u5317\u3059\u308B\u30B2\u30FC\u30E0\u306E\u52DD\u8005\
  \u3092\u5224\u5B9A\u3059\u308B"
---

公開された非負整数の山で、交互に正の山一つから1個取る。取れないか、取った直後に同じ高さの二山があれば手番側の負け。 最適に進めたときに先手が勝つかを返す。

## API

`distinct_pile_decrement_first_wins(piles)`。空の山も同じ高さ0として扱い、初期状態の重複も許す。

~~~cpp
#include "daily/algorithm/DistinctPileDecrementGame.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t>a{2,3,0}; assert(!distinct_pile_decrement_first_wins(a));
}
~~~

## 正当性と計算量

初期の重複は一回で解消しなければならない。重複が一組だけで、その値は正かつ直前の値が存在しないことが必要十分。相異なった後は最終状態が $0,1,\ldots,N-1$ に限られ、一手で総和が1ずつ減る。強制的な初手も含め総和と最終総和の差が奇数なら先手勝ち。

時間 $O(N\log N)$、空間 $O(N)$。
