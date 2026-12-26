---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_09.cpp
    title: tests/sequence_grid2_09.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_09_samples.cpp
    title: tests/sequence_grid2_09_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SkiWaypointThreshold.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkiWaypointThreshold.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SkiWaypointThreshold.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SkiWaypointThreshold.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SkiWaypointThreshold.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <tuple>\n\
    namespace eez::daily::board {\ninline std::int64_t ski_waypoint_threshold(const\
    \ Matrix &a, const std::vector<Cell> &points) {\n  auto [h, w] = detail::shape(a);\n\
    \  int n = h * w;\n  std::vector<int> count(n), parent(n, -1);\n  int target =\
    \ 0;\n  for (auto [r, c] : points) {\n    if (r < 0 || r >= h || c < 0 || c >=\
    \ w) {\n      throw std::invalid_argument(\"waypoint\");\n    }\n    int v = r\
    \ * w + c;\n    if (!count[v]) {\n      count[v] = 1;\n      ++target;\n    }\n\
    \  }\n  if (target <= 1) {\n    return 0;\n  }\n  using E = std::tuple<std::int64_t,\
    \ int, int>;\n  std::vector<E> edges;\n  for (int i = 0; i < h; ++i) {\n    for\
    \ (int j = 0; j < w; ++j) {\n      int v = i * w + j;\n      for (int d : {1,\
    \ 2}) {\n        int r = i + detail::dr[d], c = j + detail::dc[d];\n        if\
    \ (r < h && c < w) {\n          edges.push_back({std::abs(std::int64_t(a[i][j])\
    \ - a[r][c]), v, r * w + c});\n        }\n      }\n    }\n  }\n  std::sort(edges.begin(),\
    \ edges.end());\n  auto root = [&](int v) {\n    while (parent[v] >= 0) {\n  \
    \    if (parent[parent[v]] >= 0) {\n        parent[v] = parent[parent[v]];\n \
    \     }\n      v = parent[v];\n    }\n    return v;\n  };\n  for (auto [delta,\
    \ s, t] : edges) {\n    int x = root(s), y = root(t);\n    if (x == y) {\n   \
    \   continue;\n    }\n    if (parent[x] > parent[y]) {\n      std::swap(x, y);\n\
    \    }\n    parent[x] += parent[y];\n    parent[y] = x;\n    count[x] += count[y];\n\
    \    if (count[x] == target) {\n      return delta;\n    }\n  }\n  throw std::logic_error(\"\
    rectangular lattice must connect\");\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SkiWaypointThreshold.hpp
  requiredBy:
  - tests/sequence_grid2_09.cpp
  - tests/sequence_grid2_09_samples.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SkiWaypointThreshold.hpp
layout: document
title: "\u5168\u30A6\u30A7\u30A4\u30DD\u30A4\u30F3\u30C8\u3092\u5F80\u6765\u3067\u304D\
  \u308B\u6700\u5C0F\u306E\u9AD8\u4F4E\u5DEE\u5236\u9650"
---

標高盤と複数の必須地点に対し、高低差が D 以下の隣接セルだけを移動してすべての必須地点を往来できるような最小 D を求める。

## API

`ski_waypoint_threshold(a,points)`。必須地点は重複可。異なる地点が1個以下なら0。標高に負も許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SkiWaypointThreshold.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(ski_waypoint_threshold({{1,7,3}},{{0,0},{0,2}})==6);
}
~~~
{% endraw %}

## 正当性

各辺の重みを両端の絶対標高差とする。重みの昇順に辺を追加し、成分内の必須地点数を管理すると、初めて総数がそろった時の重みが最小の許容値になる。標高自体が低い順ではない点に注意する。

## 計算量・制約

$N=HW$、指定数 $P$ として時間 $O(N\log N+P)$、領域 $O(N)$。
