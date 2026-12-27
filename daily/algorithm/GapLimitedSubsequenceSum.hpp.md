---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_33.cpp
    title: tests/sequence_transforms/range2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GapLimitedSubsequenceSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GapLimitedSubsequenceSum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/GapLimitedSubsequenceSum.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GapLimitedSubsequenceSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GapLimitedSubsequenceSum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <deque>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct GapLimitedSum {\n  std::int64_t sum;\n\
    \  std::vector<int> indices;\n};\ninline std::optional<GapLimitedSum> gap_limited_subsequence_sum(const\
    \ std::vector<int> &a, int k) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  if (k <\
    \ 0) {\n    throw std::invalid_argument(\"negative gap\");\n  }\n  if (a.empty())\
    \ {\n    return std::nullopt;\n  }\n  int n = (int)a.size(), end = 0;\n  std::vector<std::int64_t>\
    \ dp(n);\n  std::vector<int> from(n, -1);\n  std::deque<int> q;\n  for (int i\
    \ = 0; i < n; ++i) {\n    while (!q.empty() && q.front() < i - k) {\n      q.pop_front();\n\
    \    }\n    dp[i] = a[i];\n    if (!q.empty() && dp[q.front()] > 0) {\n      from[i]\
    \ = q.front();\n      dp[i] += dp[from[i]];\n    }\n    if (dp[i] > dp[end]) {\n\
    \      end = i;\n    }\n    while (!q.empty() && dp[q.back()] <= dp[i]) {\n  \
    \    q.pop_back();\n    }\n    q.push_back(i);\n  }\n  GapLimitedSum all{dp[end],\
    \ {}};\n  for (int i = end; i >= 0; i = from[i]) {\n    all.indices.push_back(i);\n\
    \  }\n  std::reverse(all.indices.begin(), all.indices.end());\n  return all;\n\
    }\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/GapLimitedSubsequenceSum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_33.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GapLimitedSubsequenceSum.hpp
layout: document
title: "\u9078\u3076\u4F4D\u7F6E\u306E\u9593\u9694\u306B\u4E0A\u9650\u304C\u3042\u308B\
  \u6700\u5927\u90E8\u5206\u5217\u548C"
---

整数列から空でない部分列を選び、連続して選ぶ添字の差を $K$ 以下とする。要素和を最大化する添字列を求める。

## API

`eez::daily::gap_limited_subsequence_sum(a,k)`

最大和と元の添字列。空入力なら nullopt。 負値を許し、全て負なら一番大きい一要素を残す。$K=0$ もその一要素だけを許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N)$ 時間・空間。

## 使用例

~~~cpp
#include "daily/algorithm/GapLimitedSubsequenceSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=gap_limited_subsequence_sum({10,2,-10,5,20},2); assert(p && p->sum==37);
}
~~~

## 成立する理由

最後の位置を固定した最良値は、直前 $K$ 位置の最良値の最大と 0 の大きい方に現在値を足したもの。単調 deque で最大とその前駆位置を維持する。

**関連問題：** [LC1425](https://leetcode.com/problems/constrained-subsequence-sum/)
