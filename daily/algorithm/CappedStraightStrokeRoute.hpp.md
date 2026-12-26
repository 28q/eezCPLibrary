---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_08.cpp
    title: tests/sequence_grid2_08.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_08_samples.cpp
    title: tests/sequence_grid2_08_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CappedStraightStrokeRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedStraightStrokeRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CappedStraightStrokeRoute.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedStraightStrokeRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedStraightStrokeRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\nnamespace\
    \ eez::daily::board {\ninline std::optional<std::vector<Cell>> capped_straight_stroke_route(const\
    \ Bits &g, Cell s, Cell t,\n                                                 \
    \                    int k) {\n  auto [h, w] = detail::shape(g);\n  auto ok =\
    \ [&](Cell p) {\n    return p.r >= 0 && p.r < h && p.c >= 0 && p.c < w && g[p.r][p.c]\
    \ == '.';\n  };\n  if (!ok(s) || !ok(t) || k <= 0) {\n    throw std::invalid_argument(\"\
    endpoint or stroke\");\n  }\n  int n = h * w;\n  std::vector<int> left(n), right(n),\
    \ up(n), down(n), parent(n, -1);\n  std::vector<std::set<int>> rows(h), cols(w);\n\
    \  for (int i = 0; i < h; ++i) {\n    for (int j = 0; j < w; ++j) {\n      if\
    \ (g[i][j] == '#') {\n        continue;\n      }\n      if (g[i][j] != '.') {\n\
    \        throw std::invalid_argument(\"terrain\");\n      }\n      int v = i *\
    \ w + j;\n      left[v] = j && g[i][j - 1] == '.' ? left[v - 1] : j;\n      up[v]\
    \ = i && g[i - 1][j] == '.' ? up[v - w] : i;\n      rows[i].insert(j);\n     \
    \ cols[j].insert(i);\n    }\n  }\n  for (int i = h - 1; i >= 0; --i) {\n    for\
    \ (int j = w - 1; j >= 0; --j) {\n      if (g[i][j] == '.') {\n        int v =\
    \ i * w + j;\n        right[v] = j + 1 < w && g[i][j + 1] == '.' ? right[v + 1]\
    \ : j;\n        down[v] = i + 1 < h && g[i + 1][j] == '.' ? down[v + w] : i;\n\
    \      }\n    }\n  }\n  std::queue<int> q;\n  auto discover = [&](int r, int c,\
    \ int from) {\n    int v = r * w + c;\n    parent[v] = from;\n    q.push(v);\n\
    \    rows[r].erase(c);\n    cols[c].erase(r);\n  };\n  int from = s.r * w + s.c,\
    \ to = t.r * w + t.c;\n  discover(s.r, s.c, from);\n  while (parent[to] < 0 &&\
    \ !q.empty()) {\n    int v = q.front();\n    q.pop();\n    int i = v / w, j =\
    \ v % w;\n    auto row = rows[i].lower_bound(std::max(left[v], j - k)),\n    \
    \     col = cols[j].lower_bound(std::max(up[v], i - k));\n    while (row != rows[i].end()\
    \ && *row <= right[v] && std::int64_t(*row) <= std::int64_t(j) + k) {\n      int\
    \ c = *row++;\n      discover(i, c, v);\n    }\n    while (col != cols[j].end()\
    \ && *col <= down[v] && std::int64_t(*col) <= std::int64_t(i) + k) {\n      int\
    \ r = *col++;\n      discover(r, j, v);\n    }\n  }\n  if (parent[to] < 0) {\n\
    \    return std::nullopt;\n  }\n  std::vector<Cell> path;\n  for (int v = to;;\
    \ v = parent[v]) {\n    path.push_back({v / w, v % w});\n    if (v == from) {\n\
    \      break;\n    }\n  }\n  std::reverse(path.begin(), path.end());\n  return\
    \ path;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CappedStraightStrokeRoute.hpp
  requiredBy:
  - tests/sequence_grid2_08_samples.cpp
  - tests/sequence_grid2_08.cpp
  timestamp: '2026-12-27 02:46:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CappedStraightStrokeRoute.hpp
layout: document
title: "\u58C1\u3092\u8D8A\u3048\u305A\u4E00\u624B\u3067 K \u30DE\u30B9\u307E\u3067\
  \u76F4\u9032\u3059\u308B\u6700\u77ED\u7D4C\u8DEF"
---

壁付き長方形で、毎手一方向へ1〜Kセル移動し、途中で壁を越えることはできない。好きな位置で停止できるとき、始点から終点への最少手数と停止位置を求める。

## API

`capped_straight_stroke_route(g,start,goal,k)`。床は .、壁は #。Kは正。滑り切る必要はない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CappedStraightStrokeRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=capped_straight_stroke_route({"...."},{0,0},{0,3},2);
    assert(a&&a->size()==3);
}
~~~
{% endraw %}

## 正当性

BFSで現在地点と同じ壁区間・距離 K 以内の全未訪問セルを同じ層に追加する。行と列の両方の未訪問集合からその時点で消せば、後続の展開で長い区間を繰り返し走査せずに済む。

## 計算量・制約

$N=HW$ で時間 $O(N\log N)$、領域 $O(N)$。
