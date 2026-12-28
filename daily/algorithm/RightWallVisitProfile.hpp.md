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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RightWallVisitProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightWallVisitProfile.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RightWallVisitProfile.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RightWallVisitProfile.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RightWallVisitProfile.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nenum class WallWalkEnd { returned, isolated, cycle };\nstruct WallWalkProfile\
    \ {\n  WallWalkEnd end;\n  Matrix entries;\n};\ninline WallWalkProfile right_wall_visit_profile(const\
    \ Bits &g, Cell s, int dir) {\n  auto [h, w] = detail::bits(g);\n  if (dir < 0\
    \ || dir > 3 || s.r < 0 || s.r >= h || s.c < 0 || s.c >= w || g[s.r][s.c] != '0')\
    \ {\n    throw std::invalid_argument(\"start\");\n  }\n  std::vector<unsigned\
    \ char> seen(h * w);\n  Matrix cnt(h, std::vector<int>(w));\n  Cell p = s;\n \
    \ for (;;) {\n    auto &mask = seen[p.r * w + p.c];\n    if (mask & (1 << dir))\
    \ {\n      return {WallWalkEnd::cycle, std::move(cnt)};\n    }\n    mask |= 1\
    \ << dir;\n    bool moved = false;\n    for (int off : {1, 0, 3, 2}) {\n     \
    \ int d = (dir + off) % 4;\n      Cell q{p.r + detail::dr[d], p.c + detail::dc[d]};\n\
    \      if (q.r >= 0 && q.r < h && q.c >= 0 && q.c < w && g[q.r][q.c] == '0') {\n\
    \        p = q;\n        dir = d;\n        ++cnt[p.r][p.c];\n        moved = true;\n\
    \        break;\n      }\n    }\n    if (!moved) {\n      return {WallWalkEnd::isolated,\
    \ std::move(cnt)};\n    }\n    if (p == s) {\n      return {WallWalkEnd::returned,\
    \ std::move(cnt)};\n    }\n  }\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RightWallVisitProfile.hpp
  requiredBy:
  - tests/sequence_grid2_40.cpp
  - tests/sequence_grid2_40_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RightWallVisitProfile.hpp
layout: document
title: "\u53F3\u624B\u3067\u58C1\u3092\u305F\u3069\u3063\u3066\u51FA\u767A\u30BB\u30EB\
  \u306B\u623B\u308B\u307E\u3067\u306E\u8A2A\u554F\u56DE\u6570\u3092\u6C42\u3081\u308B"
---

壁を1、通路を0とする迷路で、右・直進・左・後退の優先順で行ける方を選ぶ。初めて開始セルに帰るまでの各セルへの進入回数を集計し、孤立・帰還・別の周期を区別する。

## API

`right_wall_visit_profile(bits,s,dir)`。向きは北東南西の0,1,2,3。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RightWallVisitProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("000"); auto z=right_wall_visit_profile(b,{0,0},1); assert(z.end==WallWalkEnd::returned && z.entries[0][1]==2);
}
~~~
{% endraw %}

## 正当性

位置と進行方向から次の状態は一意。開始セルへの帰還を先に検査し、それ以外で既出状態が現れれば以後は同じ周期となり初帰還は起きない。

## 計算量・制約

状態は $4HW$ 個なので時間・空間 $O(HW)$。
