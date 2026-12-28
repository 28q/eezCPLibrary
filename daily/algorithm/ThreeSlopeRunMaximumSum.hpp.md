---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_63.cpp
    title: tests/sequence_transforms/range2_63.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeSlopeRunMaximumSum.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeSlopeRunMaximumSum.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThreeSlopeRunMaximumSum.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeSlopeRunMaximumSum.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeSlopeRunMaximumSum.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <stdexcept>\n#include <vector>\n#include <array>\n#include\
    \ <optional>\nnamespace eez::daily {\nstruct ThreeSlopeRun {\n  std::int64_t sum;\n\
    \  int left, peak, trough, end;\n};\ninline std::optional<ThreeSlopeRun> three_slope_run_maximum_sum(const\
    \ std::vector<int> &a) {\n  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2)) {\n    throw std::length_error(\"sequence too long\");\n  }\n  std::array<std::optional<ThreeSlopeRun>,\
    \ 3> dp{};\n  std::optional<ThreeSlopeRun> best;\n  for (int i = 1; i < int(a.size());\
    \ ++i) {\n    decltype(dp) nx{};\n    auto take = [&](int u, int v) {\n      if\
    \ (!dp[u]) {\n        return;\n      }\n      auto p = *dp[u];\n      p.sum +=\
    \ a[i];\n      p.end = i + 1;\n      if (u == 0 && v == 1) {\n        p.peak =\
    \ i - 1;\n      }\n      if (u == 1 && v == 2) {\n        p.trough = i - 1;\n\
    \      }\n      if (!nx[v] || nx[v]->sum < p.sum) {\n        nx[v] = p;\n    \
    \  }\n    };\n    if (a[i] > a[i - 1]) {\n      nx[0] = ThreeSlopeRun{std::int64_t(a[i])\
    \ + a[i - 1], i - 1, -1, -1, i + 1};\n      take(0, 0);\n      take(1, 2);\n \
    \     take(2, 2);\n    } else if (a[i] < a[i - 1]) {\n      take(0, 1);\n    \
    \  take(1, 1);\n    }\n    dp = nx;\n    if (dp[2] && (!best || best->sum < dp[2]->sum))\
    \ {\n      best = dp[2];\n    }\n  }\n  return best;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeSlopeRunMaximumSum.hpp
  requiredBy:
  - tests/sequence_transforms/range2_63.cpp
  timestamp: '2026-12-28 17:34:30+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeSlopeRunMaximumSum.hpp
layout: document
title: "\u5897\u52A0\u30FB\u6E1B\u5C11\u30FB\u5897\u52A0\u306E\u4E09\u76F8\u3092\u5099\
  \u3048\u305F\u9023\u7D9A\u533A\u9593\u548C\u3092\u6700\u5927\u5316\u3059\u308B"
---

連続区間を山と谷で三つに分け、狭義増加、狭義減少、狭義増加の順で各相に一辺以上含める。区間和の最大値と折返点を求める。

## API

`eez::daily::three_slope_run_maximum_sum(a)`

sum、半開区間 left,end、山 peak、谷 trough。該当区間がなければ nullopt。

**計算量：** $O(N)$ 時間、$O(1)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/ThreeSlopeRunMaximumSum.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    assert(three_slope_run_maximum_sum({1,4,2,7})->sum==14);
}
~~~

## 成立する理由

現在位置で終わる最適和を相ごとに持つ。同じ向きの延長と、折返しで一段進む遷移だけを比較する。

**関連問題：** [LC3640](https://leetcode.com/problems/trionic-array-ii/)
