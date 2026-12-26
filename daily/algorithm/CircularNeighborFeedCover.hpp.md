---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_07.cpp
    title: tests/sequence_transforms/range2_07.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularNeighborFeedCover.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularNeighborFeedCover.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularNeighborFeedCover.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularNeighborFeedCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularNeighborFeedCover.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CircularFeedPlan {\n  std::int64_t cost;\n  std::vector<int> buys;\n\
    };\ninline CircularFeedPlan circular_neighbor_feed_cover(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative price\"\
    );\n    }\n  }\n  if (a.empty()) {\n    return {0, {}};\n  }\n  constexpr auto\
    \ inf = std::numeric_limits<std::int64_t>::max();\n  int n = static_cast<int>(a.size());\n\
    \  CircularFeedPlan out{inf, {}};\n  for (int first = 0; first <= 1; ++first)\
    \ {\n    std::array<std::int64_t, 2> d{inf, inf};\n    d[first] = first ? a[0]\
    \ : 0;\n    std::vector<std::array<int, 2>> par(n);\n    for (int i = 1; i < n;\
    \ ++i) {\n      int cheap = d[0] <= d[1] ? 0 : 1;\n      par[i] = {1, cheap};\n\
    \      d = {d[1], d[cheap] + a[i]};\n    }\n    int end = !first || d[1] < d[0]\
    \ ? 1 : 0;\n    if (d[end] >= out.cost) {\n      continue;\n    }\n    out.cost\
    \ = d[end];\n    out.buys.clear();\n    for (int i = n - 1; i >= 0; --i) {\n \
    \     if (end) {\n        out.buys.push_back(i);\n      }\n      if (i) {\n  \
    \      end = par[i][end];\n      }\n    }\n    std::reverse(out.buys.begin(),\
    \ out.buys.end());\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularNeighborFeedCover.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularNeighborFeedCover.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CircularFeedPlan {\n  std::int64_t cost;\n  std::vector<int> buys;\n\
    };\ninline CircularFeedPlan circular_neighbor_feed_cover(const std::vector<int>\
    \ &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  for (int\
    \ x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"negative price\"\
    );\n    }\n  }\n  if (a.empty()) {\n    return {0, {}};\n  }\n  constexpr auto\
    \ inf = std::numeric_limits<std::int64_t>::max();\n  int n = static_cast<int>(a.size());\n\
    \  CircularFeedPlan out{inf, {}};\n  for (int first = 0; first <= 1; ++first)\
    \ {\n    std::array<std::int64_t, 2> d{inf, inf};\n    d[first] = first ? a[0]\
    \ : 0;\n    std::vector<std::array<int, 2>> par(n);\n    for (int i = 1; i < n;\
    \ ++i) {\n      int cheap = d[0] <= d[1] ? 0 : 1;\n      par[i] = {1, cheap};\n\
    \      d = {d[1], d[cheap] + a[i]};\n    }\n    int end = !first || d[1] < d[0]\
    \ ? 1 : 0;\n    if (d[end] >= out.cost) {\n      continue;\n    }\n    out.cost\
    \ = d[end];\n    out.buys.clear();\n    for (int i = n - 1; i >= 0; --i) {\n \
    \     if (end) {\n        out.buys.push_back(i);\n      }\n      if (i) {\n  \
    \      end = par[i][end];\n      }\n    }\n    std::reverse(out.buys.begin(),\
    \ out.buys.end());\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CircularNeighborFeedCover.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularNeighborFeedCover.hpp
layout: document
title: "\u5186\u74B0\u3067\u81EA\u5DF1\u3068\u6B21\u70B9\u306B\u914D\u308B\u8CFC\u5165\
  \u3067\u5168\u70B9\u3092\u6700\u5B89\u88AB\u8986"
---

円環の位置 $i$ で購入すると自身と次の点を満たす。各購入費用が与えられたとき、全点を満たす最小費用と購入位置を求める。

## API

`eez::daily::circular_neighbor_feed_cover(costs)`

最小費用と昇順の購入位置。 非負費用、空列なら費用 0。一点なら自身を買う。負費用は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/CircularNeighborFeedCover.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=circular_neighbor_feed_cover({2,3,4}); assert(p.cost==5);
}
~~~

## 成立する理由

隣り合う二点をともに不購入としてはならない、という局所条件である。先頭の購入有無を固定し、直前が購入済みかどうかで最小費用を更新する。末尾と先頭の境界条件を最後に調べ、最安解の親を逆にたどる。

**関連問題：** [ABC251E](https://atcoder.jp/contests/abc251/tasks/abc251_e)
