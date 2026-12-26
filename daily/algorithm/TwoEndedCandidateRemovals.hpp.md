---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_02.cpp
    title: tests/sequence_transforms/range2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedCandidateRemovals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndedCandidateRemovals.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoEndedCandidateRemovals.hpp\"\n      \
    \       // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndedCandidateRemovals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedCandidateRemovals.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct CandidateRemovalTrace {\n\
    \  std::int64_t total;\n  std::vector<int> order;\n};\n// Each round: choose minimum\
    \ (cost, original index) among first/last c survivors.\ninline CandidateRemovalTrace\
    \ two_ended_candidate_removals(const std::vector<int> &a, int k, int c) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"too many values\");\n  }\n  const int n = static_cast<int>(a.size());\n\
    \  if (k < 0 || k > n || c <= 0) {\n    throw std::invalid_argument(\"invalid\
    \ candidates or steps\");\n  }\n  using Key = std::pair<int, int>;\n  using Heap\
    \ = std::priority_queue<Key, std::vector<Key>, std::greater<Key>>;\n  Heap left,\
    \ right;\n  int l = 0, r = n;\n  for (int j = 0; j < c && l < r; ++j) {\n    left.emplace(a[l],\
    \ l);\n    ++l;\n  }\n  for (int j = 0; j < c && l < r; ++j) {\n    --r;\n   \
    \ right.emplace(a[r], r);\n  }\n  CandidateRemovalTrace ans{0, {}};\n  ans.order.reserve(k);\n\
    \  for (int j = 0; j < k; ++j) {\n    const bool take_left = right.empty() ||\
    \ (!left.empty() && left.top() < right.top());\n    auto &heap = take_left ? left\
    \ : right;\n    const auto [v, i] = heap.top();\n    heap.pop();\n    ans.total\
    \ += v;\n    ans.order.push_back(i);\n    if (l < r) {\n      if (take_left) {\n\
    \        left.emplace(a[l], l);\n        ++l;\n      } else {\n        --r;\n\
    \        right.emplace(a[r], r);\n      }\n    }\n  }\n  return ans;\n}\n} //\
    \ namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndedCandidateRemovals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedCandidateRemovals.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct CandidateRemovalTrace {\n\
    \  std::int64_t total;\n  std::vector<int> order;\n};\n// Each round: choose minimum\
    \ (cost, original index) among first/last c survivors.\ninline CandidateRemovalTrace\
    \ two_ended_candidate_removals(const std::vector<int> &a, int k, int c) {\n  if\
    \ (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {\n\
    \    throw std::length_error(\"too many values\");\n  }\n  const int n = static_cast<int>(a.size());\n\
    \  if (k < 0 || k > n || c <= 0) {\n    throw std::invalid_argument(\"invalid\
    \ candidates or steps\");\n  }\n  using Key = std::pair<int, int>;\n  using Heap\
    \ = std::priority_queue<Key, std::vector<Key>, std::greater<Key>>;\n  Heap left,\
    \ right;\n  int l = 0, r = n;\n  for (int j = 0; j < c && l < r; ++j) {\n    left.emplace(a[l],\
    \ l);\n    ++l;\n  }\n  for (int j = 0; j < c && l < r; ++j) {\n    --r;\n   \
    \ right.emplace(a[r], r);\n  }\n  CandidateRemovalTrace ans{0, {}};\n  ans.order.reserve(k);\n\
    \  for (int j = 0; j < k; ++j) {\n    const bool take_left = right.empty() ||\
    \ (!left.empty() && left.top() < right.top());\n    auto &heap = take_left ? left\
    \ : right;\n    const auto [v, i] = heap.top();\n    heap.pop();\n    ans.total\
    \ += v;\n    ans.order.push_back(i);\n    if (l < r) {\n      if (take_left) {\n\
    \        left.emplace(a[l], l);\n        ++l;\n      } else {\n        --r;\n\
    \        right.emplace(a[r], r);\n      }\n    }\n  }\n  return ans;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoEndedCandidateRemovals.hpp
  requiredBy:
  - tests/sequence_transforms/range2_02.cpp
  timestamp: '2026-12-27 02:00:25+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoEndedCandidateRemovals.hpp
layout: document
title: "\u4E21\u7AEF\u304B\u3089\u898B\u3048\u308B\u5019\u88DC\u306E\u6700\u5B89\u70B9\
  \u3092\u9806\u306B\u53D6\u308A\u9664\u304F"
---

毎回、残った列の先頭または末尾 $C$ 個に含まれる最安点を取り除く。価格が同じなら元の添字の小さい方を選び、$K$ 回の取り出し順を求める。

## API

`eez::daily::two_ended_candidate_removals(a,k,c)`

支払総額 `total` と元添字の列 `order`。 $C>0,\ 0\le K\le N$。不正なら `invalid_argument`。候補が重なる場合も二重には入れない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $M=\min(C,N)$ として $O((M+K)\log M)$（$M\le1$ は $O(M+K)$） 時間・$O(M+K)$ 空間（出力込）。

## 使用例

~~~cpp
#include "daily/algorithm/TwoEndedCandidateRemovals.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=two_ended_candidate_removals({8,1,5,2,9},3,2);
    assert(x.total==8 && x.order==std::vector<int>({1,3,2}));
}
~~~

## 成立する理由

左から入った候補と右から入った候補を別のヒープに入れる。二つの先頭の小さい方が全候補の最小。補充は取り出した側だけでよく、二つのポインタが出会えば未登録の要素はない。キーを価格と元位置の対にすることで同額時の規則も保つ。

**関連問題：** [LC2462](https://leetcode.com/problems/total-cost-to-hire-k-workers/)
