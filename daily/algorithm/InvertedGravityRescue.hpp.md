---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_17.cpp
    title: tests/sequence_grid2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_17_samples.cpp
    title: tests/sequence_grid2_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/InvertedGravityRescue.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InvertedGravityRescue.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/InvertedGravityRescue.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/InvertedGravityRescue.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/InvertedGravityRescue.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <deque>\n\
    namespace eez::daily::board {\ninline int inverted_gravity_rescue(const Bits &wall,\
    \ Cell s, Cell t) {\n  auto [h, w] = detail::bits(wall);\n  auto floor = [&](int\
    \ r, int c) {\n    return 0 <= r && r < h && 0 <= c && c < w && wall[r][c] ==\
    \ '0';\n  };\n  if (!floor(s.r, s.c) || !floor(t.r, t.c)) {\n    throw std::invalid_argument(\"\
    endpoint\");\n  }\n  if (std::int64_t(h) * w > std::numeric_limits<int>::max()\
    \ / 2) {\n    throw std::length_error(\"state count\");\n  }\n  std::vector<int>\
    \ d(2 * h * w, -1);\n  std::deque<std::pair<int, int>> q;\n  auto push = [&](int\
    \ i, int dist, int z) {\n    if (d[i] < 0 || dist < d[i]) {\n      d[i] = dist;\n\
    \      if (z) {\n        q.emplace_back(i, dist);\n      } else {\n        q.emplace_front(i,\
    \ dist);\n      }\n    }\n  };\n  push(2 * (s.r * w + s.c), 0, 0);\n  while (!q.empty())\
    \ {\n    auto [i, x] = q.front();\n    q.pop_front();\n    if (d[i] != x) {\n\
    \      continue;\n    }\n    int a = i / 2 / w, b = i / 2 % w, g = i % 2, n =\
    \ a + (g ? -1 : 1);\n    if (a == t.r && b == t.c) {\n      return x;\n    }\n\
    \    if (n < 0 || n >= h) {\n      continue;\n    }\n    if (floor(n, b)) {\n\
    \      push(2 * (n * w + b) + g, x, 0);\n      continue;\n    }\n    for (int\
    \ c : {b - 1, b + 1}) {\n      if (floor(a, c)) {\n        push(2 * (a * w + c)\
    \ + g, x, 0);\n      }\n    }\n    push(i ^ 1, x + 1, 1);\n  }\n  return -1;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/InvertedGravityRescue.hpp
  requiredBy:
  - tests/sequence_grid2_17.cpp
  - tests/sequence_grid2_17_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/InvertedGravityRescue.hpp
layout: document
title: "\u5782\u76F4\u79FB\u52D5\u3092\u5F37\u5236\u3059\u308B\u683C\u5B50\u3067\u6307\
  \u5B9A\u30BB\u30EB\u3092\u901A\u308B\u6700\u5C11\u65B9\u5411\u53CD\u8EE2\u6570"
---

壁付き格子を下向きの重力で開始する。落下中は落ち続け、支えがあるときだけ横移動または重力反転を行える。目的地を通る最少反転数を求める。

## API

`inverted_gravity_rescue(wall, start, goal)`。壁は1。始終点は盤内の床とする。落下中に目的地を通るだけでもよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/InvertedGravityRescue.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(inverted_gravity_rescue({"00","11"},{0,0},{0,1})==0);
}
~~~
{% endraw %}

## 正当性

位置と重力方向を頂点にする。落下・横移動の辺は0、反転の辺は1なので0–1 BFSで最小化できる。

## 計算量・制約

時間・空間とも $O(HW)$。
