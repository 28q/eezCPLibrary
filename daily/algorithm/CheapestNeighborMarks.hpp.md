---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_04.cpp
    title: tests/sequence_transforms/range2_04.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestNeighborMarks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheapestNeighborMarks.hpp
  bundledCode: "#line 2 \"daily/algorithm/CheapestNeighborMarks.hpp\"\n          \
    \   // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheapestNeighborMarks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestNeighborMarks.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CheapestMarkPlan {\n  std::int64_t score;\n  std::vector<int> picked;\n\
    };\ninline CheapestMarkPlan cheapest_neighbor_marks(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<int>\
    \ order(a.size());\n  std::iota(order.begin(), order.end(), 0);\n  std::sort(order.begin(),\
    \ order.end(),\n            [&](int x, int y) { return a[x] != a[y] ? a[x] < a[y]\
    \ : x < y; });\n  std::vector<bool> marked(a.size());\n  CheapestMarkPlan res{0,\
    \ {}};\n  for (int i : order) {\n    if (!marked[i]) {\n      marked[i] = true;\n\
    \      if (i) {\n        marked[i - 1] = true;\n      }\n      if (i + 1 < static_cast<int>(a.size()))\
    \ {\n        marked[i + 1] = true;\n      }\n      res.score += a[i];\n      res.picked.push_back(i);\n\
    \    }\n  }\n  return res;\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheapestNeighborMarks.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestNeighborMarks.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct CheapestMarkPlan {\n  std::int64_t score;\n  std::vector<int> picked;\n\
    };\ninline CheapestMarkPlan cheapest_neighbor_marks(const std::vector<int> &a)\
    \ {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::vector<int>\
    \ order(a.size());\n  std::iota(order.begin(), order.end(), 0);\n  std::sort(order.begin(),\
    \ order.end(),\n            [&](int x, int y) { return a[x] != a[y] ? a[x] < a[y]\
    \ : x < y; });\n  std::vector<bool> marked(a.size());\n  CheapestMarkPlan res{0,\
    \ {}};\n  for (int i : order) {\n    if (!marked[i]) {\n      marked[i] = true;\n\
    \      if (i) {\n        marked[i - 1] = true;\n      }\n      if (i + 1 < static_cast<int>(a.size()))\
    \ {\n        marked[i + 1] = true;\n      }\n      res.score += a[i];\n      res.picked.push_back(i);\n\
    \    }\n  }\n  return res;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CheapestNeighborMarks.hpp
  requiredBy:
  - tests/sequence_transforms/range2_04.cpp
  timestamp: '2026-12-27 02:11:50+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CheapestNeighborMarks.hpp
layout: document
title: "\u6700\u5B89\u306E\u672A\u51E6\u7406\u70B9\u3068\u5143\u306E\u96A3\u3092\u5370\
  \u4ED8\u3051\u3057\u3066\u9078\u629E\u9806\u3092\u6C42\u3081\u308B"
---

値と元の添字の辞書順が最小の未処理点を選び、そこおよび元の両隣を処理済みにする。この操作を全点が処理済みになるまで繰り返す。

## API

`eez::daily::cheapest_neighbor_marks(a)`

選んだ位置の順序と値の総和。 同値なら左が先。印の付いた位置は縮約せず、隣は元の添字で判断する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間 $O(N\log N)$、領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/CheapestNeighborMarks.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=cheapest_neighbor_marks({2,1,3,4,5,2}); assert(x.score==7 && x.picked.size()==3);
}
~~~

## 成立する理由

候補の優先順位は印付けにより変化しない。最初に優先順位順に並べ、その走査時点でまだ印がなければ選ぶと、未処理点から毎回最小を探した場合と同じ選択列になる。

**関連問題：** [LC2593](https://leetcode.com/problems/find-score-of-an-array-after-marking-all-elements/)
