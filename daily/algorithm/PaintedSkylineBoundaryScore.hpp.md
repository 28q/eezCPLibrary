---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_33.cpp
    title: tests/sequence_grid2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_33_samples.cpp
    title: tests/sequence_grid2_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PaintedSkylineBoundaryScore.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PaintedSkylineBoundaryScore.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/PaintedSkylineBoundaryScore.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/PaintedSkylineBoundaryScore.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PaintedSkylineBoundaryScore.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t painted_skyline_boundary_score(const Matrix &a) {\n \
    \ auto [h, w] = detail::shape(a);\n  if (h > 200 || w > 200) {\n    throw std::length_error(\"\
    skyline\");\n  }\n  if (!h || !w) {\n    return 0;\n  }\n  using I = std::int64_t;\n\
    \  I neg = INT64_MIN / 2;\n  int m = h + 1;\n  std::vector<I> dp(m * m, neg),\
    \ next(m * m), pre(m), suf(m + 1), p(m);\n  for (int y = 0; y < m; ++y) {\n  \
    \  dp[y] = 0;\n  }\n  for (int c = 0; c < w; ++c) {\n    for (int r = 0; r < h;\
    \ ++r) {\n      p[r + 1] = p[r] + a[r][c];\n    }\n    for (int y = 0; y < m;\
    \ ++y) {\n      for (int x = 0; x < m; ++x) {\n        pre[x] = std::max(x ? pre[x\
    \ - 1] : neg, dp[x * m + y]);\n      }\n      suf[m] = neg;\n      for (int x\
    \ = h; x >= 0; --x) {\n        suf[x] = std::max(suf[x + 1], dp[x * m + y] + p[std::max(x,\
    \ y)]);\n      }\n      for (int z = 0; z < m; ++z) {\n        next[y * m + z]\
    \ = std::max(pre[z] + p[std::max(y, z)], suf[z + 1]) - p[y];\n      }\n    }\n\
    \    dp.swap(next);\n  }\n  I best = 0;\n  for (int y = 0; y < m; ++y) {\n   \
    \ best = std::max(best, dp[y * m]);\n  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/PaintedSkylineBoundaryScore.hpp
  requiredBy:
  - tests/sequence_grid2_33_samples.cpp
  - tests/sequence_grid2_33.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PaintedSkylineBoundaryScore.hpp
layout: document
title: "\u5404\u5217\u306E\u4E0A\u7AEF\u304B\u3089\u9ED2\u304F\u5857\u308A\u3001\u9ED2\
  \u306E\u6A2A\u96A3\u306B\u3042\u308B\u767D\u30DE\u30B9\u306E\u5F97\u70B9\u3092\u6700\
  \u5927\u5316\u3059\u308B"
---

列ごとに上から連続する任意の個数のセルを黒にする。左右の少なくとも一方に黒がある白セルの重みを一度ずつ合計するときの最大得点を求める。

## API

`painted_skyline_boundary_score(weights)`。空の列・全黒の列も選べる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/PaintedSkylineBoundaryScore.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(painted_skyline_boundary_score({{5,8}})==8);
}
~~~
{% endraw %}

## 正当性

左隣の高さ x、中央 y、右隣 z なら中央の得点は列累積和 P(max(x,y,z))−P(y)。直前2高さのDPから次へ移す際、x≤z では x に依らない増分、x>z では z に依らない増分である。x の前方/後方最大で各遷移を定数時間にする。

## 計算量・制約

時間 $O(WH^2)$、空間 $O(H^2)$。H,W は200以下。
