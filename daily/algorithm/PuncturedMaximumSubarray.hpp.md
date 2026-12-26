---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_14.cpp
    title: tests/sequence_transforms/range2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PuncturedMaximumSubarray.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PuncturedMaximumSubarray.hpp
  bundledCode: "#line 2 \"daily/algorithm/PuncturedMaximumSubarray.hpp\"\n       \
    \      // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PuncturedMaximumSubarray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PuncturedMaximumSubarray.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct PuncturedSubarrayPlan {\n\
    \  std::int64_t sum;\n  int left, right;\n  std::vector<int> erased;\n};\ninline\
    \ std::optional<PuncturedSubarrayPlan> punctured_maximum_subarray(const std::vector<int>\
    \ &a,\n                                                                      \
    \ int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative budget\");\n  }\n  int n =\
    \ (int)a.size();\n  if (!n) {\n    return std::nullopt;\n  }\n  k = std::min(k,\
    \ n - 1);\n  using L = std::int64_t;\n  struct S {\n    L val;\n    int l;\n \
    \ };\n  constexpr L neg = std::numeric_limits<L>::min();\n  std::vector<S> d(k\
    \ + 1, {neg, 0}), nxt(k + 1);\n  L best = neg;\n  int holes = k, ll = 0, rr =\
    \ 0;\n  for (int i = 0; i < n; ++i) {\n    for (int j = 0; j <= k; ++j) {\n  \
    \    S take = d[j];\n      if (take.val != neg) {\n        take.val += a[i];\n\
    \      }\n      if (!j && a[i] > take.val) {\n        take = {a[i], i};\n    \
    \  }\n      if (take.val != neg && (take.val > best || (take.val == best && j\
    \ < holes))) {\n        best = take.val;\n        holes = j;\n        ll = take.l;\n\
    \        rr = i + 1;\n      }\n      nxt[j] = take;\n      if (j && d[j - 1].val\
    \ > nxt[j].val) {\n        nxt[j] = d[j - 1];\n      }\n    }\n    d.swap(nxt);\n\
    \  }\n  std::priority_queue<std::pair<int, int>> q;\n  if (holes) {\n    for (int\
    \ i = ll; i < rr; ++i) {\n      q.emplace(a[i], i);\n      if ((int)q.size() >\
    \ holes) {\n        q.pop();\n      }\n    }\n  }\n  std::vector<int> erased;\n\
    \  while (!q.empty()) {\n    erased.push_back(q.top().second);\n    q.pop();\n\
    \  }\n  std::sort(erased.begin(), erased.end());\n  return PuncturedSubarrayPlan{best,\
    \ ll, rr, erased};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PuncturedMaximumSubarray.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PuncturedMaximumSubarray.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct PuncturedSubarrayPlan {\n\
    \  std::int64_t sum;\n  int left, right;\n  std::vector<int> erased;\n};\ninline\
    \ std::optional<PuncturedSubarrayPlan> punctured_maximum_subarray(const std::vector<int>\
    \ &a,\n                                                                      \
    \ int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative budget\");\n  }\n  int n =\
    \ (int)a.size();\n  if (!n) {\n    return std::nullopt;\n  }\n  k = std::min(k,\
    \ n - 1);\n  using L = std::int64_t;\n  struct S {\n    L val;\n    int l;\n \
    \ };\n  constexpr L neg = std::numeric_limits<L>::min();\n  std::vector<S> d(k\
    \ + 1, {neg, 0}), nxt(k + 1);\n  L best = neg;\n  int holes = k, ll = 0, rr =\
    \ 0;\n  for (int i = 0; i < n; ++i) {\n    for (int j = 0; j <= k; ++j) {\n  \
    \    S take = d[j];\n      if (take.val != neg) {\n        take.val += a[i];\n\
    \      }\n      if (!j && a[i] > take.val) {\n        take = {a[i], i};\n    \
    \  }\n      if (take.val != neg && (take.val > best || (take.val == best && j\
    \ < holes))) {\n        best = take.val;\n        holes = j;\n        ll = take.l;\n\
    \        rr = i + 1;\n      }\n      nxt[j] = take;\n      if (j && d[j - 1].val\
    \ > nxt[j].val) {\n        nxt[j] = d[j - 1];\n      }\n    }\n    d.swap(nxt);\n\
    \  }\n  std::priority_queue<std::pair<int, int>> q;\n  if (holes) {\n    for (int\
    \ i = ll; i < rr; ++i) {\n      q.emplace(a[i], i);\n      if ((int)q.size() >\
    \ holes) {\n        q.pop();\n      }\n    }\n  }\n  std::vector<int> erased;\n\
    \  while (!q.empty()) {\n    erased.push_back(q.top().second);\n    q.pop();\n\
    \  }\n  std::sort(erased.begin(), erased.end());\n  return PuncturedSubarrayPlan{best,\
    \ ll, rr, erased};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PuncturedMaximumSubarray.hpp
  requiredBy:
  - tests/sequence_transforms/range2_14.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PuncturedMaximumSubarray.hpp
layout: document
title: "\u533A\u9593\u306E\u4E2D\u304B\u3089\u9AD8\u3005 K \u70B9\u3092\u53D6\u308A\
  \u9664\u3044\u3066\u6B8B\u308B\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数列の非空区間を選び、その中の高々 $K$ 点を削除する。少なくとも一要素を残すとき、最大の残存和と実現方法を求める。

## API

`eez::daily::punctured_maximum_subarray(a,k)`

最大和、元の区間、削除した添字列。空の入力では `nullopt`。 $K$ は非負。全要素が負でも空列にはしない。同点なら少ない削除手数を優先する。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N(K'+1))$ 時間、$O(K'+1)$ 作業空間。$K'=\min(K,N-1)$。

## 使用例

~~~cpp
#include "daily/algorithm/PuncturedMaximumSubarray.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=punctured_maximum_subarray({1,-2,0,3},1); assert(p && p->sum==4 && p->erased==std::vector<int>{1});
}
~~~

## 成立する理由

現在位置まで続く選択を、すでに削除した数別に管理する。次の値を残す・捨てる・新たに開始する以外の遷移はない。最適区間が決まれば、その区間で最も小さい指定個数を削ることが最適である。

**関連問題：** [LC1186](https://leetcode.com/problems/maximum-subarray-sum-with-one-deletion/)
