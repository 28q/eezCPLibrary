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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AsteroidSightStations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AsteroidSightStations.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AsteroidSightStations.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AsteroidSightStations.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AsteroidSightStations.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\n#include\
    \ <numeric>\nnamespace eez::daily::board {\nstruct SightStations {\n  std::vector<int>\
    \ visible;\n  std::vector<int> best;\n};\ninline SightStations asteroid_sight_stations(const\
    \ std::vector<Cell> &points) {\n  using I = std::int64_t;\n  if (points.size()\
    \ > std::size_t(INT32_MAX)) {\n    throw std::length_error(\"stations\");\n  }\n\
    \  int n = points.size();\n  SightStations out{std::vector<int>(n), {}};\n  int\
    \ high = -1;\n  for (int i = 0; i < n; ++i) {\n    std::set<std::pair<I, I>> dirs;\n\
    \    for (int j = 0; j < n; ++j) {\n      if (i != j) {\n        I a = I(points[j].r)\
    \ - points[i].r, b = I(points[j].c) - points[i].c,\n          g = std::gcd(std::abs(a),\
    \ std::abs(b));\n        if (!g) {\n          throw std::invalid_argument(\"duplicate\
    \ station\");\n        }\n        dirs.emplace(a / g, b / g);\n      }\n    }\n\
    \    out.visible[i] = dirs.size();\n    if (out.visible[i] > high) {\n      high\
    \ = out.visible[i];\n      out.best.clear();\n    }\n    if (out.visible[i] ==\
    \ high) {\n      out.best.push_back(i);\n    }\n  }\n  return out;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AsteroidSightStations.hpp
  requiredBy:
  - tests/sequence_grid2_35_samples.cpp
  - tests/sequence_grid2_35.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AsteroidSightStations.hpp
layout: document
title: "\u6574\u6570\u70B9\u96C6\u5408\u304B\u3089\u65B9\u5411\u30D9\u30AF\u30C8\u30EB\
  \u306E\u7A2E\u985E\u6570\u3092\u6700\u5927\u5316\u3059\u308B\u70B9\u3092\u6C42\u3081\
  \u308B"
---

格子上の複数の点を与える。各点を観測地点としたとき、同じ半直線上の近い点に隠されない他の点の個数を求め、最多を達成する全観測地点を返す。

## API

`asteroid_sight_stations(points)`。点は相異なる。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AsteroidSightStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto s=asteroid_sight_stations({{0,0},{0,2},{0,4}}); assert(s.visible[1]==2 && s.best.size()==1);
}
~~~
{% endraw %}

## 正当性

観測点から各候補への整数変位を二成分の絶対値のGCDで割る。符号を保った原始方向が同じなら近い一つだけが見え、異なれば双方が見える。したがって異なる原始方向の総数が視認数。

## 計算量・制約

点数 $N$、最大座標差 $D$ に対し時間 $O(N^2(\log N+\log(D+2)))$、補助空間 $O(N)$。
