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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CornerlessBalancedBlade.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerlessBalancedBlade.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CornerlessBalancedBlade.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CornerlessBalancedBlade.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerlessBalancedBlade.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::optional<std::pair<int, Cell>> cornerless_balanced_blade(const\
    \ Matrix &a) {\n  auto [h, w] = detail::shape(a);\n  if (h > 1000 || w > 1000)\
    \ {\n    throw std::length_error(\"blade dimensions\");\n  }\n  using V = std::array<std::int64_t,\
    \ 3>;\n  int W = w + 1;\n  std::vector<V> p((h + 1) * W);\n  for (int r = 0; r\
    \ < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      std::int64_t m = a[r][c];\n\
    \      if (m < 0 || m > 1000000) {\n        throw std::invalid_argument(\"mass\"\
    );\n      }\n      V z{m, m * r, m * c};\n      for (int k = 0; k < 3; ++k) {\n\
    \        p[(r + 1) * W + c + 1][k] =\n            z[k] + p[r * W + c + 1][k] +\
    \ p[(r + 1) * W + c][k] - p[r * W + c][k];\n      }\n    }\n  }\n  for (int n\
    \ = std::min(h, w); n >= 3; --n) {\n    for (int r = 0; r <= h - n; ++r) {\n \
    \     for (int c = 0; c <= w - n; ++c) {\n        V z{};\n        for (int k =\
    \ 0; k < 3; ++k) {\n          z[k] = p[(r + n) * W + c + n][k] - p[r * W + c +\
    \ n][k] - p[(r + n) * W + c][k] +\n                 p[r * W + c][k];\n       \
    \ }\n        for (int y : {r, r + n - 1}) {\n          for (int x : {c, c + n\
    \ - 1}) {\n            std::int64_t m = a[y][x];\n            z[0] -= m;\n   \
    \         z[1] -= m * y;\n            z[2] -= m * x;\n          }\n        }\n\
    \        if (2 * z[1] == (2 * r + n - 1) * z[0] && 2 * z[2] == (2 * c + n - 1)\
    \ * z[0]) {\n          return std::pair{n, Cell{r, c}};\n        }\n      }\n\
    \    }\n  }\n  return {};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CornerlessBalancedBlade.hpp
  requiredBy:
  - tests/sequence_grid2_29_samples.cpp
  - tests/sequence_grid2_29.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CornerlessBalancedBlade.hpp
layout: document
title: "\u56DB\u9685\u3092\u53D6\u308A\u9664\u3044\u3066\u91CD\u5FC3\u304C\u5E7E\u4F55\
  \u4E2D\u5FC3\u306B\u91CD\u306A\u308B\u6700\u5927\u6B63\u65B9\u5F62"
---

非負の質量の格子から辺長3以上の正方形を切り出し、四隅のセルを取り除く。残した質量の両軸の一次モーメントが幾何中心で0となる最大辺長と位置を求める。

## API

`cornerless_balanced_blade(weights)`。全セルに加わる一様な質量は中心対称なので省いてよい。質量0だけもモーメント条件を満たす。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CornerlessBalancedBlade.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=cornerless_balanced_blade({{0,1,0},{1,7,1},{0,1,0}}); assert(b && b->first==3);
}
~~~
{% endraw %}

## 正当性

質量と座標重み付き質量の3つの累積和で矩形の質量・一次モーメントを取得する。四隅の寄与を引き、2倍したモーメントを中心座標の2倍と質量の積に照合する。辺長降順の最初の成立例が最大。

## 計算量・制約

時間 $O(HW\min(H,W))$、空間 $O(HW)$。各辺1000以下、各質量0から $10^6$。
