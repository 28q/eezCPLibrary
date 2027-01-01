---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_05.cpp
    title: tests/sequence_grid2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_05_samples.cpp
    title: tests/sequence_grid2_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DragonCurveUnitSquares.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DragonCurveUnitSquares.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DragonCurveUnitSquares.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DragonCurveUnitSquares.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DragonCurveUnitSquares.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\nnamespace\
    \ eez::daily::board {\nstruct DragonStroke {\n  Cell start;\n  int direction,\
    \ generation;\n};\ninline std::size_t dragon_curve_unit_squares(const std::vector<DragonStroke>\
    \ &curves) {\n  using Pt = std::pair<std::int64_t, std::int64_t>;\n  std::set<Pt>\
    \ marked;\n  constexpr int dr[] = {0, -1, 0, 1}, dc[] = {1, 0, -1, 0};\n  for\
    \ (auto [s, d, g] : curves) {\n    if (d < 0 || d >= 4 || g < 0 || g > 20) {\n\
    \      throw std::invalid_argument(\"directions or generation\");\n    }\n   \
    \ std::vector<int> steps{d};\n    steps.reserve(std::size_t(1) << g);\n    for\
    \ (int i = 0; i < g; ++i) {\n      for (int k = static_cast<int>(steps.size())\
    \ - 1; k >= 0; --k) {\n        steps.push_back((steps[k] + 1) % 4);\n      }\n\
    \    }\n    auto [r, c] = Pt{s.r, s.c};\n    marked.insert({r, c});\n    for (int\
    \ v : steps) {\n      r += dr[v];\n      c += dc[v];\n      marked.insert({r,\
    \ c});\n    }\n  }\n  std::size_t result = 0;\n  for (auto [r, c] : marked) {\n\
    \    if (marked.contains({r + 1, c}) && marked.contains({r, c + 1}) &&\n     \
    \   marked.contains({r + 1, c + 1})) {\n      ++result;\n    }\n  }\n  return\
    \ result;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DragonCurveUnitSquares.hpp
  requiredBy:
  - tests/sequence_grid2_05_samples.cpp
  - tests/sequence_grid2_05.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DragonCurveUnitSquares.hpp
layout: document
title: "\u30C9\u30E9\u30B4\u30F3\u66F2\u7DDA\u306E\u9802\u70B9\u3067\u56F2\u307E\u308C\
  \u308B\u5358\u4F4D\u6B63\u65B9\u5F62\u3092\u6570\u3048\u308B"
---

指定された位置と向きから長さ1の線分を描く。一世代ごとに直前の折れ線をその終点まわりに時計回り90度回転してつなぎ足す。すべての曲線で印の付いた格子点のうち、四隅すべてに印のある単位正方形の個数を求める。

## API

`dragon_curve_unit_squares(curves)`。開始格子点は (row,column)、向きは0,1,2,3が右,上,左,下。最大20世代。盤面を暗黙に制限しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DragonCurveUnitSquares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(dragon_curve_unit_squares({{{0,0},0,2}})==1);
}
~~~
{% endraw %}

## 正当性

終点で既存の折れ線を逆にたどった経路を回転する。反転で方向が2進み、時計回転で1戻るので、追加する方向列は直前の列を逆順にして各方向に1を足す。すべての印を集め、左上隅ごとに3点を確認すれば重複しない。

## 計算量・制約

$L=\sum_i2^{g_i}$、印の総数を $V$ として時間 $O(L\log V)$（曲線0本なら即座に0）、領域 $O(V+\max_i 2^{g_i})$。
