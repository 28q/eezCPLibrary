---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_29.cpp
    title: tests/sequence_grid2_29.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_29_samples.cpp
    title: tests/sequence_grid2_29_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleMinimumCutReward.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleMinimumCutReward.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RectangleMinimumCutReward.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleMinimumCutReward.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleMinimumCutReward.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t rectangle_minimum_cut_reward(const Matrix &a) {\n  auto\
    \ [H, W] = detail::shape(a);\n  if (H > 40 || W > 40) {\n    throw std::length_error(\"\
    rectangle DP\");\n  }\n  if (!H || !W) {\n    return 0;\n  }\n  using I = std::int64_t;\n\
    \  auto ix = [&](int r, int c, int v, int u) { return ((r * W + c) * H + v) *\
    \ W + u; };\n  int n = H * W * H * W;\n  std::vector<int> mn(n);\n  std::vector<I>\
    \ dp(n);\n  for (int h = 1; h <= H; ++h) {\n    for (int w = 1; w <= W; ++w) {\n\
    \      for (int r = 0; r + h <= H; ++r) {\n        for (int c = 0; c + w <= W;\
    \ ++c) {\n          int v = r + h - 1, u = c + w - 1, i = ix(r, c, v, u);\n  \
    \        mn[i] = a[v][u];\n          if (h > 1) {\n            mn[i] = std::min(mn[i],\
    \ mn[ix(r, c, v - 1, u)]);\n          }\n          if (w > 1) {\n            mn[i]\
    \ = std::min(mn[i], mn[ix(r, c, v, u - 1)]);\n          }\n          if (h ==\
    \ 1 && w == 1) {\n            continue;\n          }\n          I best = INT64_MIN;\n\
    \          for (int y = r; y < v; ++y) {\n            best = std::max(best, dp[ix(r,\
    \ c, y, u)] + dp[ix(y + 1, c, v, u)]);\n          }\n          for (int x = c;\
    \ x < u; ++x) {\n            best = std::max(best, dp[ix(r, c, v, x)] + dp[ix(r,\
    \ x + 1, v, u)]);\n          }\n          dp[i] = best + mn[i];\n        }\n \
    \     }\n    }\n  }\n  return dp[ix(0, 0, H - 1, W - 1)];\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RectangleMinimumCutReward.hpp
  requiredBy:
  - tests/sequence_grid2_29_samples.cpp
  - tests/sequence_grid2_29.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RectangleMinimumCutReward.hpp
layout: document
title: "\u5B8C\u5168\u306B\u5358\u30BB\u30EB\u3078\u5206\u5272\u3059\u308B\u76F4\u7DDA\
  \u5207\u65AD\u3067\u5F97\u308B\u6700\u5927\u5831\u916C"
---

矩形の整数盤を、各回一枚に水平または垂直の完全な切れ目を入れて二分する。切る直前のその矩形内の最小値を得点として全セルを分離したときの最大得点を求める。

## API

`rectangle_minimum_cut_reward(values)`。負の得点でも最後まで分割する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RectangleMinimumCutReward.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(rectangle_minimum_cut_reward({{1,2},{3,4}})==5);
}
~~~
{% endraw %}

## 正当性

各矩形の最初の切れ目を全列挙する。切断後は二つの矩形が独立なので、それぞれの最適報酬を足して最大を選ぶ。部分矩形の最小値は一辺の一層を剥がす二項漸化式で得られる。

## 計算量・制約

時間 $O(H^2W^2(H+W))$、空間 $O(H^2W^2)$。各辺40以下。
