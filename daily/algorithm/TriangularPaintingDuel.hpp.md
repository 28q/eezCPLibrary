---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_28.cpp
    title: tests/sequence_grid2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_28_samples.cpp
    title: tests/sequence_grid2_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TriangularPaintingDuel.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriangularPaintingDuel.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TriangularPaintingDuel.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TriangularPaintingDuel.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriangularPaintingDuel.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int triangular_painting_duel(int s, Cell a, Cell b, const std::vector<Cell>\
    \ &blocked) {\n  if (s < 2 || s > 6) {\n    throw std::invalid_argument(\"triangle\
    \ size\");\n  }\n  auto id = [&](Cell p) {\n    if (p.r < 0 || p.r >= s || p.c\
    \ < 0 || p.c > 2 * p.r) {\n      throw std::invalid_argument(\"triangle room\"\
    );\n    }\n    return p.r * p.r + p.c;\n  };\n  int x = id(a), y = id(b);\n  if\
    \ (x == y) {\n    throw std::invalid_argument(\"same start\");\n  }\n  using U\
    \ = std::uint64_t;\n  U used = (U{1} << x) | (U{1} << y);\n  for (Cell p : blocked)\
    \ {\n    U bit = U{1} << id(p);\n    if (used & bit) {\n      throw std::invalid_argument(\"\
    duplicate block\");\n    }\n    used |= bit;\n  }\n  std::vector<U> nb(s * s);\n\
    \  for (int r = 0; r < s; ++r) {\n    for (int c = 0; c <= 2 * r; ++c) {\n   \
    \   int i = r * r + c;\n      auto append = [&](int j) { nb[i] |= U{1} << j; };\n\
    \      if (c) {\n        append(i - 1);\n      }\n      if (c < 2 * r) {\n   \
    \     append(i + 1);\n      }\n      if ((c % 2) == 0) {\n        if (r + 1 <\
    \ s) {\n          append((r + 1) * (r + 1) + c + 1);\n        }\n      } else\
    \ {\n        append((r - 1) * (r - 1) + c - 1);\n      }\n    }\n  }\n  auto solve\
    \ = [&](auto &&self, int u, int v, U occ, bool passed) -> int {\n    U moves =\
    \ nb[u] & ~occ;\n    if (!moves) {\n      return passed ? 0 : -self(self, v, u,\
    \ occ, true);\n    }\n    int best = -100;\n    while (moves) {\n      int q =\
    \ std::countr_zero(moves);\n      moves &= moves - 1;\n      best = std::max(best,\
    \ 1 - self(self, v, q, occ | (U{1} << q), false));\n    }\n    return best;\n\
    \  };\n  return solve(solve, x, y, used, false);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TriangularPaintingDuel.hpp
  requiredBy:
  - tests/sequence_grid2_28.cpp
  - tests/sequence_grid2_28_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TriangularPaintingDuel.hpp
layout: document
title: "\u4E09\u89D2\u683C\u5B50\u4E0A\u306E\u672A\u8A2A\u554F\u96A3\u63A5\u30BB\u30EB\
  \u3092\u9078\u629E\u3059\u308B\u96F6\u548C\u30B2\u30FC\u30E0\u306E\u5F97\u70B9\u5DEE"
---

辺長 S の三角形を単位三角形の部屋に分けた盤、二人の開始部屋、閉鎖室に対し、交互に空いている隣室へ移動・着色する。動けなければパスし、両者が動けなくなるまでの最適な塗色数の差を求める。

## API

`triangular_painting_duel(side,a,b,blocked)`。行 r には 2r+1 個の部屋。2≤S≤6。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TriangularPaintingDuel.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(triangular_painting_duel(2,{0,0},{1,0},{})==2);
}
~~~
{% endraw %}

## 正当性

部屋集合は着手のたびに1つ増える。現手番で新しい部屋へ動けば1点を得て役割を交替するため、手の価値は1から次の手番の値を引いたもの。連続パスで終了する。合法手を全て比較する有限ゲーム木評価である。

## 計算量・制約

空いている部屋を $F$ として単純な上界は時間 $O(3^F)$、再帰空間 $O(F+1)$。盤の辺長は6以下。
