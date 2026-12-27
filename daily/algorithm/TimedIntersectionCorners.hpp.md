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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TimedIntersectionCorners.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedIntersectionCorners.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TimedIntersectionCorners.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TimedIntersectionCorners.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedIntersectionCorners.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct CornerSignal {\n  int north_south, east_west, phase;\n};\ninline std::int64_t\
    \ timed_intersection_corners(const std::vector<std::vector<CornerSignal>> &g)\
    \ {\n  auto [h, w] = detail::shape(g);\n  if (!h || !w || h * w > 1000000) {\n\
    \    throw std::invalid_argument(\"city size\");\n  }\n  for (auto &row : g) {\n\
    \    for (auto s : row) {\n      if (s.north_south <= 0 || s.east_west <= 0) {\n\
    \        throw std::invalid_argument(\"signal cycle\");\n      }\n    }\n  }\n\
    \  using I = std::int64_t;\n  using P = std::pair<I, int>;\n  int H = 2 * h, W\
    \ = 2 * w, src = (H - 1) * W, goal = W - 1;\n  std::vector<I> dist(H * W, INT64_MAX);\n\
    \  std::priority_queue<P, std::vector<P>, std::greater<P>> pq;\n  dist[src] =\
    \ 0;\n  pq.emplace(0, src);\n  while (!pq.empty()) {\n    auto [t, i] = pq.top();\n\
    \    pq.pop();\n    if (t != dist[i]) {\n      continue;\n    }\n    if (i ==\
    \ goal) {\n      return t;\n    }\n    int r = i / W, c = i % W;\n    for (int\
    \ d = 0; d < 4; ++d) {\n      int y = r + detail::dr[d], x = c + detail::dc[d];\n\
    \      if (y < 0 || y >= H || x < 0 || x >= W) {\n        continue;\n      }\n\
    \      I v = t + 2;\n      if (y / 2 == r / 2 && x / 2 == c / 2) {\n        auto\
    \ s = g[r / 2][c / 2];\n        I cycle = I(s.north_south) + s.east_west, phase\
    \ = (t - s.phase) % cycle;\n        if (phase < 0) {\n          phase += cycle;\n\
    \        }\n        I wait = (y != r ? (phase < s.north_south ? 0 : cycle - phase)\n\
    \                         : (phase < s.north_south ? s.north_south - phase : 0));\n\
    \        v = t + wait + 1;\n      }\n      int j = y * W + x;\n      if (v < dist[j])\
    \ {\n        dist[j] = v;\n        pq.emplace(v, j);\n      }\n    }\n  }\n  throw\
    \ std::logic_error(\"connected corners\");\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TimedIntersectionCorners.hpp
  requiredBy:
  - tests/sequence_grid2_30_samples.cpp
  - tests/sequence_grid2_30.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TimedIntersectionCorners.hpp
layout: document
title: "\u5404\u4EA4\u5DEE\u70B9\u306E\u56DB\u9685\u3092\u6B69\u9053\u3068\u6642\u5DEE\
  \u4FE1\u53F7\u3067\u7D50\u3076\u6700\u77ED\u5230\u7740\u6642\u523B"
---

各交差点の南北青・東西青の継続時間と位相を格子状に与える。横断には青信号中に出発して1、隣接する交差点への歩道には2かかる。都市の南西端から北東端までの最短時間を求める。

## API

`timed_intersection_corners(grid)`。各要素は {南北青長,東西青長,南北青開始の基準時刻}。北の行から順。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TimedIntersectionCorners.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::vector<std::vector<CornerSignal>> g{{{3,2,10}}}; assert(timed_intersection_corners(g)==4);
}
~~~
{% endraw %}

## 正当性

交差点の四隅を別頂点にする。同一交差点内の辺では周期から最初に横断できる時刻を計算し、異なる交差点へは2を加える。待機可なので早く頂点に到着する状態は遅い状態を支配し、時刻依存 Dijkstra 法でよい。

## 計算量・制約

時間 $O(HW\log(HW))$、空間 $O(HW)$。各辺長・基準時刻は32ビット整数。
