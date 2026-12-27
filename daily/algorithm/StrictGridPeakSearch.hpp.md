---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_27.cpp
    title: tests/sequence_grid2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_27_samples.cpp
    title: tests/sequence_grid2_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StrictGridPeakSearch.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictGridPeakSearch.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StrictGridPeakSearch.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictGridPeakSearch.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictGridPeakSearch.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<Cell> strict_grid_peak_search(const Matrix &a,\n   \
    \                                                bool check_precondition = false)\
    \ {\n  auto [h, w] = detail::shape(a);\n  if (!h || !w) {\n    return std::nullopt;\n\
    \  }\n  if (check_precondition) {\n    for (int r = 0; r < h; ++r) {\n      for\
    \ (int c = 0; c < w; ++c) {\n        if ((r && a[r][c] == a[r - 1][c]) || (c &&\
    \ a[r][c] == a[r][c - 1])) {\n          throw std::invalid_argument(\"equal neighbors\"\
    );\n        }\n      }\n    }\n  }\n  bool tran = w > h;\n  int n = tran ? w :\
    \ h, len = tran ? h : w;\n  auto value = [&](int i, int j) { return tran ? a[j][i]\
    \ : a[i][j]; };\n  int lo = 0, hi = n - 1;\n  while (lo <= hi) {\n    int i =\
    \ lo + (hi - lo) / 2, j = 0;\n    for (int s = 1; s < len; ++s) {\n      if (value(i,\
    \ s) > value(i, j)) {\n        j = s;\n      }\n    }\n    int v = value(i, j);\n\
    \    if (i && value(i - 1, j) > v) {\n      hi = i - 1;\n      continue;\n   \
    \ }\n    if (i + 1 < n && value(i + 1, j) > v) {\n      lo = i + 1;\n      continue;\n\
    \    }\n    Cell p = tran ? Cell{j, i} : Cell{i, j};\n    for (int d = 0; d <\
    \ 4; ++d) {\n      int r = p.r + detail::dr[d], c = p.c + detail::dc[d];\n   \
    \   if (r >= 0 && r < h && c >= 0 && c < w && a[r][c] >= v) {\n        throw std::invalid_argument(\"\
    not strict\");\n      }\n    }\n    return p;\n  }\n  throw std::invalid_argument(\"\
    failed peak precondition\");\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StrictGridPeakSearch.hpp
  requiredBy:
  - tests/sequence_grid2_27.cpp
  - tests/sequence_grid2_27_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StrictGridPeakSearch.hpp
layout: document
title: "\u96A3\u63A5\u5024\u304C\u7570\u306A\u308B\u76E4\u304B\u3089\u4E00\u3064\u306E\
  \u53B3\u5BC6\u30D4\u30FC\u30AF\u3092\u63A2\u3059"
---

辺で接する二セルの値が常に異なる整数盤から、盤内の全ての四近傍より厳密に大きいセルを一つ求める。盤外には値がない。

## API

`strict_grid_peak_search(board,check_precondition=false)`。高速版は隣接不等を前提とする。trueで全ての隣接対を先に検査。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StrictGridPeakSearch.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a{{1,4},{3,2}}; auto p=strict_grid_peak_search(a,true); assert(p && a[p->r][p->c]>=3);
}
~~~
{% endraw %}

## 正当性

長い軸の中央の短辺を走査して最大位置を選ぶ。隣のスライスにより大きい値があればそちらに進む。調べたスライスの最大値より大きい側を残すため、切り捨て境界を越えずに昇れるピークが残る。両側が低ければ選んだ位置がピーク。

## 計算量・制約

矩形形状検査を含め時間 $O(H+\min(H,W)\log(\max(H,W)+1))$、追加空間 $O(1)$。隣接の全検査を選ぶと $O(HW)$。
