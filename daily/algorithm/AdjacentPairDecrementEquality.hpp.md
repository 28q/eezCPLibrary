---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_05.cpp
    title: tests/sequence_transforms/range2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentPairDecrementEquality.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentPairDecrementEquality.hpp
  bundledCode: "#line 2 \"daily/algorithm/AdjacentPairDecrementEquality.hpp\"\n  \
    \           // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentPairDecrementEquality.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentPairDecrementEquality.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct AdjacentDecrementPlan {\n  std::int64_t steps;\n  int level;\n  std::vector<std::int64_t>\
    \ edges;\n};\ninline std::optional<AdjacentDecrementPlan>\nadjacent_pair_decrement_equality(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative level\"\
    );\n    }\n  }\n  if (a.empty()) {\n    return AdjacentDecrementPlan{0, 0, {}};\n\
    \  }\n  int n = static_cast<int>(a.size());\n  std::int64_t upper = a[0], alt\
    \ = 0;\n  for (int i = 0; i < n; ++i) {\n    alt = a[i] - alt;\n    if (alt <\
    \ 0) {\n      return std::nullopt;\n    }\n    if (!(i & 1)) {\n      upper =\
    \ std::min(upper, alt);\n    }\n  }\n  if (n % 2 == 0 && alt) {\n    return std::nullopt;\n\
    \  }\n  auto level = n % 2 ? alt : upper;\n  if (level > upper) {\n    return\
    \ std::nullopt;\n  }\n  std::vector<std::int64_t> edges;\n  std::int64_t used\
    \ = 0, x = 0;\n  for (int i = 0; i + 1 < n; ++i) {\n    x = a[i] - level - x;\n\
    \    edges.push_back(x);\n    used += x;\n  }\n  return AdjacentDecrementPlan{used,\
    \ static_cast<int>(level), edges};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentPairDecrementEquality.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentPairDecrementEquality.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct AdjacentDecrementPlan {\n  std::int64_t steps;\n  int level;\n  std::vector<std::int64_t>\
    \ edges;\n};\ninline std::optional<AdjacentDecrementPlan>\nadjacent_pair_decrement_equality(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative level\"\
    );\n    }\n  }\n  if (a.empty()) {\n    return AdjacentDecrementPlan{0, 0, {}};\n\
    \  }\n  int n = static_cast<int>(a.size());\n  std::int64_t upper = a[0], alt\
    \ = 0;\n  for (int i = 0; i < n; ++i) {\n    alt = a[i] - alt;\n    if (alt <\
    \ 0) {\n      return std::nullopt;\n    }\n    if (!(i & 1)) {\n      upper =\
    \ std::min(upper, alt);\n    }\n  }\n  if (n % 2 == 0 && alt) {\n    return std::nullopt;\n\
    \  }\n  auto level = n % 2 ? alt : upper;\n  if (level > upper) {\n    return\
    \ std::nullopt;\n  }\n  std::vector<std::int64_t> edges;\n  std::int64_t used\
    \ = 0, x = 0;\n  for (int i = 0; i + 1 < n; ++i) {\n    x = a[i] - level - x;\n\
    \    edges.push_back(x);\n    used += x;\n  }\n  return AdjacentDecrementPlan{used,\
    \ static_cast<int>(level), edges};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AdjacentPairDecrementEquality.hpp
  requiredBy:
  - tests/sequence_transforms/range2_05.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AdjacentPairDecrementEquality.hpp
layout: document
title: "\u96A3\u63A5\u4E8C\u70B9\u306E\u540C\u6642\u6E1B\u7B97\u3060\u3051\u3067\u5168\
  \u70B9\u3092\u6700\u5C11\u624B\u6570\u3067\u63C3\u3048\u308B"
---

非負整数列で隣接二点の値を同時に 1 減らす。負値を作らず全要素を同じにする最少回数と、各辺での回数を求める。

## API

`eez::daily::adjacent_pair_decrement_equality(a)`

最少手数、最後の共通値、辺ごとの回数。揃えられなければ `nullopt`。 入力に負値があれば `invalid_argument`。空列の共通値は便宜上 0。公式の「袋数」は手数の 2 倍。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/AdjacentPairDecrementEquality.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=adjacent_pair_decrement_equality({8,10,5}); assert(p && p->steps==7 && p->level==3);
}
~~~

## 成立する理由

目標値を $h$、第 $i$ 辺の手数を $x_i$ とすると $x_i=a_i-h-x_{i-1}$。偶数番の辺では交代和から $h$ を引いた値、奇数番では交代和そのものになる。全てが非負で、最後の仮想辺が 0 になる範囲で $h$ を最大にすれば、取り去る総量が最小になる。最終値が非負なので、求めた全手はどの順で行っても負値を作らない。

**関連問題：** [USACO 2022 January Bronze Drought](https://usaco.org/index.php?page=viewproblem2&cpid=1181)
