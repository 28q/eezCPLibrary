---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_19.cpp
    title: tests/sequence_grid2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_19_samples.cpp
    title: tests/sequence_grid2_19_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumZebraNeighbors.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumZebraNeighbors.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MaximumZebraNeighbors.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumZebraNeighbors.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumZebraNeighbors.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../graph/MaxFlow.hpp\"\
    \nnamespace eez::daily::board {\ninline std::pair<std::int64_t, Bits> maximum_zebra_neighbors(Bits\
    \ a) {\n  auto [h, w] = detail::shape(a);\n  int n = h * w;\n  if (n > std::numeric_limits<int>::max()\
    \ - 3) {\n    throw std::length_error(\"flow size\");\n  }\n  int src = n, dst\
    \ = n + 1;\n  eez::daily::MaxFlow f(n + 2);\n  std::int64_t edges = std::int64_t(h)\
    \ * std::max(0, w - 1) + std::int64_t(w) * std::max(0, h - 1);\n  for (int r =\
    \ 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      int i = r * w + c;\n\
    \      char x = a[r][c];\n      if (x != '?') {\n        if (x != 'W' && x !=\
    \ 'B') {\n          throw std::invalid_argument(\"color\");\n        }\n     \
    \   bool one = (x == 'B') ^ ((r + c) % 2);\n        if (one) {\n          f.add_edge(src,\
    \ i, edges + 1);\n        } else {\n          f.add_edge(i, dst, edges + 1);\n\
    \        }\n      }\n      if (r) {\n        f.add_edge(i - w, i, 1);\n      \
    \  f.add_edge(i, i - w, 1);\n      }\n      if (c) {\n        f.add_edge(i - 1,\
    \ i, 1);\n        f.add_edge(i, i - 1, 1);\n      }\n    }\n  }\n  auto score\
    \ = edges - f.flow(src, dst);\n  auto side = f.min_cut(src);\n  for (int r = 0;\
    \ r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      a[r][c] = (side[r *\
    \ w + c] ^ bool((r + c) % 2)) ? 'B' : 'W';\n    }\n  }\n  return {score, std::move(a)};\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/MaximumZebraNeighbors.hpp
  requiredBy:
  - tests/sequence_grid2_19_samples.cpp
  - tests/sequence_grid2_19.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MaximumZebraNeighbors.hpp
layout: document
title: "\u672A\u78BA\u5B9A\u30BB\u30EB\u3092\u5857\u308A\u96A3\u308A\u5408\u3046\u7570\
  \u8272\u5BFE\u3092\u6700\u5927\u306B\u3059\u308B"
---

白・黒・未確定の盤で、確定した色を保ったまま他のセルを二色に塗る。四近傍の異色対の最大数とその塗り分けを求める。

## API

`maximum_zebra_neighbors(board)` は `{score, board}`。B・W・? を受理し、完成盤はB・W。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MaximumZebraNeighbors.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto [n,b]=maximum_zebra_neighbors({"B?","??"}); assert(n==4 && b[0]=="BW");
}
~~~
{% endraw %}

## 正当性

市松模様を重ねて片側の色を反転すると、元の異色辺は同色辺になる。異色になった辺の最小数を二端子最小カットで求める。確定セルと端子は全隣接辺数より大きい容量で結ぶため最適解で分断されない。

## 計算量・制約

$S=HW$ に対して Dinic 法の一般保証は時間 $O(S^3)$、空間 $O(S)$。
