---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_57.cpp
    title: tests/sequence_transforms/range2_57.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumLengthSegmentsMaxSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumLengthSegmentsMaxSum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MinimumLengthSegmentsMaxSum.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumLengthSegmentsMaxSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumLengthSegmentsMaxSum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <optional>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct LengthFloorSelection {\n  std::int64_t\
    \ sum;\n  std::vector<std::pair<int, int>> ranges;\n};\ninline std::optional<LengthFloorSelection>\n\
    minimum_length_segments_max_sum(const std::vector<int> &a, int k, int width) {\n\
    \  using I = std::int64_t;\n  if (k < 0 || width < 1) {\n    throw std::invalid_argument(\"\
    bad segment count or width\");\n  }\n  if (a.size() > std::size_t(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  int n =\
    \ int(a.size());\n  if (k > n / width) {\n    return std::nullopt;\n  }\n  if\
    \ (!k) {\n    return LengthFloorSelection{0, {}};\n  }\n  std::vector<I> pref(n\
    \ + 1), dp(n + 1);\n  for (int i = 0; i < n; ++i) {\n    pref[i + 1] = pref[i]\
    \ + a[i];\n  }\n  constexpr I neg = std::numeric_limits<I>::min();\n  std::vector<std::vector<int>>\
    \ begin(k, std::vector<int>(n + 1, -1));\n  for (int z = 0; z < k; ++z) {\n  \
    \  std::vector<I> next(n + 1, neg);\n    I best = neg;\n    int pos = -1;\n  \
    \  for (int r = 1; r <= n; ++r) {\n      next[r] = next[r - 1];\n      if (r >=\
    \ width && dp[r - width] != neg) {\n        I v = dp[r - width] - pref[r - width];\n\
    \        if (v > best) {\n          best = v;\n          pos = r - width;\n  \
    \      }\n      }\n      if (pos >= 0 && best + pref[r] > next[r]) {\n       \
    \ next[r] = best + pref[r];\n        begin[z][r] = pos;\n      }\n    }\n    dp.swap(next);\n\
    \  }\n  LengthFloorSelection out{dp[n], {}};\n  for (int z = k - 1, r = n; z >=\
    \ 0;) {\n    int l = begin[z][r];\n    if (l < 0) {\n      --r;\n    } else {\n\
    \      out.ranges.emplace_back(l, r);\n      r = l;\n      --z;\n    }\n  }\n\
    \  std::reverse(out.ranges.begin(), out.ranges.end());\n  return out;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MinimumLengthSegmentsMaxSum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_57.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumLengthSegmentsMaxSum.hpp
layout: document
title: "\u5404\u533A\u9593\u9577\u306B\u4E0B\u9650\u306E\u3042\u308B\u975E\u4EA4\u5DEE\
  K\u533A\u9593\u306E\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

整数列に対し、それぞれの長さが $W$ 以上の非交差区間をちょうど $K$ 本選び、和を最大化する。

## API

`eez::daily::minimum_length_segments_max_sum(a,k,width)`

最大 sum と各半開区間 ranges。配置できないとき nullopt。 $W\ge1,\;K\ge0$。空隙も隣接した区間も許す。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(NK)$ 時間・空間（$K=0$ は定数時間）。

## 使用例

~~~cpp
#include "daily/algorithm/MinimumLengthSegmentsMaxSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=minimum_length_segments_max_sum({1,2,-1,3,3,4},2,2); assert(q && q->sum==13);
}
~~~

## 成立する理由

右端を1ずつ延ばすと、その右端で終わる区間の左端候補が一つずつ増える。前段の最適和からその左端の接頭和を引いた最大値を持ち、右端の接頭和を加えるだけで遷移できる。

**関連問題：** [LC3473](https://leetcode.com/problems/sum-of-k-subarrays-with-length-at-least-m/)
