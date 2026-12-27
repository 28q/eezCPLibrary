---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_22.cpp
    title: tests/sequence_grid2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_22_samples.cpp
    title: tests/sequence_grid2_22_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SquaredNeighborLabelFill.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquaredNeighborLabelFill.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SquaredNeighborLabelFill.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SquaredNeighborLabelFill.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquaredNeighborLabelFill.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../graph/MaxFlow.hpp\"\
    \nnamespace eez::daily::board {\ninline std::pair<std::int64_t, Matrix> squared_neighbor_label_fill(Matrix\
    \ a, int k) {\n  auto [h, w] = detail::shape(a);\n  if (k < 1 || k > 32 || std::int64_t(h)\
    \ * w * k + 2 >= std::numeric_limits<int>::max()) {\n    throw std::invalid_argument(\"\
    size or labels\");\n  }\n  int S = h * w, l = k - 1, src = S * l, dst = src +\
    \ 1;\n  using L = std::int64_t;\n  L inf = 2 * L(S) * l * l + 1;\n  eez::daily::MaxFlow\
    \ f(dst + 1);\n  for (int i = 0; i < S; ++i) {\n    int r = i / w, c = i % w,\
    \ v = a[r][c];\n    if (v < 0 || v > k) {\n      throw std::invalid_argument(\"\
    label\");\n    }\n    for (int t = 0; t < l; ++t) {\n      int p = i * l + t;\n\
    \      if (t) {\n        f.add_edge(p, p - 1, inf);\n      }\n      if (v) {\n\
    \        if (v > t + 1) {\n          f.add_edge(src, p, inf);\n        } else\
    \ {\n          f.add_edge(p, dst, inf);\n        }\n      }\n      for (int j\
    \ : {c ? i - 1 : -1, r ? i - w : -1}) {\n        if (j >= 0) {\n          f.add_edge(p,\
    \ j * l + t, 1);\n          f.add_edge(j * l + t, p, 1);\n          for (int s\
    \ = 0; s < t; ++s) {\n            f.add_edge(p, j * l + s, 2);\n            f.add_edge(j\
    \ * l + t, i * l + s, 2);\n          }\n        }\n      }\n    }\n  }\n  L best\
    \ = f.flow(src, dst);\n  auto side = f.min_cut(src);\n  for (int i = 0; i < S;\
    \ ++i) {\n    int v = 1;\n    for (int t = 0; t < l; ++t) {\n      v += side[i\
    \ * l + t];\n    }\n    a[i / w][i % w] = v;\n  }\n  return {best, std::move(a)};\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/SquaredNeighborLabelFill.hpp
  requiredBy:
  - tests/sequence_grid2_22_samples.cpp
  - tests/sequence_grid2_22.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SquaredNeighborLabelFill.hpp
layout: document
title: "\u65E2\u77E5\u306E\u5024\u3092\u4FDD\u3061\u96A3\u63A5\u5DEE\u306E\u4E8C\u4E57\
  \u548C\u304C\u6700\u5C0F\u306E\u30E9\u30D9\u30EB\u76E4\u3092\u6C42\u3081\u308B"
---

正のラベルが部分的に指定された盤を1から K の整数で埋め、上下左右に隣り合うセルの差の二乗和を最小化する。

## API

`squared_neighbor_label_fill(partial,k)`。0は未指定、$1\le K\le32$。未指定を0のまま残せる設定でも、0を1に丸めると費用は増えない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquaredNeighborLabelFill.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [cost,b]=squared_neighbor_label_fill({{1,0,5}},5); assert(cost==8 && b[0][1]==3);
}
~~~
{% endraw %}

## 正当性

閾値ごとの「ラベルが t より大きい」変数を最小カットで決め、閾値間の含意を強制する。隣接ラベル差 d に対し、同じ閾値の相違が d 個、異なる閾値の片向き不一致が d(d−1)/2 個ある。前者の容量を1、後者を2とすればカット費用がちょうど二乗和になる。

## 計算量・制約

$S=HW$、頂点数 $V=O(SK)$、辺数 $E=O(SK^2)$。時間 $O(V^2 E)$、空間 $O(V+E)$（Dinic 法の一般保証）。
