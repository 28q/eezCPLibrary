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
title: "\u8A2A\u554F\u3057\u305F\u90E8\u5C4B\u306E\u30B9\u30A4\u30C3\u30C1\u3067\u5230\
  \u9054\u7BC4\u56F2\u3092\u62E1\u3052\u308B"
---

左上だけ点灯した長方形の部屋があり、点灯した隣室間を歩ける。訪れた部屋のスイッチで任意の指定室を点灯できるとき、点灯可能な全室と訪問可能な全室を求める。

カタログでは一般グラフ向けの[共通操作](SwitchLitRoomAccess.hpp.html)に統合した。この盤面専用APIと例は従来どおり利用できる。

## API

`room_switch_illumination(h,w,switches)`。各組はスイッチのある部屋と点灯先。点灯だけを行い、消灯しない。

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

訪れた部屋の未処理スイッチをすべて点けて損はない。新たに点いた部屋が既訪問室に隣接している場合、また後から既訪問室に隣接する場合の両方で訪問待ちに追加する。訪問処理が止まると実行可能な点灯や移動が残らない。

## 計算量・制約

$S$ 個のスイッチで時間・領域 $O(HW+S)$。
