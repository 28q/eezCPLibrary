---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_06.cpp
    title: tests/sequence_grid2_06.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_06_samples.cpp
    title: tests/sequence_grid2_06_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoomSwitchIllumination.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoomSwitchIllumination.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RoomSwitchIllumination.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RoomSwitchIllumination.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoomSwitchIllumination.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct RoomSwitchResult {\n  Bits lit, visited;\n};\ninline RoomSwitchResult\n\
    room_switch_illumination(int h, int w, const std::vector<std::pair<Cell, Cell>>\
    \ &switches) {\n  if (h <= 0 || w <= 0 || std::int64_t(h) * w > std::numeric_limits<int>::max()\
    \ - 1) {\n    throw std::invalid_argument(\"dimensions\");\n  }\n  auto inside\
    \ = [&](int r, int c) { return r >= 0 && r < h && c >= 0 && c < w; };\n  std::vector<std::vector<Cell>>\
    \ wires(h * w);\n  for (auto [p, q] : switches) {\n    if (!inside(p.r, p.c) ||\
    \ !inside(q.r, q.c)) {\n      throw std::invalid_argument(\"room\");\n    }\n\
    \    wires[p.r * w + p.c].push_back(q);\n  }\n  Bits lit(h, std::string(w, '0')),\
    \ visited = lit;\n  std::queue<Cell> work;\n  auto enter = [&](int r, int c) {\n\
    \    if (lit[r][c] == '1' && visited[r][c] == '0') {\n      visited[r][c] = '1';\n\
    \      work.push({r, c});\n    }\n  };\n  auto neighbors = [&](int r, int c, auto\
    \ f) {\n    for (int d = 0; d < 4; ++d) {\n      int nr = r + detail::dr[d], nc\
    \ = c + detail::dc[d];\n      if (inside(nr, nc)) {\n        f(nr, nc);\n    \
    \  }\n    }\n  };\n  lit[0][0] = '1';\n  enter(0, 0);\n  while (!work.empty())\
    \ {\n    auto [r, c] = work.front();\n    work.pop();\n    for (auto [i, j] :\
    \ wires[r * w + c]) {\n      if (lit[i][j] == '0') {\n        lit[i][j] = '1';\n\
    \        neighbors(i, j, [&](int x, int y) {\n          if (visited[x][y] == '1')\
    \ {\n            enter(i, j);\n          }\n        });\n      }\n    }\n    neighbors(r,\
    \ c, enter);\n  }\n  return {std::move(lit), std::move(visited)};\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RoomSwitchIllumination.hpp
  requiredBy:
  - tests/sequence_grid2_06.cpp
  - tests/sequence_grid2_06_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoomSwitchIllumination.hpp
layout: document
title: "\u6709\u5411\u8FBA\u306B\u3088\u308B\u9802\u70B9\u6709\u52B9\u5316\u30684\u8FD1\
  \u508D\u5230\u9054\u53EF\u80FD\u6027\u306E\u9589\u5305"
---

$H\times W$ 格子の頂点と有向辺 $(u,v)$ の集合が与えられる。初期状態では左上頂点のみ有効かつ到達済みとする。到達済みの $u$ から辺 $(u,v)$ で $v$ を有効化できる。有効な4近傍頂点には移動できる。これらの操作の閉包として、全有効頂点集合と全到達可能頂点集合を求める。

関連する一般版: [到達頂点からの有効化を伴う到達可能性閉包](SwitchLitRoomAccess.hpp.html)。

## API

`room_switch_illumination(h,w,switches)`。各組は有向辺 $(u,v)$。有効化は単調で、無効化操作は行わない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RoomSwitchIllumination.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=room_switch_illumination(2,3,{{{0,0},{1,2}}});
    assert(a.lit[1][2]=='1'&&a.visited[1][2]=='0');
}
~~~
{% endraw %}

## 正当性

到達済み頂点の出辺はすべて適用してよい。有効化された頂点が既到達頂点と隣接するとき、および後から既到達頂点と隣接するときに探索キューへ追加する。探索終了時は適用可能な有効化・移動が残らない。

## 計算量・制約

$S$ 本の有向辺で時間・領域 $O(HW+S)$。
