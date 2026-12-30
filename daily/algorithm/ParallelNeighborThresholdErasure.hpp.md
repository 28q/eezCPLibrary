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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelNeighborThresholdErasure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelNeighborThresholdErasure.hpp
  bundledCode: "#line 2 \"daily/algorithm/ParallelNeighborThresholdErasure.hpp\"\n\
    \             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelNeighborThresholdErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelNeighborThresholdErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ThresholdErasureRounds\
    \ {\n  std::vector<std::vector<int>> rounds;\n  std::vector<int> survivors;\n\
    };\ninline ThresholdErasureRounds parallel_neighbor_threshold_erasure(const std::vector<int>\
    \ &a,\n                                                                  const\
    \ std::vector<int> &tol) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != tol.size()) {\n    throw std::invalid_argument(\"different lengths\");\n\
    \  }\n  int n = static_cast<int>(a.size());\n  std::vector<int> l(n), r(n), cand(n);\n\
    \  std::vector<bool> alive(n, true);\n  std::vector<int> seen(n, -1);\n  for (int\
    \ i = 0; i < n; ++i) {\n    if (a[i] < 0 || tol[i] < 0) {\n      throw std::invalid_argument(\"\
    negative weight\");\n    }\n    l[i] = i - 1;\n    r[i] = i + 1;\n    cand[i]\
    \ = i;\n  }\n  ThresholdErasureRounds out;\n  while (!cand.empty()) {\n    std::vector<int>\
    \ gone, next;\n    for (int i : cand) {\n      auto w = (l[i] >= 0 ? std::int64_t(a[l[i]])\
    \ : 0) + (r[i] < n ? std::int64_t(a[r[i]]) : 0);\n      if (w > tol[i]) {\n  \
    \      gone.push_back(i);\n      }\n    }\n    if (gone.empty()) {\n      break;\n\
    \    }\n    for (int i : gone) {\n      alive[i] = false;\n    }\n    int round\
    \ = static_cast<int>(out.rounds.size());\n    for (int i : gone) {\n      for\
    \ (int j : {l[i], r[i]}) {\n        if (j >= 0 && j < n && alive[j] && seen[j]\
    \ != round) {\n          seen[j] = round;\n          next.push_back(j);\n    \
    \    }\n      }\n      if (l[i] >= 0) {\n        r[l[i]] = r[i];\n      }\n  \
    \    if (r[i] < n) {\n        l[r[i]] = l[i];\n      }\n    }\n    out.rounds.push_back(std::move(gone));\n\
    \    cand.swap(next);\n  }\n  for (int i = 0; i < n; ++i) {\n    if (alive[i])\
    \ {\n      out.survivors.push_back(i);\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelNeighborThresholdErasure.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelNeighborThresholdErasure.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\nstruct ThresholdErasureRounds\
    \ {\n  std::vector<std::vector<int>> rounds;\n  std::vector<int> survivors;\n\
    };\ninline ThresholdErasureRounds parallel_neighbor_threshold_erasure(const std::vector<int>\
    \ &a,\n                                                                  const\
    \ std::vector<int> &tol) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (a.size()\
    \ != tol.size()) {\n    throw std::invalid_argument(\"different lengths\");\n\
    \  }\n  int n = static_cast<int>(a.size());\n  std::vector<int> l(n), r(n), cand(n);\n\
    \  std::vector<bool> alive(n, true);\n  std::vector<int> seen(n, -1);\n  for (int\
    \ i = 0; i < n; ++i) {\n    if (a[i] < 0 || tol[i] < 0) {\n      throw std::invalid_argument(\"\
    negative weight\");\n    }\n    l[i] = i - 1;\n    r[i] = i + 1;\n    cand[i]\
    \ = i;\n  }\n  ThresholdErasureRounds out;\n  while (!cand.empty()) {\n    std::vector<int>\
    \ gone, next;\n    for (int i : cand) {\n      auto w = (l[i] >= 0 ? std::int64_t(a[l[i]])\
    \ : 0) + (r[i] < n ? std::int64_t(a[r[i]]) : 0);\n      if (w > tol[i]) {\n  \
    \      gone.push_back(i);\n      }\n    }\n    if (gone.empty()) {\n      break;\n\
    \    }\n    for (int i : gone) {\n      alive[i] = false;\n    }\n    int round\
    \ = static_cast<int>(out.rounds.size());\n    for (int i : gone) {\n      for\
    \ (int j : {l[i], r[i]}) {\n        if (j >= 0 && j < n && alive[j] && seen[j]\
    \ != round) {\n          seen[j] = round;\n          next.push_back(j);\n    \
    \    }\n      }\n      if (l[i] >= 0) {\n        r[l[i]] = r[i];\n      }\n  \
    \    if (r[i] < n) {\n        l[r[i]] = l[i];\n      }\n    }\n    out.rounds.push_back(std::move(gone));\n\
    \    cand.swap(next);\n  }\n  for (int i = 0; i < n; ++i) {\n    if (alive[i])\
    \ {\n      out.survivors.push_back(i);\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParallelNeighborThresholdErasure.hpp
  requiredBy:
  - tests/sequence_transforms/range2_07.cpp
  timestamp: '2026-12-27 02:27:45+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelNeighborThresholdErasure.hpp
layout: document
title: "\u5DE6\u53F3\u306E\u6B8B\u5B58\u96A3\u63A5\u8981\u7D20\u306E\u91CD\u307F\u548C\
  \u304C\u95BE\u5024\u3092\u8D85\u3048\u308B\u70B9\u306E\u540C\u6642\u524A\u9664"
---

各点に重みと閾値がある。各操作の直前に左右の現存する最近点の重み和が自身の閾値を超える点を一斉に削除する。削除順と最後の残存点を求める。

## API

`eez::daily::parallel_neighbor_threshold_erasure(weight, tolerance)`

各ラウンドに消えた元添字の集合と生存した元添字。ラウンド内は順不同、空ラウンドは記録しない。 左右端の無い隣は寄与 0。重みと耐量は非負で長さは同じ。違反は `invalid_argument`。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** 時間・領域 $O(N)$。

## 使用例

~~~cpp
#include "daily/algorithm/ParallelNeighborThresholdErasure.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto x=parallel_neighbor_threshold_erasure({2,4,1},{3,4,2}); assert(x.rounds.size()==1 && x.survivors==std::vector<int>({1}));
}
~~~

## 成立する理由

消去対象は更新前の隣接リンクで全て決めてから外す。次の判定が変化し得るのは、外した点の生存隣接点だけ。一点の削除が追加する候補は高々二個であり、ラウンド内で重複を除けば全体線形となる。

**関連問題：** [CF1922D](https://codeforces.com/problemset/problem/1922/D)
