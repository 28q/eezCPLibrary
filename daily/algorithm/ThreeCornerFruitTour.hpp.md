---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_14.cpp
    title: tests/sequence_grid2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_14_samples.cpp
    title: tests/sequence_grid2_14_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCornerFruitTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCornerFruitTour.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ThreeCornerFruitTour.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCornerFruitTour.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCornerFruitTour.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t three_corner_fruit_tour(const Matrix &a) {\n  auto [n,\
    \ w] = detail::shape(a);\n  if (!n || n != w) {\n    throw std::invalid_argument(\"\
    square\");\n  }\n  std::int64_t diag = 0;\n  for (int r = 0; r < n; ++r) {\n \
    \   diag += a[r][r];\n    for (auto x : a[r]) {\n      if (x < 0) {\n        throw\
    \ std::invalid_argument(\"negative fruit\");\n      }\n    }\n  }\n  auto half\
    \ = [&](bool transpose) {\n    std::vector<std::int64_t> prev(n, -1), next(n,\
    \ -1);\n    prev[n - 1] = n == 1 ? 0 : (transpose ? a[n - 1][0] : a[0][n - 1]);\n\
    \    for (int r = 1; r < n; ++r) {\n      std::fill(next.begin(), next.end(),\
    \ -1);\n      for (int c = r; c < n; ++c) {\n        auto best = prev[c];\n  \
    \      if (c > 0) {\n          best = std::max(best, prev[c - 1]);\n        }\n\
    \        if (c + 1 < n) {\n          best = std::max(best, prev[c + 1]);\n   \
    \     }\n        if (best >= 0) {\n          next[c] = best + (r == c ? 0 : transpose\
    \ ? a[c][r] : a[r][c]);\n        }\n      }\n      prev.swap(next);\n    }\n \
    \   return prev[n - 1];\n  };\n  return diag + half(false) + half(true);\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ThreeCornerFruitTour.hpp
  requiredBy:
  - tests/sequence_grid2_14_samples.cpp
  - tests/sequence_grid2_14.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeCornerFruitTour.hpp
layout: document
title: "\u4E09\u9685\u304B\u3089 N\u22121 \u6B69\u3067\u53F3\u4E0B\u3078\u9054\u3059\
  \u308B\u4E09\u5358\u8ABF\u8DEF\u306E\u548C\u96C6\u5408\u91CD\u307F\u6700\u5927\u5316"
---

非負得点の正方形で左上・右上・左下の3人がそれぞれ N−1 手で右下へ向かう。左上は右・下・右下、右上は次の行の隣接3列、左下は次の列の隣接3行へ進む。重複セルは一度だけ数える。

## API

`three_corner_fruit_tour(a)`。各辺が等しく1以上、値は非負。最終セルはどの経路にも含まれても一度だけ。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeCornerFruitTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(three_corner_fruit_tour({{1,2},{3,4}})==10);
}
~~~
{% endraw %}

## 正当性

N−1手で両座標を N−1 増やす左上の経路は主対角線に固定される。右上の人は終点到達のため行≤列、左下の人は列≤行の三角領域に限られる。対角の得点を別に一度だけ加えれば、残り2経路は独立に時刻と横ずれのDPで最大化できる。

## 計算量・制約

時間 $O(N^2)$、領域 $O(N)$。
