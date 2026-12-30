---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_18.cpp
    title: tests/sequence_grid2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_18_samples.cpp
    title: tests/sequence_grid2_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FallingMazeShelter.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingMazeShelter.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FallingMazeShelter.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FallingMazeShelter.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingMazeShelter.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline bool falling_maze_shelter(const Bits &a, Cell s, Cell goal) {\n  auto\
    \ [h, w] = detail::bits(a);\n  auto ok = [&](Cell u) { return u.r >= 0 && u.r\
    \ < h && u.c >= 0 && u.c < w; };\n  if (!ok(s) || !ok(goal)) {\n    throw std::invalid_argument(\"\
    endpoint\");\n  }\n  if (a[s.r][s.c] == '1') {\n    return false;\n  }\n  std::vector<unsigned\
    \ char> cur(h * w);\n  cur[s.r * w + s.c] = 1;\n  for (int t = 0; t < h; ++t)\
    \ {\n    if (cur[goal.r * w + goal.c]) {\n      return true;\n    }\n    std::vector<unsigned\
    \ char> b(h * w);\n    for (int i = 0; i < h * w; ++i) {\n      if (cur[i]) {\n\
    \        for (int y = -1; y <= 1; ++y) {\n          for (int x = -1; x <= 1; ++x)\
    \ {\n            Cell p{i / w + y, i % w + x};\n            if (!ok(p)) {\n  \
    \            continue;\n            }\n            int source = p.r - t;\n   \
    \         bool before = source >= 0 && a[source][p.c] == '1',\n              \
    \   after = source > 0 && a[source - 1][p.c] == '1';\n            if (!before\
    \ && !after) {\n              b[p.r * w + p.c] = 1;\n            }\n         \
    \ }\n        }\n      }\n    }\n    cur.swap(b);\n  }\n  return std::find(cur.begin(),\
    \ cur.end(), 1) != cur.end();\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FallingMazeShelter.hpp
  requiredBy:
  - tests/sequence_grid2_18_samples.cpp
  - tests/sequence_grid2_18.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FallingMazeShelter.hpp
layout: document
title: "\u6642\u523B\u3054\u3068\u306B\u4E00\u884C\u4E0B\u964D\u3059\u308B\u969C\u5BB3\
  \u7269\u3092\u907F\u3051\u308B\u683C\u5B50\u5230\u9054\u5224\u5B9A"
---

毎手8近傍に移動または停止した後に壁が全て一行落ちる。移動前後の壁に当たらず指定点に到達できるかを求める。

## API

`falling_maze_shelter(walls,start,goal)`。床0・壁1。盤外に落ちた壁は再登場しない。目的地でもその手の壁落下を耐える必要がある。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FallingMazeShelter.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(falling_maze_shelter({"00","00"},{1,0},{0,1}));
}
~~~
{% endraw %}

## 正当性

時刻 t の壁は初期の同行列を t 行ずらしたもの。1層ずつ、移動時と落下後の双方を調べる。H 手生き残れば壁が消えて任意の点に行ける。

## 計算量・制約

時間 $O(H^2W)$、空間 $O(HW)$。
