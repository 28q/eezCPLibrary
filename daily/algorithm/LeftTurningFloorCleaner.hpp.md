---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_04.cpp
    title: tests/sequence_grid2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_04_samples.cpp
    title: tests/sequence_grid2_04_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LeftTurningFloorCleaner.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftTurningFloorCleaner.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LeftTurningFloorCleaner.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftTurningFloorCleaner.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftTurningFloorCleaner.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct FloorCleanerState {\n  Bits board;\n  int cleaned;\n  Cell position;\n\
    \  int direction;\n};\ninline FloorCleanerState left_turning_floor_cleaner(Bits\
    \ g, Cell p, int d) {\n  auto [h, w] = detail::shape(g);\n  auto inside = [&](int\
    \ i, int j) { return i >= 0 && i < h && j >= 0 && j < w; };\n  if (!inside(p.r,\
    \ p.c) || d < 0 || d >= 4 || g[p.r][p.c] == '#') {\n    throw std::invalid_argument(\"\
    start\");\n  }\n  for (auto &row : g) {\n    for (char ch : row) {\n      if (ch\
    \ != '.' && ch != '#') {\n        throw std::invalid_argument(\"floor\");\n  \
    \    }\n    }\n  }\n  int count = 0;\n  for (;;) {\n    if (g[p.r][p.c] == '.')\
    \ {\n      g[p.r][p.c] = 'o';\n      ++count;\n    }\n    bool moved = false;\n\
    \    for (int turn = 1; turn <= 4; ++turn) {\n      int dir = (d + 4 - turn) %\
    \ 4, r = p.r + detail::dr[dir], c = p.c + detail::dc[dir];\n      if (inside(r,\
    \ c) && g[r][c] == '.') {\n        d = dir;\n        p = {r, c};\n        moved\
    \ = true;\n        break;\n      }\n    }\n    if (moved) {\n      continue;\n\
    \    }\n    int r = p.r - detail::dr[d], c = p.c - detail::dc[d];\n    if (!inside(r,\
    \ c) || g[r][c] == '#') {\n      break;\n    }\n    p = {r, c};\n  }\n  return\
    \ {std::move(g), count, p, d};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LeftTurningFloorCleaner.hpp
  requiredBy:
  - tests/sequence_grid2_04.cpp
  - tests/sequence_grid2_04_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LeftTurningFloorCleaner.hpp
layout: document
title: "\u5DE6\u65CB\u56DE\u30FB\u5F8C\u9000\u3059\u308B\u6383\u9664\u6A5F\u306E\u505C\
  \u6B62\u72B6\u614B\u3092\u6C42\u3081\u308B"
---

壁付き格子に掃除機がある。現在の床を掃除し、隣に未清掃床があれば左へ回りながら最初に向いた未清掃床へ進む。無ければ向きを変えず後退し、後ろが壁なら停止する。最終状態を求める。

## API

`left_turning_floor_cleaner(g,start,d)`。`#` は壁、`.` は未清掃。向きは0,1,2,3が上,右,下,左。盤外も壁。清掃後は `o`。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LeftTurningFloorCleaner.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=left_turning_floor_cleaner({"..."},{0,0},0);
    assert(p.cleaned==3);
}
~~~
{% endraw %}

## 正当性

未清掃隣接床がある場合、その場の向きから最大4回左に回れば最初に優先される床が定まる。無い場合の後退は必ず同じ向きで続き、一度の連続後退は盤外に向かうので有限。

## 計算量・制約

セル数 $N=HW$ とすると時間 $O(N\max(H,W))$、結果の盤以外の追加領域 $O(1)$。
