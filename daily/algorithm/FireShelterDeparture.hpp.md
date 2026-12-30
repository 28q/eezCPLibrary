---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_27.cpp
    title: tests/sequence_grid2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_27_samples.cpp
    title: tests/sequence_grid2_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FireShelterDeparture.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FireShelterDeparture.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FireShelterDeparture.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FireShelterDeparture.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FireShelterDeparture.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct FireDeparture {\n  bool possible;\n  std::optional<int> latest;\n\
    };\ninline FireDeparture fire_shelter_departure(const Bits &b, Cell s, Cell t)\
    \ {\n  auto [h, w] = detail::shape(b);\n  for (auto [r, c] : {s, t}) {\n    if\
    \ (r < 0 || r >= h || c < 0 || c >= w || b[r][c] != '.') {\n      throw std::invalid_argument(\"\
    endpoint\");\n    }\n  }\n  int n = h * w, source = s.r * w + s.c, goal = t.r\
    \ * w + t.c;\n  std::vector<int> fire(n, -1), q;\n  for (int i = 0; i < n; ++i)\
    \ {\n    char x = b[i / w][i % w];\n    if (x == 'F') {\n      fire[i] = 0;\n\
    \      q.push_back(i);\n    } else if (x != '.' && x != '#') {\n      throw std::invalid_argument(\"\
    map\");\n    }\n  }\n  auto adj = [&](int i, auto &&fn) {\n    for (int d = 0;\
    \ d < 4; ++d) {\n      int r = i / w + detail::dr[d], c = i % w + detail::dc[d];\n\
    \      if (r >= 0 && r < h && c >= 0 && c < w && b[r][c] != '#') {\n        fn(r\
    \ * w + c);\n      }\n    }\n  };\n  for (std::size_t z = 0; z < q.size(); ++z)\
    \ {\n    int i = q[z];\n    adj(i, [&](int j) {\n      if (fire[j] < 0) {\n  \
    \      fire[j] = fire[i] + 1;\n        q.push_back(j);\n      }\n    });\n  }\n\
    \  auto can = [&](int wait) {\n    auto allowed = [&](int i, std::int64_t at)\
    \ {\n      return fire[i] < 0 || (i == goal ? at <= fire[i] : at < fire[i]);\n\
    \    };\n    if (!allowed(source, wait)) {\n      return false;\n    }\n    std::vector<int>\
    \ d(n, -1);\n    d[source] = 0;\n    q.assign(1, source);\n    for (std::size_t\
    \ z = 0; z < q.size(); ++z) {\n      int i = q[z];\n      if (i == goal) {\n \
    \       return true;\n      }\n      adj(i, [&](int j) {\n        if (d[j] < 0\
    \ && allowed(j, std::int64_t(wait) + d[i] + 1)) {\n          d[j] = d[i] + 1;\n\
    \          q.push_back(j);\n        }\n      });\n    }\n    return false;\n \
    \ };\n  if (!can(0)) {\n    return {false, {}};\n  }\n  if (can(n)) {\n    return\
    \ {true, {}};\n  }\n  int l = 0, r = n;\n  while (r - l > 1) {\n    int m = l\
    \ + (r - l) / 2;\n    if (can(m)) {\n      l = m;\n    } else {\n      r = m;\n\
    \    }\n  }\n  return {true, l};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FireShelterDeparture.hpp
  requiredBy:
  - tests/sequence_grid2_27.cpp
  - tests/sequence_grid2_27_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FireShelterDeparture.hpp
layout: document
title: "\u591A\u70B9 BFS \u3067\u5B9A\u307E\u308B\u9802\u70B9\u5230\u9054\u671F\u9650\
  \u4ED8\u304D\u683C\u5B50\u7D4C\u8DEF\u306E\u6700\u5927\u958B\u59CB\u6642\u523B"
---

障害物付き格子と複数の初期頂点、始点 $s$、終点 $t$ が与えられる。初期頂点集合からの4近傍最短距離 $d(v)$ を多点 BFS で求める（到達不能なら無限大）。$s$ から毎時刻1辺進む経路について、終点以外の各頂点（始点を含む） $v$ では到着時刻 $<d(v)$、終点では $\le d(t)$ を許すとき、始点で待てる最大時間を求める。

関連する一般版: [到達期限付き経路](EscapeBeforeSpread.hpp.html)。

## API

`fire_shelter_departure(board,start,shelter)`。. は通行可能、F は初期頂点、# は障害物。possible=trueでlatestが空なら無制限。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FireShelterDeparture.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=fire_shelter_departure({"...","###","F##"},{0,0},{0,2}); assert(p.possible && !p.latest);
}
~~~
{% endraw %}

## 正当性

多点 BFS で各頂点の到達期限を求める。開始時刻を固定した実行可能性は期限を満たす頂点だけを通る BFS で判定でき、開始時刻について単調。頂点数以上待てる場合、経路の全頂点の期限は無限大。

## 計算量・制約

$S=HW$ として時間 $O(S\log(S+1))$、空間 $O(S)$。
