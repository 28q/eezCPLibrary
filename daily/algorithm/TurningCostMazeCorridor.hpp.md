---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_37.cpp
    title: tests/sequence_grid2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_37_samples.cpp
    title: tests/sequence_grid2_37_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TurningCostMazeCorridor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TurningCostMazeCorridor.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TurningCostMazeCorridor.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TurningCostMazeCorridor.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TurningCostMazeCorridor.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <functional>\n\
    namespace eez::daily::board {\nstruct TurningMazeCorridor {\n  std::int64_t cost;\n\
    \  Bits cells;\n};\ninline std::optional<TurningMazeCorridor>\nturning_cost_maze_corridor(const\
    \ std::vector<std::string> &a, Cell s, Cell t, int heading = 1,\n            \
    \               int turn = 1000, int step = 1) {\n  auto [h, w] = detail::shape(a);\n\
    \  for (auto &r : a) {\n    if (r.find_first_not_of(\".#\") != std::string::npos)\
    \ {\n      throw std::invalid_argument(\"maze glyph\");\n    }\n  }\n  auto ok\
    \ = [&](int y, int x) { return y >= 0 && x >= 0 && y < h && x < w && a[y][x] ==\
    \ '.'; };\n  if (!ok(s.r, s.c) || !ok(t.r, t.c) || heading < 0 || heading > 3\
    \ || turn < 1 || step < 1) {\n    throw std::invalid_argument(\"maze parameters\"\
    );\n  }\n  if (h * w > INT32_MAX / 4) {\n    throw std::length_error(\"maze states\"\
    );\n  }\n  using I = std::int64_t;\n  int n = h * w;\n  auto search = [&](bool\
    \ reverse) {\n    std::vector<I> d(4 * n, INT64_MAX);\n    using P = std::pair<I,\
    \ int>;\n    std::priority_queue<P, std::vector<P>, std::greater<P>> q;\n    auto\
    \ lower = [&](int i, I v) {\n      if (v < d[i]) {\n        d[i] = v;\n      \
    \  q.emplace(v, i);\n      }\n    };\n    if (reverse) {\n      for (int k = 0;\
    \ k < 4; ++k) {\n        lower((t.r * w + t.c) * 4 + k, 0);\n      }\n    } else\
    \ {\n      lower((s.r * w + s.c) * 4 + heading, 0);\n    }\n    while (!q.empty())\
    \ {\n      auto [cost, i] = q.top();\n      q.pop();\n      if (cost != d[i])\
    \ {\n        continue;\n      }\n      int u = i / 4, k = i % 4;\n      lower(u\
    \ * 4 + (k + 1) % 4, cost + turn);\n      lower(u * 4 + (k + 3) % 4, cost + turn);\n\
    \      int y = u / w + (reverse ? -1 : 1) * detail::dr[k],\n          x = u %\
    \ w + (reverse ? -1 : 1) * detail::dc[k];\n      if (ok(y, x)) {\n        lower((y\
    \ * w + x) * 4 + k, cost + step);\n      }\n    }\n    return d;\n  };\n  auto\
    \ f = search(false), g = search(true);\n  I best = g[(s.r * w + s.c) * 4 + heading];\n\
    \  if (best == INT64_MAX) {\n    return {};\n  }\n  TurningMazeCorridor z{best,\
    \ Bits(h, std::string(w, '0'))};\n  for (int i = 0; i < 4 * n; ++i) {\n    if\
    \ (f[i] <= best && g[i] == best - f[i]) {\n      z.cells[(i / 4) / w][(i / 4)\
    \ % w] = '1';\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TurningCostMazeCorridor.hpp
  requiredBy:
  - tests/sequence_grid2_37.cpp
  - tests/sequence_grid2_37_samples.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TurningCostMazeCorridor.hpp
layout: document
title: "\u56DE\u982D\u30FB\u524D\u9032\u306B\u5225\u30B3\u30B9\u30C8\u3092\u6301\u3064\
  \u8FF7\u8DEF\u306E\u5168\u6700\u9069\u7D4C\u8DEF\u306E\u901A\u904E\u57DF\u3092\u6C42\
  \u3081\u308B"
---

壁迷路で開始方向を指定し、左右90度回転または前方一歩という操作でゴールへ進む。費用最小値と、いずれかの最適経路が訪れるセルの集合を求める。

## API

`turning_cost_maze_corridor(board,s,t,heading=1,turn=1000,step=1)`。方向は上・右・下・左。費用は正のint。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TurningCostMazeCorridor.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=turning_cost_maze_corridor({"..",".."}, {0,0},{1,1}); assert(v && v->cost==1002 && v->cells[1]=="01");
}
~~~
{% endraw %}

## 正当性

位置・向き状態で始点からとゴール全向きへの逆辺上からそれぞれDijkstraを行う。二距離の和が最小総費用に等しい状態だけが、最適な前後の経路をつなげる状態である。正費用なので連結した道は最適経路となる。

## 計算量・制約

時間 $O(HW\log(HW+2))$、空間 $O(HW)$。
