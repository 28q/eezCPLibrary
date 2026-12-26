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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleTokenAssignments.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleTokenAssignments.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RectangleTokenAssignments.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangleTokenAssignments.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangleTokenAssignments.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include \"../graph/MaxFlow.hpp\"\nnamespace eez::daily::board {\ninline std::vector<std::optional<Cell>>\n\
    rectangle_token_assignments(int h, int w, const std::vector<std::array<int, 4>>\
    \ &rect) {\n  if (h < 0 || w < 0 ||\n      rect.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ / 2) ||\n      std::int64_t(h) + w + 2 * std::int64_t(rect.size()) + 2 >= std::numeric_limits<int>::max())\
    \ {\n    throw std::invalid_argument(\"dimensions\");\n  }\n  int K = rect.size(),\
    \ base = h + w, src = base + 2 * K, dst = src + 1;\n  eez::daily::MaxFlow f(dst\
    \ + 1);\n  for (int i = 0; i < h; ++i) {\n    f.add_edge(src, i, 1);\n  }\n  for\
    \ (int i = 0; i < w; ++i) {\n    f.add_edge(h + i, dst, 1);\n  }\n  struct Ref\
    \ {\n    int pos;\n    std::size_t edge;\n  };\n  std::vector<std::vector<Ref>>\
    \ rows(K), cols(K);\n  for (int j = 0; j < K; ++j) {\n    auto [t, l, b, r] =\
    \ rect[j];\n    if (t < 0 || t > b || b > h || l < 0 || l > r || r > w) {\n  \
    \    throw std::invalid_argument(\"rectangle\");\n    }\n    int in = base + 2\
    \ * j;\n    f.add_edge(in, in + 1, 1);\n    for (int i = t; i < b; ++i) {\n  \
    \    rows[j].push_back({i, f.add_edge(i, in, 1)});\n    }\n    for (int c = l;\
    \ c < r; ++c) {\n      cols[j].push_back({c, f.add_edge(in + 1, h + c, 1)});\n\
    \    }\n  }\n  f.flow(src, dst);\n  std::vector<std::optional<Cell>> a(K);\n \
    \ for (int j = 0; j < K; ++j) {\n    int r = -1, c = -1;\n    for (auto e : rows[j])\
    \ {\n      if (f.edge(e.edge).flow) {\n        r = e.pos;\n      }\n    }\n  \
    \  for (auto e : cols[j]) {\n      if (f.edge(e.edge).flow) {\n        c = e.pos;\n\
    \      }\n    }\n    if (r >= 0 && c >= 0) {\n      a[j] = Cell{r, c};\n    }\n\
    \  }\n  return a;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/graph/MaxFlow.hpp
  isVerificationFile: false
  path: daily/algorithm/RectangleTokenAssignments.hpp
  requiredBy:
  - tests/sequence_grid2_19.cpp
  - tests/sequence_grid2_19_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RectangleTokenAssignments.hpp
layout: document
title: "\u9577\u65B9\u5F62\u5236\u7D04\u3064\u304D\u306E\u99D2\u3092\u5225\u3005\u306E\
  \u884C\u30FB\u5217\u306B\u3067\u304D\u308B\u3060\u3051\u7F6E\u304F"
---

駒ごとに置ける行列の長方形が指定される。各行・各列に高々一駒、各駒も一度だけという条件で最大個数を置き、割当を求める。

## API

`rectangle_token_assignments(h,w,rects)`。各長方形は `{top,left,bottom,right}`（下・右を含まない）。空の長方形にも対応。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RectangleTokenAssignments.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=rectangle_token_assignments(2,2,{{0,0,2,1},{0,1,2,2}}); assert(v[0] && v[1] && v[0]->r!=v[1]->r);
}
~~~
{% endraw %}

## 正当性

行→駒の入口→駒の出口→列に流す。各行、入口出口間、各列の容量を1にすることで全ての競合を表す。整数最大流の各単位は対応する実際のセルに駒を置く操作と一対一である。

## 計算量・制約

駒数 $K$、頂点数 $V=O(H+W+K)$、辺数 $E=O(H+W+K+\sum_i(h_i+w_i))$、配置数 $F$ として時間 $O(V+(F+1)E)$、空間 $O(V+E)$。
