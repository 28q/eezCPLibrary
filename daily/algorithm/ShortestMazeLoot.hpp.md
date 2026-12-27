---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_30.cpp
    title: tests/sequence_grid2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_30_samples.cpp
    title: tests/sequence_grid2_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ShortestMazeLoot.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShortestMazeLoot.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ShortestMazeLoot.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ShortestMazeLoot.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ShortestMazeLoot.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct MazeLootPath {\n  int steps;\n  std::int64_t reward;\n  std::vector<Cell>\
    \ path;\n};\ninline std::optional<MazeLootPath> shortest_maze_loot(const Matrix\
    \ &a, Cell start, Cell goal) {\n  auto [h, w] = detail::shape(a);\n  auto id =\
    \ [&](Cell p) {\n    if (p.r < 0 || p.c < 0 || p.r >= h || p.c >= w) {\n     \
    \ throw std::invalid_argument(\"point\");\n    }\n    return p.r * w + p.c;\n\
    \  };\n  int s = id(start), g = id(goal);\n  for (auto &row : a) {\n    for (int\
    \ x : row) {\n      if (x < -1) {\n        throw std::invalid_argument(\"reward\"\
    );\n      }\n    }\n  }\n  if (a[start.r][start.c] < 0 || a[goal.r][goal.c] <\
    \ 0) {\n    return {};\n  }\n  std::vector<int> dist(h * w, -1), prev(h * w, -1),\
    \ order{s};\n  std::vector<std::int64_t> best(h * w, -1);\n  dist[s] = 0;\n  best[s]\
    \ = a[start.r][start.c];\n  for (std::size_t t = 0; t < order.size(); ++t) {\n\
    \    int i = order[t], r = i / w, c = i % w;\n    for (int d = 0; d < 4; ++d)\
    \ {\n      int y = r + detail::dr[d], x = c + detail::dc[d];\n      if (y < 0\
    \ || x < 0 || y >= h || x >= w || a[y][x] < 0) {\n        continue;\n      }\n\
    \      int j = y * w + x;\n      if (dist[j] < 0) {\n        dist[j] = dist[i]\
    \ + 1;\n        order.push_back(j);\n      }\n      if (dist[j] == dist[i] + 1\
    \ && best[j] < best[i] + a[y][x]) {\n        best[j] = best[i] + a[y][x];\n  \
    \      prev[j] = i;\n      }\n    }\n  }\n  if (dist[g] < 0) {\n    return {};\n\
    \  }\n  MazeLootPath p{dist[g], best[g], {}};\n  for (int i = g; i != -1; i =\
    \ prev[i]) {\n    p.path.push_back({i / w, i % w});\n  }\n  std::reverse(p.path.begin(),\
    \ p.path.end());\n  return p;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ShortestMazeLoot.hpp
  requiredBy:
  - tests/sequence_grid2_30.cpp
  - tests/sequence_grid2_30_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ShortestMazeLoot.hpp
layout: document
title: "\u51FA\u53E3\u307E\u3067\u306E\u6700\u5C0F\u6B69\u6570\u3092\u4FDD\u3063\u305F\
  \u307E\u307E\u62FE\u3048\u308B\u5831\u916C\u3092\u6700\u5927\u5316\u3059\u308B"
---

障害物と非負報酬の迷路、入口と出口に対し、上下左右に移動する最小歩数と、それを満たす経路中の報酬和の最大値を求める。

## API

`shortest_maze_loot(matrix,start,goal)`。−1は壁。入口・出口の報酬を含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ShortestMazeLoot.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=shortest_maze_loot({{1,4},{2,1}},{0,0},{1,1}); assert(p && p->steps==2 && p->reward==6);
}
~~~
{% endraw %}

## 正当性

BFSで距離層を順に確定する。最短路の各辺では距離が1だけ増すため、次層への辺ごとに報酬和の最大値と親を更新する。最短路で同じマスを再訪しないことから各報酬は一度だけ加わる。

## 計算量・制約

時間・空間ともに $O(HW)$。
