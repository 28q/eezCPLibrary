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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RecedingCavePaddling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecedingCavePaddling.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RecedingCavePaddling.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RecedingCavePaddling.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecedingCavePaddling.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::int64_t> receding_cave_paddling(int initial, const\
    \ Matrix &ceil,\n                                                          const\
    \ Matrix &floor) {\n  auto s = detail::shape(ceil);\n  if (detail::shape(floor)\
    \ != s || !s.h || !s.w || initial < 0) {\n    throw std::invalid_argument(\"cave\"\
    );\n  }\n  auto [h, w] = s;\n  using I = std::int64_t;\n  for (int i = 0; i <\
    \ h * w; ++i) {\n    if (floor[i / w][i % w] < 0 || ceil[i / w][i % w] < floor[i\
    \ / w][i % w]) {\n      throw std::invalid_argument(\"floor\");\n    }\n  }\n\
    \  if (I(ceil[0][0]) - std::max(initial, floor[0][0]) < 50) {\n    throw std::invalid_argument(\"\
    unsafe start\");\n  }\n  using P = std::pair<I, int>;\n  std::priority_queue<P,\
    \ std::vector<P>, std::greater<P>> q;\n  std::vector<I> dist(h * w, INT64_MAX);\n\
    \  dist[0] = 0;\n  q.emplace(0, 0);\n  while (!q.empty()) {\n    auto [t, i] =\
    \ q.top();\n    q.pop();\n    if (t != dist[i]) {\n      continue;\n    }\n  \
    \  if (i == h * w - 1) {\n      return t;\n    }\n    int r = i / w, c = i % w;\n\
    \    for (int d = 0; d < 4; ++d) {\n      int y = r + detail::dr[d], x = c + detail::dc[d];\n\
    \      if (y < 0 || x < 0 || y >= h || x >= w ||\n          I(std::min(ceil[r][c],\
    \ ceil[y][x])) - std::max(floor[r][c], floor[y][x]) < 50) {\n        continue;\n\
    \      }\n      I depart = std::max(t, I(initial) - ceil[y][x] + 50), arrive =\
    \ depart;\n      if (depart != 0) {\n        arrive += (I(initial) - depart -\
    \ floor[r][c] >= 20 ? 10 : 100);\n      }\n      int j = y * w + x;\n      if\
    \ (arrive < dist[j]) {\n        dist[j] = arrive;\n        q.emplace(arrive, j);\n\
    \      }\n    }\n  }\n  return {};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RecedingCavePaddling.hpp
  requiredBy:
  - tests/sequence_grid2_30_samples.cpp
  - tests/sequence_grid2_30.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RecedingCavePaddling.hpp
layout: document
title: "\u6642\u9593\u306B\u4F9D\u5B58\u3059\u308B\u901A\u904E\u6761\u4EF6\u3068\u79FB\
  \u52D5\u8CBB\u7528\u3092\u6301\u3064\u683C\u5B50\u306E\u6700\u77ED\u5230\u7740\u6642\
  \u523B"
---

床高と天井高を持つ格子洞窟で、初期水位から毎0.1秒に1 cm水位が下がる。通行に必要な高さ50 cmと、出発床上の水深20 cmによる1秒/10秒の速度差を満たす最短到着時間を求める。

## API

`receding_cave_paddling(initial,ceiling,floor)`。左上から右下、初期のままで通れる辺は水位低下前に何本でも時間0で通る。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RecedingCavePaddling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto t=receding_cave_paddling(100,{{150,140}},{{0,0}}); assert(t && *t==20);
}
~~~
{% endraw %}

## 正当性

隣接室間で両床と両天井の固定の高さ条件を検査する。最早出発時刻は現在時刻と、到着室の天井下50 cmまで水が引く時刻の最大。後に出ても水深が減って速くはならないので、この時刻だけを用いる Dijkstra 法が正しい。

## 計算量・制約

時間 $O(HW\log(HW))$、空間 $O(HW)$。水位・床・天井は非負の32ビット整数。
