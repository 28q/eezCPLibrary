---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_20.cpp
    title: tests/sequence_transforms/range2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MexOverwriteMaximumSumPlan.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexOverwriteMaximumSumPlan.hpp
  bundledCode: "#line 2 \"daily/algorithm/MexOverwriteMaximumSumPlan.hpp\"\n     \
    \        // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexOverwriteMaximumSumPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MexOverwriteMaximumSumPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct MexOverwriteMaximumPlan {\n  std::int64_t score = 0;\n  std::vector<std::pair<int,\
    \ int>> operations;\n};\ninline MexOverwriteMaximumPlan mex_overwrite_maximum_sum_plan(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  if (a.size() > 18) {\n\
    \    throw std::length_error(\"at most 18 entries\");\n  }\n  const int n = (int)a.size();\n\
    \  for (int v : a) {\n    if (v < 0) {\n      throw std::invalid_argument(\"negative\
    \ entry\");\n    }\n  }\n  std::vector<I> dp(n + 1);\n  std::vector<int> from(n\
    \ + 1, -1);\n  for (int r = 1; r <= n; ++r) {\n    dp[r] = dp[r - 1] + a[r - 1];\n\
    \    for (int l = 0; l < r; ++l) {\n      I score = dp[l] + (r - l) * (r - l);\n\
    \      if (score > dp[r]) {\n        dp[r] = score;\n        from[r] = l;\n  \
    \    }\n    }\n  }\n  MexOverwriteMaximumPlan out;\n  out.score = dp[n];\n  auto\
    \ v = a;\n  auto apply = [&](int l, int r) {\n    unsigned bits = 0;\n    for\
    \ (int i = l; i < r; ++i) {\n      if (v[i] < r - l) {\n        bits |= 1U <<\
    \ v[i];\n      }\n    }\n    int mex = 0;\n    while ((bits >> mex) & 1U) {\n\
    \      ++mex;\n    }\n    std::fill(v.begin() + l, v.begin() + r, mex);\n    out.operations.emplace_back(l,\
    \ r);\n  };\n  auto prepare = [&](auto &&self, int l, int r) -> void {\n    if\
    \ (r - l == 1) {\n      if (v[l] != 0) {\n        apply(l, r);\n      }\n    \
    \  return;\n    }\n    self(self, l, r - 1);\n    apply(l, r);\n    self(self,\
    \ l, r - 1);\n  };\n  for (int r = n; r > 0;) {\n    int l = from[r];\n    if\
    \ (l < 0) {\n      --r;\n      continue;\n    }\n    if (!std::all_of(v.begin()\
    \ + l, v.begin() + r, [](int x) { return x == 0; })) {\n      apply(l, r);\n \
    \     if (v[l] != 0) {\n        apply(l, r);\n      }\n    }\n    prepare(prepare,\
    \ l, r);\n    apply(l, r);\n    r = l;\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MexOverwriteMaximumSumPlan.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MexOverwriteMaximumSumPlan.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct MexOverwriteMaximumPlan {\n  std::int64_t score = 0;\n  std::vector<std::pair<int,\
    \ int>> operations;\n};\ninline MexOverwriteMaximumPlan mex_overwrite_maximum_sum_plan(const\
    \ std::vector<int> &a) {\n  using I = std::int64_t;\n  if (a.size() > 18) {\n\
    \    throw std::length_error(\"at most 18 entries\");\n  }\n  const int n = (int)a.size();\n\
    \  for (int v : a) {\n    if (v < 0) {\n      throw std::invalid_argument(\"negative\
    \ entry\");\n    }\n  }\n  std::vector<I> dp(n + 1);\n  std::vector<int> from(n\
    \ + 1, -1);\n  for (int r = 1; r <= n; ++r) {\n    dp[r] = dp[r - 1] + a[r - 1];\n\
    \    for (int l = 0; l < r; ++l) {\n      I score = dp[l] + (r - l) * (r - l);\n\
    \      if (score > dp[r]) {\n        dp[r] = score;\n        from[r] = l;\n  \
    \    }\n    }\n  }\n  MexOverwriteMaximumPlan out;\n  out.score = dp[n];\n  auto\
    \ v = a;\n  auto apply = [&](int l, int r) {\n    unsigned bits = 0;\n    for\
    \ (int i = l; i < r; ++i) {\n      if (v[i] < r - l) {\n        bits |= 1U <<\
    \ v[i];\n      }\n    }\n    int mex = 0;\n    while ((bits >> mex) & 1U) {\n\
    \      ++mex;\n    }\n    std::fill(v.begin() + l, v.begin() + r, mex);\n    out.operations.emplace_back(l,\
    \ r);\n  };\n  auto prepare = [&](auto &&self, int l, int r) -> void {\n    if\
    \ (r - l == 1) {\n      if (v[l] != 0) {\n        apply(l, r);\n      }\n    \
    \  return;\n    }\n    self(self, l, r - 1);\n    apply(l, r);\n    self(self,\
    \ l, r - 1);\n  };\n  for (int r = n; r > 0;) {\n    int l = from[r];\n    if\
    \ (l < 0) {\n      --r;\n      continue;\n    }\n    if (!std::all_of(v.begin()\
    \ + l, v.begin() + r, [](int x) { return x == 0; })) {\n      apply(l, r);\n \
    \     if (v[l] != 0) {\n        apply(l, r);\n      }\n    }\n    prepare(prepare,\
    \ l, r);\n    apply(l, r);\n    r = l;\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MexOverwriteMaximumSumPlan.hpp
  requiredBy:
  - tests/sequence_transforms/range2_20.cpp
  timestamp: '2026-12-27 03:21:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MexOverwriteMaximumSumPlan.hpp
layout: document
title: "\u533A\u9593MEX\u306B\u3088\u308B\u4E00\u62EC\u4EE3\u5165\u3067\u5230\u9054\
  \u3059\u308B\u6700\u5927\u7DCF\u548C\u3092\u5FA9\u5143\u3059\u308B"
---

非負整数列の任意の非空区間の全要素を、操作直前の区間 MEX に置き換えられる。最終総和を最大化する具体的な操作列を求める。

## API

`eez::daily::mex_overwrite_maximum_sum_plan(a)`

最大和と実行順の0始まり半開区間。 $N\le18$。MEX は区間にない最小非負整数。元の入力値に上限はない（int の範囲）。返す手順は最短とは限らない。

**計算量：** $O(N^2+N2^N)$ 時間、手順保存 $O(2^N)$、他に $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/MexOverwriteMaximumSumPlan.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=mex_overwrite_maximum_sum_plan({1,0,1}); assert(p.score==9 && !p.operations.empty());
}
~~~

## 成立する理由

書き換えた添字の連結成分長を $L$ とすれば、その各最終値は $L$ 以下。逆に区間を一度零にそろえ、再帰的に $0,\ldots,L-1$ を並べて最後に全体を MEX で塗ると $L^2$ を達成する。未変更点とこの区間を分割 DP で選ぶ。

**関連問題：** [CF1956D](https://codeforces.com/contest/1956/problem/D)
