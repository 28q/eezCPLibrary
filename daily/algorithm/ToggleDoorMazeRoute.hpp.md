---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_21.cpp
    title: tests/sequence_grid2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_21_samples.cpp
    title: tests/sequence_grid2_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ToggleDoorMazeRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToggleDoorMazeRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ToggleDoorMazeRoute.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ToggleDoorMazeRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ToggleDoorMazeRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int toggle_door_maze_route(const Bits &a) {\n  auto [h, w] = detail::shape(a);\n\
    \  int n = h * w;\n  if (n > std::numeric_limits<int>::max() / 2) {\n    throw\
    \ std::length_error(\"states\");\n  }\n  int s = -1, t = -1;\n  for (int i = 0;\
    \ i < n; ++i) {\n    char x = a[i / w][i % w];\n    if (x == 'S' || x == 'G')\
    \ {\n      int &p = x == 'S' ? s : t;\n      if (p >= 0) {\n        throw std::invalid_argument(\"\
    duplicate\");\n      }\n      p = i;\n    } else if (x != '.' && x != '#' && x\
    \ != '?' && x != 'o' && x != 'x') {\n      throw std::invalid_argument(\"maze\"\
    );\n    }\n  }\n  if (s < 0 || t < 0) {\n    throw std::invalid_argument(\"missing\
    \ endpoint\");\n  }\n  std::vector<int> d(n * 2, -1);\n  std::queue<int> q;\n\
    \  d[s * 2] = 0;\n  q.push(s * 2);\n  while (!q.empty()) {\n    int i = q.front();\n\
    \    q.pop();\n    int v = i / 2, f = i & 1;\n    if (v == t) {\n      return\
    \ d[i];\n    }\n    for (int k = 0; k < 4; ++k) {\n      int r = v / w + detail::dr[k],\
    \ c = v % w + detail::dc[k];\n      if (r < 0 || r >= h || c < 0 || c >= w) {\n\
    \        continue;\n      }\n      char x = a[r][c];\n      if (x == '#' || (x\
    \ == 'x' && !f) || (x == 'o' && f)) {\n        continue;\n      }\n      int j\
    \ = (r * w + c) * 2 + (f ^ (x == '?'));\n      if (d[j] < 0) {\n        d[j] =\
    \ d[i] + 1;\n        q.push(j);\n      }\n    }\n  }\n  return -1;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ToggleDoorMazeRoute.hpp
  requiredBy:
  - tests/sequence_grid2_21.cpp
  - tests/sequence_grid2_21_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ToggleDoorMazeRoute.hpp
layout: document
title: "\u6307\u5B9A\u30BB\u30EB\u3067\u72B6\u614B\u30D3\u30C3\u30C8\u3092\u53CD\u8EE2\
  \u3059\u308B\u4E8C\u7A2E\u985E\u306E\u901A\u904E\u6761\u4EF6\u4ED8\u304D\u683C\u5B50\
  \u6700\u77ED\u8DEF"
---

壁、状態ビットが 0 または 1 の場合だけ通過可能な二種類のセル、状態ビットを反転するセルからなる格子で、始点から終点への最小移動辺数を求める。

## API

`toggle_door_maze_route(board)`。S・Gは各1個、床. 壁#、初期開扉o、閉扉x、スイッチ?。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ToggleDoorMazeRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(toggle_door_maze_route({"S?xG"})==3);
}
~~~
{% endraw %}

## 正当性

現在位置と反転回数の偶奇を状態とする。一歩の全遷移は現状態で扉を検査し、移動先がスイッチなら偶奇を変えれば表せる。全辺長1なのでBFSが最短を与える。

## 計算量・制約

時間・空間 $O(HW)$。
