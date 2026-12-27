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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTargetSumShortestRanges.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTargetSumShortestRanges.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoTargetSumShortestRanges.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTargetSumShortestRanges.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTargetSumShortestRanges.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <map>\n#include <optional>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    inline std::optional<std::array<std::pair<int, int>, 2>>\ntwo_target_sum_shortest_ranges(const\
    \ std::vector<int> &a, std::int64_t target) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  using I\
    \ = std::int64_t;\n  using P = std::pair<int, int>;\n  int n = int(a.size());\n\
    \  P none{-1, n + 1};\n  std::vector<P> best(n + 1, none);\n  std::map<I, int>\
    \ last{{0, 0}};\n  std::optional<std::array<P, 2>> ans;\n  int len = n + 1;\n\
    \  I s = 0;\n  for (int i = 1; i <= n; ++i) {\n    s += a[i - 1];\n    best[i]\
    \ = best[i - 1];\n    if (!(target > 0 && s < std::numeric_limits<I>::min() +\
    \ target) &&\n        !(target < 0 && s > std::numeric_limits<I>::max() + target))\
    \ {\n      auto q = last.find(s - target);\n      if (q != last.end()) {\n   \
    \     int l = q->second;\n        int prior = best[l].second - best[l].first;\n\
    \        if (best[l].first >= 0 && prior + i - l < len) {\n          len = prior\
    \ + i - l;\n          ans = std::array<P, 2>{best[l], P{l, i}};\n        }\n \
    \       if (i - l < best[i].second - best[i].first) {\n          best[i] = {l,\
    \ i};\n        }\n      }\n    }\n    last[s] = i;\n  }\n  return ans;\n}\n} //\
    \ namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoTargetSumShortestRanges.hpp
  requiredBy:
  - tests/sequence_transforms/range2_33.cpp
  timestamp: '2026-12-27 17:58:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoTargetSumShortestRanges.hpp
layout: document
title: "\u540C\u3058\u76EE\u6A19\u548C\u3092\u6301\u3064\u7D20\u306A\u4E8C\u533A\u9593\
  \u306E\u9577\u3055\u306E\u548C\u3092\u6700\u5C0F\u306B\u3059\u308B"
---

符号付き整数列から、和がともに指定値になる二つの重ならない非空連続区間を選び、長さの合計を最小化する。

## API

`eez::daily::two_target_sum_shortest_ranges(a,target)`

二区間を左から半開区間で返す。実現不能なら nullopt。 目標 0・負値・同じ累積和の繰り返しを含めて扱う。隣接する二区間も選べる。 実装の添字上限は $N\le\lfloor\mathrm{INT\_MAX}/2\rfloor$（超過は `length_error`）。

**計算量：** $O(N\log N)$ 時間、$O(N)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/TwoTargetSumShortestRanges.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto p=two_target_sum_shortest_ranges({3,2,2,4,3},3); assert(p && (*p)[0].second-(*p)[0].first+(*p)[1].second-(*p)[1].first==2);
}
~~~

## 成立する理由

各右端で有効な開始位置のうち一番遅いものだけを考えれば、その区間は短く、左側で先行区間を探せる範囲も広い。累積和の最終出現と各接頭辞の最短一区間を記録する。

**関連問題：** [LC1477](https://leetcode.com/problems/find-two-non-overlapping-sub-arrays-each-with-target-sum/)
