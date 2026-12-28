---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range2_56.cpp
    title: tests/sequence_transforms/range2_56.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetGrowthTargetTime.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsetGrowthTargetTime.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SubsetGrowthTargetTime.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsetGrowthTargetTime.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetGrowthTargetTime.hpp.html\n\
    #pragma once\n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include\
    \ <limits>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct GrowthTargetTime {\n  std::int64_t\
    \ time, start;\n  int rate;\n};\ninline std::optional<GrowthTargetTime> subset_growth_target_time(const\
    \ std::vector<int> &a,\n                                                     \
    \            std::int64_t target) {\n  using I = std::int64_t;\n  if (a.size()\
    \ > 200) {\n    throw std::length_error(\"quartic DP permits at most 200 items\"\
    );\n  }\n  for (int x : a) {\n    if (x < 0) {\n      throw std::invalid_argument(\"\
    nonnegative resources required\");\n    }\n  }\n  I sum = std::accumulate(a.begin(),\
    \ a.end(), I(0));\n  if (target < sum) {\n    throw std::invalid_argument(\"target\
    \ must be at least the initial total\");\n  }\n  int n = int(a.size());\n  std::optional<GrowthTargetTime>\
    \ out;\n  for (int k = 1; k <= n; ++k) {\n    std::vector<std::vector<I>> dp(k\
    \ + 1, std::vector<I>(k, -1));\n    dp[0][0] = 0;\n    int seen = 0;\n    for\
    \ (int x : a) {\n      ++seen;\n      for (int j = std::min(k, seen); j >= 1;\
    \ --j) {\n        for (int r = 0; r < k; ++r) {\n          if (dp[j - 1][r] >=\
    \ 0) {\n            auto &next = dp[j][(std::int64_t(r) + x) % k];\n         \
    \   next = std::max(next, dp[j - 1][r] + x);\n          }\n        }\n      }\n\
    \    }\n    I start = dp[k][target % k];\n    if (start >= 0 && (!out || (target\
    \ - start) / k < out->time)) {\n      out = GrowthTargetTime{(target - start)\
    \ / k, start, k};\n    }\n  }\n  return out;\n}\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SubsetGrowthTargetTime.hpp
  requiredBy:
  - tests/sequence_transforms/range2_56.cpp
  timestamp: '2026-12-28 17:16:07+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SubsetGrowthTargetTime.hpp
layout: document
title: "\u9078\u3093\u3060\u500B\u6570\u305A\u3064\u5897\u3048\u308B\u521D\u671F\u548C\
  \u304C\u76EE\u6A19\u3068\u4E00\u81F4\u3059\u308B\u6700\u901F\u6642\u523B\u3092\u6C42\
  \u3081\u308B"
---

非負の資源列から非空部分集合を選び、その和を初期量とする。毎時、選んだ個数だけ増えるとき、量が指定目標にちょうど一致する最少整数時刻を求める。

## API

`eez::daily::subset_growth_target_time(a,target)`

time、初期量 start、増加率 rate。不可能なら nullopt。 目標が全初期資源の総和以上である場合に限る。$N\le200$。

**計算量：** $O(N^4)$ 時間、$O(N^2)$ 空間。

## 使用例

~~~cpp
#include "daily/algorithm/SubsetGrowthTargetTime.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    auto q=subset_growth_target_time({2,3},9); assert(q && q->time==2 && q->rate==2);
}
~~~

## 成立する理由

最終選択数 k を固定し、途中の選択数と k での剰余ごとに最大初期和を保存する。どの和も目標を超えないため、適合する剰余で最大の和がその k の到達時刻を最小化する。

**関連問題：** [ABC192F](https://atcoder.jp/contests/abc192/tasks/abc192_f)
