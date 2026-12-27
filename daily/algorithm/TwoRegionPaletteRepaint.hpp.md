---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_34.cpp
    title: tests/sequence_grid2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_34_samples.cpp
    title: tests/sequence_grid2_34_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRegionPaletteRepaint.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRegionPaletteRepaint.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoRegionPaletteRepaint.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoRegionPaletteRepaint.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoRegionPaletteRepaint.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct TwoRegionPalette {\n  int edits, inside, outside;\n};\ninline Bits\
    \ letter_y_stencil(int n) {\n  if (n < 1 || n % 2 == 0) {\n    throw std::invalid_argument(\"\
    odd size\");\n  }\n  if (std::int64_t(n) * n > INT32_MAX - 1) {\n    throw std::length_error(\"\
    stencil size\");\n  }\n  Bits b(n, std::string(n, '0'));\n  for (int r = 0; r\
    \ < n; ++r) {\n    if (r <= n / 2) {\n      b[r][r] = b[r][n - 1 - r] = '1';\n\
    \    } else {\n      b[r][n / 2] = '1';\n    }\n  }\n  return b;\n}\ninline TwoRegionPalette\
    \ two_region_palette_repaint(const Matrix &a, const Bits &mask) {\n  auto [h,\
    \ w] = detail::shape(a);\n  if (detail::bits(mask) != detail::Shape{h, w}) {\n\
    \    throw std::invalid_argument(\"mask size\");\n  }\n  int counts[2][3]{};\n\
    \  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if\
    \ (a[r][c] < 0 || a[r][c] > 2) {\n        throw std::invalid_argument(\"color\"\
    );\n      }\n      ++counts[mask[r][c] - '0'][a[r][c]];\n    }\n  }\n  TwoRegionPalette\
    \ v{INT32_MAX, 0, 1};\n  for (int i = 0; i < 3; ++i) {\n    for (int j = 0; j\
    \ < 3; ++j) {\n      if (i != j) {\n        int n = h * w - counts[1][i] - counts[0][j];\n\
    \        if (n < v.edits) {\n          v = {n, i, j};\n        }\n      }\n  \
    \  }\n  }\n  return v;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoRegionPaletteRepaint.hpp
  requiredBy:
  - tests/sequence_grid2_34.cpp
  - tests/sequence_grid2_34_samples.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoRegionPaletteRepaint.hpp
layout: document
title: "\u6307\u5B9A\u3057\u305F\u5F62\u3068\u80CC\u666F\u3092\u7570\u306A\u308B\u5358\
  \u8272\u306B\u3059\u308B\u6700\u5C11\u5909\u66F4\u3092\u6C42\u3081\u308B"
---

三色盤と形を示す0/1マスクに対し、形の内側を一色、外側を別の一色で統一する最少変更数を求める。奇数正方形のY字マスクを生成する関数も備える。

## API

`two_region_palette_repaint(a,mask)`、`letter_y_stencil(n)`。値は0,1,2。マスク内は1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoRegionPaletteRepaint.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{0,1,0},{1,0,1},{1,0,1}}; assert(two_region_palette_repaint(a,letter_y_stencil(3)).edits==0);
}
~~~
{% endraw %}

## 正当性

内側・外側ごとに元の各色の数を数える。異なる色の6組をすべて試すと、塗り替えないセル数は内側の内色と外側の外色の個数の和である。

## 計算量・制約

時間 $O(HW)$、集計だけなら補助空間 $O(1)$。Y字マスク作成は $O(N^2)$。
