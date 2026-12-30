---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_31.cpp
    title: tests/sequence_grid2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_31_samples.cpp
    title: tests/sequence_grid2_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiamondSymmetryPadding.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiamondSymmetryPadding.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DiamondSymmetryPadding.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DiamondSymmetryPadding.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiamondSymmetryPadding.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct DiamondPadding {\n  int added;\n  Cell center;\n};\ninline DiamondPadding\
    \ diamond_symmetry_padding(const Matrix &rows) {\n  int n = rows.size();\n  if\
    \ (n < 1 || n > 999 || !(n % 2)) {\n    throw std::invalid_argument(\"diamond\
    \ rows\");\n  }\n  int k = (n + 1) / 2, m = k - 1;\n  auto exists = [&](int y,\
    \ int x) {\n    return y >= 0 && x >= 0 && y < n && x < n && std::abs(y - m) +\
    \ std::abs(x - m) <= m &&\n           ((x + y - m) % 2 == 0);\n  };\n  Matrix\
    \ a(n, std::vector<int>(n));\n  for (int r = 0; r < n; ++r) {\n    int len = k\
    \ - std::abs(r - m), off = std::abs(r - m);\n    if (int(rows[r].size()) != len)\
    \ {\n      throw std::invalid_argument(\"row width\");\n    }\n    for (int j\
    \ = 0; j < len; ++j) {\n      a[r][off + 2 * j] = rows[r][j];\n    }\n  }\n  auto\
    \ choose = [&](bool vertical) {\n    int best = -1;\n    for (int v = 0; v < n;\
    \ ++v) {\n      if (best >= 0 && std::abs(v - m) >= std::abs(best - m)) {\n  \
    \      continue;\n      }\n      bool ok = true;\n      for (int r = 0; r < n\
    \ && ok; ++r) {\n        for (int c = std::abs(r - m); c < n - std::abs(r - m);\
    \ c += 2) {\n          int y = vertical ? r : 2 * v - r, x = vertical ? 2 * v\
    \ - c : c;\n          if (exists(y, x) && a[y][x] != a[r][c]) {\n            ok\
    \ = false;\n            break;\n          }\n        }\n      }\n      if (ok)\
    \ {\n        best = v;\n      }\n    }\n    return best;\n  };\n  Cell center{choose(false),\
    \ choose(true)};\n  int d = k + std::abs(center.r - m) + std::abs(center.c - m);\n\
    \  return {d * d - k * k, center};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DiamondSymmetryPadding.hpp
  requiredBy:
  - tests/sequence_grid2_31_samples.cpp
  - tests/sequence_grid2_31.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiamondSymmetryPadding.hpp
layout: document
title: "\u65E2\u5B58\u30E9\u30D9\u30EB\u914D\u7F6E\u3092\u4FDD\u5B58\u3059\u308B\u4E0A\
  \u4E0B\u30FB\u5DE6\u53F3\u5BFE\u79F0\u83F1\u5F62\u3078\u306E\u6700\u5C11\u30BB\u30EB\
  \u8FFD\u52A0"
---

段ごとのセル数が1,2,…,K,…,2,1の菱形と整数ラベルに対し、既存部分をそのまま含む上下・左右対称な菱形へ拡張するのに必要な追加セル数を最小化する。

## API

`diamond_symmetry_padding(rows)`。行は詰めたラベル列で渡す。返す中心は元の 2K−1 正方格子内の座標。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DiamondSymmetryPadding.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto d=diamond_symmetry_padding({{1},{1,2},{1}}); assert(d.added==5);
}
~~~
{% endraw %}

## 正当性

候補中心の水平軸・垂直軸に関して、反射先も入力内なら値が一致する必要がある。両軸を反射した対も、菱形のマンハッタン距離条件から二つの中間点の少なくとも一方が入力内にあるので、一軸検査で十分。中心をずらす距離の和が必要半径の増分。各軸について最短の整合するずれを独立に選ぶ。

## 計算量・制約

時間 $O(K^3)$、空間 $O(K^2)$。$1\le K\le500$。
