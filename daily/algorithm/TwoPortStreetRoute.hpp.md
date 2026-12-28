---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_41.cpp
    title: tests/sequence_grid2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_41_samples.cpp
    title: tests/sequence_grid2_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPortStreetRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPortStreetRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TwoPortStreetRoute.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPortStreetRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPortStreetRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<std::vector<Cell>> two_port_street_route(const Matrix\
    \ &a, Cell s, Cell t) {\n  auto [h, w] = detail::shape(a);\n  for (auto &r : a)\
    \ {\n    for (int v : r) {\n      if (v < 1 || v > 6) {\n        throw std::invalid_argument(\"\
    tile\");\n      }\n    }\n  }\n  for (Cell p : {s, t}) {\n    if (p.r < 0 || p.r\
    \ >= h || p.c < 0 || p.c >= w) {\n      throw std::out_of_range(\"cell\");\n \
    \   }\n  }\n  constexpr int ports[] = {0, 10, 5, 12, 6, 9, 3};\n  int source =\
    \ s.r * w + s.c, target = t.r * w + t.c;\n  std::vector<int> q{source}, prev(h\
    \ * w, -1);\n  prev[source] = source;\n  for (std::size_t i = 0; i < q.size()\
    \ && prev[target] < 0; ++i) {\n    int v = q[i], r = v / w, c = v % w;\n    for\
    \ (int d = 0; d < 4; ++d) {\n      int x = r + detail::dr[d], y = c + detail::dc[d];\n\
    \      if (x < 0 || x >= h || y < 0 || y >= w || !(ports[a[r][c]] >> d & 1) ||\n\
    \          !(ports[a[x][y]] >> ((d + 2) % 4) & 1) || prev[x * w + y] >= 0) {\n\
    \        continue;\n      }\n      prev[x * w + y] = v;\n      q.push_back(x *\
    \ w + y);\n    }\n  }\n  if (prev[target] < 0) {\n    return {};\n  }\n  std::vector<Cell>\
    \ z;\n  for (int p = target;; p = prev[p]) {\n    z.push_back({p / w, p % w});\n\
    \    if (p == source) {\n      break;\n    }\n  }\n  std::reverse(z.begin(), z.end());\n\
    \  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TwoPortStreetRoute.hpp
  requiredBy:
  - tests/sequence_grid2_41.cpp
  - tests/sequence_grid2_41_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoPortStreetRoute.hpp
layout: document
title: "\u5404\u30BF\u30A4\u30EB\u306E\u4E8C\u3064\u306E\u51FA\u53E3\u304C\u565B\u307F\
  \u5408\u3046\u8857\u8DEF\u3067\u7D4C\u8DEF\u3092\u5FA9\u5143\u3059\u308B"
---

各セルに直線または曲がり角の二出口タイルを固定する。隣接する双方の出口が向かい合う辺だけを通って、指定セル間を結ぶ最短経路を返す。

## API

`two_port_street_route(tiles,s,t)`。1=左右, 2=上下, 3=左下, 4=右下, 5=左上, 6=右上。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TwoPortStreetRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(1,std::vector<int>(3,1)); auto z=two_port_street_route(a,{0,0},{0,2}); assert(z && z->size()==3);
}
~~~
{% endraw %}

## 正当性

出口の向きと隣の反対向きの両方があるときにだけ無向辺を作る。このグラフの親付きBFSは実行可能な経路のうち最短を返す。

## 計算量・制約

時間・空間 $O(HW)$。
