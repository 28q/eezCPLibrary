---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_35.cpp
    title: tests/sequence_grid2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_35_samples.cpp
    title: tests/sequence_grid2_35_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteManhattanTerritories.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiniteManhattanTerritories.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FiniteManhattanTerritories.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FiniteManhattanTerritories.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiniteManhattanTerritories.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<std::optional<std::uint64_t>>\nfinite_manhattan_territories(const\
    \ std::vector<Cell> &sites, std::uint64_t cap = 50000000) {\n  using I = std::int64_t;\n\
    \  if (sites.empty()) {\n    return {};\n  }\n  I x = sites[0].c, X = x, y = sites[0].r,\
    \ Y = y;\n  for (auto p : sites) {\n    x = std::min<I>(x, p.c);\n    X = std::max<I>(X,\
    \ p.c);\n    y = std::min<I>(y, p.r);\n    Y = std::max<I>(Y, p.r);\n  }\n  if\
    \ (std::uint64_t(X - x + 1) > cap / std::uint64_t(Y - y + 1)) {\n    throw std::length_error(\"\
    Voronoi raster\");\n  }\n  std::vector<std::optional<std::uint64_t>> res(sites.size(),\
    \ 0);\n  for (I r = y; r <= Y; ++r) {\n    for (I c = x; c <= X; ++c) {\n    \
    \  I best = INT64_MAX;\n      std::size_t who = sites.size();\n      for (std::size_t\
    \ i = 0; i < sites.size(); ++i) {\n        I v = std::abs(r - sites[i].r) + std::abs(c\
    \ - sites[i].c);\n        if (v < best) {\n          best = v;\n          who\
    \ = i;\n        } else if (v == best) {\n          who = sites.size();\n     \
    \   }\n      }\n      if (who == sites.size()) {\n        continue;\n      }\n\
    \      if (r == y || r == Y || c == x || c == X) {\n        res[who].reset();\n\
    \      } else if (res[who]) {\n        ++*res[who];\n      }\n    }\n  }\n  return\
    \ res;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FiniteManhattanTerritories.hpp
  requiredBy:
  - tests/sequence_grid2_35_samples.cpp
  - tests/sequence_grid2_35.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FiniteManhattanTerritories.hpp
layout: document
title: "\u5404\u5730\u70B9\u304C\u552F\u4E00\u306E\u6700\u8FD1\u508D\u306B\u306A\u308B\
  \u683C\u5B50\u9818\u57DF\u306E\u5927\u304D\u3055\u3068\u6709\u9650\u6027\u3092\u6C42\
  \u3081\u308B"
---

平面上の整数地点に対し、マンハッタン距離で各地点だけが唯一最も近い格子点を割り当てる。同距離の点は誰にも割り当てず、各地点の領域が有限かとその格子点数を求める。

## API

`finite_manhattan_territories(sites,cell_limit=50000000)`。sitesは符号付き行列座標。大きすぎる外接矩形を誤って列挙しないよう上限を用意。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FiniteManhattanTerritories.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=finite_manhattan_territories({{0,0},{0,2},{2,0},{2,2},{1,1}}); assert(v[4] && *v[4]==1 && !v[0]);
}
~~~
{% endraw %}

## 正当性

外接矩形の外から矩形内へ座標をクランプすると全地点への距離が同じ量だけ減る。したがって外側に固有領域がある場合は境界にもあり、逆に境界点の固有の所有者は外向き半直線でも固有のまま。境界に触れない所有者は内部で数えた面積がすべてである。

## 計算量・制約

地点数 $N$、外接矩形の格子点数 $A$ に対し時間 $O(NA)$、補助空間 $O(N)$。
