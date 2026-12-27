---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_12.cpp
    title: tests/sequence_grid2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_12_samples.cpp
    title: tests/sequence_grid2_12_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BrickFloorTileDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BrickFloorTileDistance.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BrickFloorTileDistance.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BrickFloorTileDistance.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BrickFloorTileDistance.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t brick_floor_tile_distance(std::int64_t x, std::int64_t\
    \ y, std::int64_t t,\n                                              std::int64_t\
    \ u) {\n  constexpr std::int64_t bound = 1000000000000000000LL;\n  for (auto a\
    \ : {x, y, t, u}) {\n    if (a < -bound || a > bound) {\n      throw std::invalid_argument(\"\
    coordinate limit\");\n    }\n  }\n  if ((x % 2 + 2) % 2 != (y % 2 + 2) % 2) {\n\
    \    --x;\n  }\n  if ((t % 2 + 2) % 2 != (u % 2 + 2) % 2) {\n    --t;\n  }\n \
    \ std::int64_t dx = std::abs(x - t), dy = std::abs(y - u);\n  return dy + std::max<std::int64_t>(0,\
    \ dx - dy) / 2;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BrickFloorTileDistance.hpp
  requiredBy:
  - tests/sequence_grid2_12_samples.cpp
  - tests/sequence_grid2_12.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BrickFloorTileDistance.hpp
layout: document
title: "\u4E92\u3044\u9055\u3044\u306E\u6A2A\u9577\u30BF\u30A4\u30EB\u3067\u8FBA\u3092\
  \u6E21\u308B\u6700\u5C11\u56DE\u6570"
---

無限の整数格子の各行を2セル横長のタイルで敷き、行ごとに接合部を1セルずらす。タイル内移動は無料、隣接タイルへの移動に1を払うときの指定2セル間の最少料金を求める。

## API

`brick_floor_tile_distance(x1,y1,x2,y2)`。左端座標 x は x+y が偶数。各座標は絶対値が 10^18 以下の整数。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BrickFloorTileDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(brick_floor_tile_distance(0,0,1,0)==0);
    assert(brick_floor_tile_distance(-2,0,2,0)==2);
}
~~~
{% endraw %}

## 正当性

両端をそれぞれのタイルの左半分へ正規化する。上下に1段進むたび左右へ1ずつ自由にタイル左端をずらせる。横差が縦差以内なら縦移動だけでよく、それ以上は差の超過分を2ずつ進む水平移動で補う。タイル単位の1手が動かせる距離からこれは下界でもある。

## 計算量・制約

時間・領域 $O(1)$。
