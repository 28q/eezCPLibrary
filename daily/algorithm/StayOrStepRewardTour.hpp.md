---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_08.cpp
    title: tests/sequence_grid2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_08_samples.cpp
    title: tests/sequence_grid2_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StayOrStepRewardTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StayOrStepRewardTour.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StayOrStepRewardTour.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/StayOrStepRewardTour.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StayOrStepRewardTour.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t stay_or_step_reward_tour(const Matrix &a, Cell p, std::uint64_t\
    \ k) {\n  auto [h, w] = detail::shape(a);\n  if (p.r < 0 || p.r >= h || p.c <\
    \ 0 || p.c >= w || k > 4000000000ULL) {\n    throw std::invalid_argument(\"start\
    \ or step limit\");\n  }\n  if (!k) {\n    return 0;\n  }\n  int n = h * w, t\
    \ = static_cast<int>(std::min<std::uint64_t>(k, n - 1));\n  constexpr auto low\
    \ = std::numeric_limits<std::int64_t>::min();\n  std::vector<std::int64_t> dp(n,\
    \ low);\n  dp[p.r * w + p.c] = 0;\n  for (int u = 0; u < t; ++u) {\n    std::vector<std::int64_t>\
    \ next(n, low);\n    for (int v = 0; v < n; ++v) {\n      auto score = dp[v];\n\
    \      for (int d = 0; d < 4; ++d) {\n        int r = v / w + detail::dr[d], c\
    \ = v % w + detail::dc[d];\n        if (r >= 0 && r < h && c >= 0 && c < w) {\n\
    \          score = std::max(score, dp[r * w + c]);\n        }\n      }\n     \
    \ if (score != low) {\n        next[v] = score + a[v / w][v % w];\n      }\n \
    \   }\n    dp = std::move(next);\n  }\n  auto ans = low;\n  for (int v = 0; v\
    \ < n; ++v) {\n    if (dp[v] != low) {\n      ans = std::max(ans, dp[v] + static_cast<std::int64_t>(k\
    \ - t) * a[v / w][v % w]);\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StayOrStepRewardTour.hpp
  requiredBy:
  - tests/sequence_grid2_08_samples.cpp
  - tests/sequence_grid2_08.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StayOrStepRewardTour.hpp
layout: document
title: "K \u6B69\u306E\u79FB\u52D5\u307E\u305F\u306F\u5F85\u6A5F\u306B\u3088\u308B\
  \u683C\u5B50\u4E0A\u306E\u6700\u5927\u91CD\u307F\u548C"
---

整数報酬盤と開始セル、手数 K を与える。毎手、その場に残るか四近傍へ移り、手の終了時にいるセルの報酬を得る。ちょうど K 手後の最大総得点を求める。

## API

`stay_or_step_reward_tour(a,start,k)`。負報酬も可。Kは0〜4,000,000,000。開始時の点数は加えない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StayOrStepRewardTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(stay_or_step_reward_tour({{-2,5}},{0,0},1000000000)==5000000000LL);
}
~~~
{% endraw %}

## 正当性

任意の行動列で最大の報酬を持つ訪問セルに注目する。その初訪問後はずっとそこで待機してよい。そこまでの経路のループも消し、浮いた時間を最大報酬セルで待てば損をしない。したがってセル数を N として高々 N−1 回移動後に待つ最適解があり、それ以降は終点の報酬を掛けて一度に加算できる。

## 計算量・制約

$N=HW$ とすると、$K>0$ で時間 $O(N\min(N,K))$、領域 $O(N)$。
