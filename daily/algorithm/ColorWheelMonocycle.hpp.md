---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_40.cpp
    title: tests/sequence_grid2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_40_samples.cpp
    title: tests/sequence_grid2_40_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ColorWheelMonocycle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorWheelMonocycle.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ColorWheelMonocycle.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ColorWheelMonocycle.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColorWheelMonocycle.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<int> color_wheel_monocycle(const Bits &g, Cell s, Cell\
    \ t, int colors = 5,\n                                                int dir\
    \ = 0, int initial = 0, int goal = 0) {\n  auto [h, w] = detail::shape(g);\n \
    \ if (colors < 1 || dir < 0 || dir > 3 || initial < 0 || goal < 0 || initial >=\
    \ colors ||\n      goal >= colors) {\n    throw std::invalid_argument(\"wheel\"\
    );\n  }\n  for (Cell p : {s, t}) {\n    if (p.r < 0 || p.r >= h || p.c < 0 ||\
    \ p.c >= w || g[p.r][p.c] == '#') {\n      throw std::invalid_argument(\"endpoint\"\
    );\n    }\n  }\n  if (std::int64_t(h) * w * 4 > std::numeric_limits<int>::max()\
    \ / colors) {\n    throw std::length_error(\"state space\");\n  }\n  auto key\
    \ = [&](int p, int d, int k) { return (p * 4 + d) * colors + k; };\n  int start\
    \ = key(s.r * w + s.c, dir, initial);\n  std::vector<int> dist(h * w * 4 * colors,\
    \ -1), q{start};\n  dist[start] = 0;\n  for (std::size_t j = 0; j < q.size();\
    \ ++j) {\n    int x = q[j], d = x / colors % 4, p = x / colors / 4, k = x % colors;\n\
    \    if (p == t.r * w + t.c && k == goal) {\n      return dist[x];\n    }\n  \
    \  auto go = [&](int a) {\n      if (dist[a] < 0) {\n        dist[a] = dist[x]\
    \ + 1;\n        q.push_back(a);\n      }\n    };\n    go(key(p, (d + 1) % 4, k));\n\
    \    go(key(p, (d + 3) % 4, k));\n    int nr = p / w + detail::dr[d], nc = p %\
    \ w + detail::dc[d];\n    if (nr >= 0 && nr < h && nc >= 0 && nc < w && g[nr][nc]\
    \ != '#') {\n      go(key(nr * w + nc, d, (k + 1) % colors));\n    }\n  }\n  return\
    \ {};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ColorWheelMonocycle.hpp
  requiredBy:
  - tests/sequence_grid2_40.cpp
  - tests/sequence_grid2_40_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ColorWheelMonocycle.hpp
layout: document
title: "\u524D\u9032\u3054\u3068\u306B\u63A5\u5730\u8272\u304C\u5909\u308F\u308B\u4E00\
  \u8F2A\u8ECA\u3092\u6307\u5B9A\u8272\u3067\u30B4\u30FC\u30EB\u3055\u305B\u308B"
---

壁付き格子で一輪車の向きと車輪の接地色を与える。左右へその場で90度回転するか前進し、前進だけが色を循環させる。終点へ要求色で着く最短時間を求める。

## API

`color_wheel_monocycle(grid,s,t,colors=5,direction=0,initial=0,goal=0)`。向き0,1,2,3は北東南西。#を壁とする。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColorWheelMonocycle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("..."); assert(color_wheel_monocycle(b,{0,0},{0,2},2,1)==2);
}
~~~
{% endraw %}

## 正当性

セル、向き、色が一致すれば以後に可能な行動は同一。回転二通りと前進一通りを単位辺としてBFSすれば最初の目標状態が最短。

## 計算量・制約

$C$ 色なら時間・空間 $O(HWC)$。
