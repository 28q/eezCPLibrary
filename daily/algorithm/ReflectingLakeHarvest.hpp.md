---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_05.cpp
    title: tests/sequence_grid2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_05_samples.cpp
    title: tests/sequence_grid2_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectingLakeHarvest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectingLakeHarvest.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ReflectingLakeHarvest.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectingLakeHarvest.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectingLakeHarvest.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\nnamespace\
    \ eez::daily::board {\nstruct LakeFish {\n  Cell position;\n  int direction;\n\
    \  std::uint64_t speed;\n  int size;\n};\ninline std::int64_t reflecting_lake_harvest(int\
    \ h, int w, std::vector<LakeFish> fish) {\n  if (h <= 0 || w <= 0 || std::int64_t(h)\
    \ * w > std::numeric_limits<int>::max() - 1) {\n    throw std::invalid_argument(\"\
    dimensions\");\n  }\n  if (fish.size() > static_cast<std::size_t>(h * w)) {\n\
    \    throw std::invalid_argument(\"too many fish\");\n  }\n  std::set<int> sizes;\n\
    \  std::vector<int> occupancy(h * w, -1);\n  for (int i = 0; i < static_cast<int>(fish.size());\
    \ ++i) {\n    auto [p, d, speed, z] = fish[i];\n    (void)speed;\n    if (p.r\
    \ < 0 || p.r >= h || p.c < 0 || p.c >= w || d < 0 || d >= 4 || z <= 0 ||\n   \
    \     !sizes.insert(z).second || occupancy[p.r * w + p.c] >= 0) {\n      throw\
    \ std::invalid_argument(\"fish\");\n    }\n    occupancy[p.r * w + p.c] = i;\n\
    \  }\n  auto bounce = [](int length, int x, bool positive, std::uint64_t speed)\
    \ {\n    if (length == 1) {\n      return std::pair{x, positive};\n    }\n   \
    \ auto edge = static_cast<std::uint64_t>(length - 1), cycle = edge * 2;\n    auto\
    \ p = (positive ? static_cast<std::uint64_t>(x) : cycle - static_cast<std::uint64_t>(x));\n\
    \    p = (p + speed % cycle) % cycle;\n    return std::pair{static_cast<int>(p\
    \ <= edge ? p : cycle - p), p < edge};\n  };\n  std::int64_t result = 0;\n  for\
    \ (int c = 0; c < w; ++c) {\n    for (int i = 0; i < h; ++i) {\n      int &f =\
    \ occupancy[i * w + c];\n      if (f >= 0) {\n        result += fish[f].size;\n\
    \        f = -1;\n        break;\n      }\n    }\n    std::vector<int> next(h\
    \ * w, -1);\n    for (int v : occupancy) {\n      if (v >= 0) {\n        auto\
    \ &a = fish[v];\n        bool horizontal = a.direction % 2 != 0;\n        int\
    \ &x = horizontal ? a.position.c : a.position.r;\n        auto [j, plus] =\n \
    \           bounce(horizontal ? w : h, x, a.direction == 1 || a.direction == 2,\
    \ a.speed);\n        x = j;\n        a.direction = horizontal ? (plus ? 1 : 3)\
    \ : (plus ? 2 : 0);\n        int &target = next[a.position.r * w + a.position.c];\n\
    \        if (target < 0 || fish[target].size < a.size) {\n          target = v;\n\
    \        }\n      }\n    }\n    occupancy = std::move(next);\n  }\n  return result;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ReflectingLakeHarvest.hpp
  requiredBy:
  - tests/sequence_grid2_05.cpp
  - tests/sequence_grid2_05_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ReflectingLakeHarvest.hpp
layout: document
title: "\u5217\u3054\u3068\u306B\u6700\u4E0A\u306E\u9B5A\u3092\u91E3\u308A\u3001\u53CD\
  \u5C04\u79FB\u52D5\u5F8C\u306F\u6700\u5927\u9B5A\u3060\u3051\u6B8B\u3059"
---

釣り人が左から右へ一列ずつ進み、その列の最上段の魚を1匹釣る。各魚は指定速度で壁で反射しながら移動し、同じセルで出会うと最大魚のみが残る。釣った魚の大きさの和を求める。

## API

`reflecting_lake_harvest(h,w,fish)`。向きは0,1,2,3が上,右,下,左。速度は非負64ビット。サイズは相異なる正整数。異なる魚の開始点は互いに異なる。長さ1の軸の移動はその場にとどまる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ReflectingLakeHarvest.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(reflecting_lake_harvest(2,2,{{{1,0},0,0,3},{{0,1},2,1,7}})==10);
}
~~~
{% endraw %}

## 正当性

長さ L の軸の反射位置を長さ 2(L−1) の往復周期上の位置で表す。速度を周期で割った余りを加え、後半を折り返せば1回の移動が定数時間。捕獲を先に行い、全魚が移動した後の各着地セルで最大を選ぶため移動順に依存しない。

## 計算量・制約

$F$ 匹、$W$ 列、$N=HW$ セル。時間 $O(WN+F\log F)$、領域 $O(N+F)$。
