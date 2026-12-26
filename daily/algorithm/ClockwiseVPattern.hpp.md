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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ClockwiseVPattern.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClockwiseVPattern.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ClockwiseVPattern.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ClockwiseVPattern.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClockwiseVPattern.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline int clockwise_v_pattern(const Matrix &a)\
    \ {\n  auto [h, w] = detail::shape(a);\n  for (auto const &row : a) {\n    for\
    \ (int x : row) {\n      if (x < 0 || x > 2) {\n        throw std::invalid_argument(\"\
    cell\");\n      }\n    }\n  }\n  int n = h * w;\n  constexpr int dr[] = {1, 1,\
    \ -1, -1}, dc[] = {1, -1, -1, 1};\n  std::array<std::vector<int>, 4> direct;\n\
    \  for (auto &v : direct) {\n    v.assign(n, 1);\n  }\n  std::vector<int> bent(n,\
    \ 1);\n  int best = 0;\n  auto step = [&](int r, int c, int d) {\n    int y =\
    \ r + dr[d], x = c + dc[d];\n    if (y < 0 || y >= h || x < 0 || x >= w || a[y][x]\
    \ != (a[r][c] == 2 ? 0 : 2)) {\n      return -1;\n    }\n    return y * w + x;\n\
    \  };\n  for (int mode = 0; mode < 2; ++mode) {\n    for (int d = 0; d < 4; ++d)\
    \ {\n      for (int t = 0; t < h; ++t) {\n        int r = dr[d] > 0 ? h - 1 -\
    \ t : t;\n        for (int c = 0; c < w; ++c) {\n          int v = r * w + c,\
    \ j = step(r, c, d);\n          if (!mode) {\n            direct[d][v] = 1 + (j\
    \ >= 0 ? direct[d][j] : 0);\n          } else {\n            int e = (d + 1) %\
    \ 4, jj = step(r, c, e);\n            bent[v] = 1 + std::max(j >= 0 ? bent[j]\
    \ : 0, jj >= 0 ? direct[e][jj] : 0);\n            if (a[r][c] == 1) {\n      \
    \        best = std::max(best, bent[v]);\n            }\n          }\n       \
    \ }\n      }\n    }\n  }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ClockwiseVPattern.hpp
  requiredBy:
  - tests/sequence_grid2_14_samples.cpp
  - tests/sequence_grid2_14.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ClockwiseVPattern.hpp
layout: document
title: "1,2,0,2,\u2026\u3092\u4FDD\u3064\u5BFE\u89D2\u7D4C\u8DEF\u3092\u6642\u8A08\
  \u56DE\u308A\u306B\u4E00\u5EA6\u3060\u3051\u66F2\u3052\u308B"
---

0,1,2の盤面で、1から開始し 2,0,2,0,… と値を読んで斜め4方向のいずれかに進む。途中で時計回りに90度を高々一度曲がれるときの最大セル数を求める。

## API

`clockwise_v_pattern(a)`。時計回りは右下→左下→左上→右上→右下。開始セルだけの長さは1。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ClockwiseVPattern.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(clockwise_v_pattern({{1,0,0},{0,2,0},{0,0,0}})==3);
}
~~~
{% endraw %}

## 正当性

方向ごとに、曲がらない後続長と、まだ曲がれる後続長を求める。次セル値が規定の次の値と等しい場合だけ遷移する。直進なら同方向の次セルへ、今曲がるなら時計回り方向の直線表へ移る。各方向の次セルを先に処理すれば閉路はない。

## 計算量・制約

時間・領域 $O(HW)$。
