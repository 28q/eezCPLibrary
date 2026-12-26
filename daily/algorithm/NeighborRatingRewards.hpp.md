---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_12.cpp
    title: tests/sequence_transforms/range2_12.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborRatingRewards.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborRatingRewards.hpp
  bundledCode: "#line 2 \"daily/algorithm/NeighborRatingRewards.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborRatingRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborRatingRewards.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct NeighborRewards {\n  std::int64_t total;\n  std::vector<int> amount;\n\
    };\ninline NeighborRewards neighbor_rating_rewards(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  std::vector<int> v(n, 1);\n  for (int i = 1; i < n; ++i) {\n\
    \    if (a[i] > a[i - 1]) {\n      v[i] = v[i - 1] + 1;\n    }\n  }\n  for (int\
    \ i = n - 2; i >= 0; --i) {\n    if (a[i] > a[i + 1]) {\n      v[i] = std::max(v[i],\
    \ v[i + 1] + 1);\n    }\n  }\n  return {std::accumulate(v.begin(), v.end(), std::int64_t(0)),\
    \ v};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborRatingRewards.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborRatingRewards.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct NeighborRewards {\n  std::int64_t total;\n  std::vector<int> amount;\n\
    };\ninline NeighborRewards neighbor_rating_rewards(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ (int)a.size();\n  std::vector<int> v(n, 1);\n  for (int i = 1; i < n; ++i) {\n\
    \    if (a[i] > a[i - 1]) {\n      v[i] = v[i - 1] + 1;\n    }\n  }\n  for (int\
    \ i = n - 2; i >= 0; --i) {\n    if (a[i] > a[i + 1]) {\n      v[i] = std::max(v[i],\
    \ v[i + 1] + 1);\n    }\n  }\n  return {std::accumulate(v.begin(), v.end(), std::int64_t(0)),\
    \ v};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NeighborRatingRewards.hpp
  requiredBy:
  - tests/sequence_transforms/range2_12.cpp
  timestamp: '2026-12-27 02:47:34+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NeighborRatingRewards.hpp
layout: document
title: "\u4E21\u96A3\u3068\u306E\u8A55\u70B9\u5DEE\u3092\u5B88\u308B\u6700\u5C11\u306E\
  \u6B63\u6574\u6570\u5831\u916C\u3092\u6C42\u3081\u308B"
---

整数の評点列に対し各人へ正整数の報酬を配る。隣り合い一方の評点が高ければその報酬も厳密に大きくする。総数が最小の配分を求める。

## API

`eez::daily::neighbor_rating_rewards(ratings)`

各点で同時に最小となる配分と、その総和。 同点間には制約なし。空列の総数は零。総和は `int64_t`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/NeighborRatingRewards.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=neighbor_rating_rewards({1,0,2}); assert((p.amount==std::vector<int>{2,1,2}) && p.total==5);
}
~~~

## 成立する理由

左からの連続上昇長と右からの連続上昇長は、それぞれ値を一ずつ増やす必要から下界になる。二方向の下界の最大を配ると、すべての辺を満たして点ごとの下界と一致する。

**関連問題：** [LC135](https://leetcode.com/problems/candy/)
