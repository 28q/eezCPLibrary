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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedJobPeakPartition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedJobPeakPartition.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedJobPeakPartition.hpp\"\n        \
    \     // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedJobPeakPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedJobPeakPartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct JobPeakPartition {\n  std::int64_t cost;\n  std::vector<int>\
    \ ends;\n};\ninline std::optional<JobPeakPartition> ordered_job_peak_partition(const\
    \ std::vector<int> &a,\n                                                     \
    \             int days, bool recover = true) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  if (days < 0) {\n    throw std::invalid_argument(\"\
    negative day count\");\n  }\n  if (days > n || (!days && n)) {\n    return std::nullopt;\n\
    \  }\n  if (!days) {\n    return JobPeakPartition{0, {}};\n  }\n  constexpr L\
    \ inf = std::numeric_limits<L>::max();\n  std::vector<L> prev(n + 1, inf), cur(n\
    \ + 1, inf);\n  prev[0] = 0;\n  std::vector<std::vector<int>> par;\n  if (recover)\
    \ {\n    par.assign(days, std::vector<int>(n + 1));\n  }\n  for (int day = 1;\
    \ day <= days; ++day) {\n    std::fill(cur.begin(), cur.end(), inf);\n    std::vector<int>\
    \ st, origin(n + 1);\n    for (int i = day - 1; i < n; ++i) {\n      if (prev[i]\
    \ != inf) {\n        cur[i + 1] = prev[i] + a[i];\n        origin[i + 1] = i;\n\
    \      }\n      while (!st.empty() && a[st.back()] <= a[i]) {\n        int j =\
    \ st.back();\n        st.pop_back();\n        L c = cur[j + 1] - a[j] + a[i];\n\
    \        if (c < cur[i + 1]) {\n          cur[i + 1] = c;\n          origin[i\
    \ + 1] = origin[j + 1];\n        }\n      }\n      if (!st.empty() && cur[st.back()\
    \ + 1] < cur[i + 1]) {\n        cur[i + 1] = cur[st.back() + 1];\n        origin[i\
    \ + 1] = origin[st.back() + 1];\n      }\n      st.push_back(i);\n    }\n    if\
    \ (recover) {\n      par[day - 1] = std::move(origin);\n    }\n    prev.swap(cur);\n\
    \  }\n  std::vector<int> e;\n  if (recover) {\n    int end = n;\n    for (int\
    \ d = days - 1; d >= 0; --d) {\n      e.push_back(end);\n      end = par[d][end];\n\
    \    }\n    std::reverse(e.begin(), e.end());\n  }\n  return JobPeakPartition{prev[n],\
    \ e};\n}\n} // namespace eez::daily\n"
  code: "#pragma once // eez CP Library:\n             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedJobPeakPartition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedJobPeakPartition.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct JobPeakPartition {\n  std::int64_t cost;\n  std::vector<int>\
    \ ends;\n};\ninline std::optional<JobPeakPartition> ordered_job_peak_partition(const\
    \ std::vector<int> &a,\n                                                     \
    \             int days, bool recover = true) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using L\
    \ = std::int64_t;\n  int n = (int)a.size();\n  if (days < 0) {\n    throw std::invalid_argument(\"\
    negative day count\");\n  }\n  if (days > n || (!days && n)) {\n    return std::nullopt;\n\
    \  }\n  if (!days) {\n    return JobPeakPartition{0, {}};\n  }\n  constexpr L\
    \ inf = std::numeric_limits<L>::max();\n  std::vector<L> prev(n + 1, inf), cur(n\
    \ + 1, inf);\n  prev[0] = 0;\n  std::vector<std::vector<int>> par;\n  if (recover)\
    \ {\n    par.assign(days, std::vector<int>(n + 1));\n  }\n  for (int day = 1;\
    \ day <= days; ++day) {\n    std::fill(cur.begin(), cur.end(), inf);\n    std::vector<int>\
    \ st, origin(n + 1);\n    for (int i = day - 1; i < n; ++i) {\n      if (prev[i]\
    \ != inf) {\n        cur[i + 1] = prev[i] + a[i];\n        origin[i + 1] = i;\n\
    \      }\n      while (!st.empty() && a[st.back()] <= a[i]) {\n        int j =\
    \ st.back();\n        st.pop_back();\n        L c = cur[j + 1] - a[j] + a[i];\n\
    \        if (c < cur[i + 1]) {\n          cur[i + 1] = c;\n          origin[i\
    \ + 1] = origin[j + 1];\n        }\n      }\n      if (!st.empty() && cur[st.back()\
    \ + 1] < cur[i + 1]) {\n        cur[i + 1] = cur[st.back() + 1];\n        origin[i\
    \ + 1] = origin[st.back() + 1];\n      }\n      st.push_back(i);\n    }\n    if\
    \ (recover) {\n      par[day - 1] = std::move(origin);\n    }\n    prev.swap(cur);\n\
    \  }\n  std::vector<int> e;\n  if (recover) {\n    int end = n;\n    for (int\
    \ d = days - 1; d >= 0; --d) {\n      e.push_back(end);\n      end = par[d][end];\n\
    \    }\n    std::reverse(e.begin(), e.end());\n  }\n  return JobPeakPartition{prev[n],\
    \ e};\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedJobPeakPartition.hpp
  requiredBy:
  - tests/sequence_transforms/range2_14.cpp
  timestamp: '2026-12-27 03:05:41+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedJobPeakPartition.hpp
layout: document
title: "\u4ED5\u4E8B\u9806\u3092\u4FDD\u3061\u65E5\u3054\u3068\u306E\u6700\u5927\u96E3\
  \u5EA6\u306E\u5408\u8A08\u3092\u6700\u5C0F\u5316\u3059\u308B"
---

仕事列を順序を保ってちょうど $D$ 個の非空な日に分割する。一日の費用がその日の仕事の最大難度であるとき、総費用を最小化する。

## API

`eez::daily::ordered_job_peak_partition(a,days,recover=true)`

最小費用と任意で各日の終了位置（半開端）。分割不能なら `nullopt`。 負の難度も許す。零日は空の仕事列だけに可能。`recover=false` では端点を構築しない。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(DN)$ 時間。復元あり $O(DN)$、なし $O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/OrderedJobPeakPartition.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=ordered_job_peak_partition({6,5,4,3,2,1},2); assert(p && p->cost==7 && p->ends==std::vector<int>({5,6}));
}
~~~

## 成立する理由

最後の日の開始候補を、その日内の最大難度で単調スタックにまとめる。新要素以下の最大値の組は新要素に統合し、以前の費用から最大値だけを差し替える。それより大きい組では既存費用を保つ。各添字は各日一度ずつ入出する。

**関連問題：** [LC1335](https://leetcode.com/problems/minimum-difficulty-of-a-job-schedule/)
