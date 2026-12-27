---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_36.cpp
    title: tests/sequence_grid2_36.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_36_samples.cpp
    title: tests/sequence_grid2_36_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RockShelfSandFill.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RockShelfSandFill.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RockShelfSandFill.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RockShelfSandFill.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RockShelfSandFill.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\nnamespace\
    \ eez::daily::board {\nstruct SandFill {\n  std::set<std::pair<std::int64_t, std::int64_t>>\
    \ sand;\n  bool escaped = false;\n};\ninline SandFill rock_shelf_sand_fill(const\
    \ std::vector<std::vector<Cell>> &lines, Cell source,\n                      \
    \               bool floor, std::size_t cap = 5000000) {\n  using I = std::int64_t;\n\
    \  using P = std::pair<I, I>;\n  std::set<P> solid;\n  I low = source.r;\n  auto\
    \ mark = [&](I r, I c) {\n    solid.emplace(r, c);\n    if (solid.size() > cap)\
    \ {\n      throw std::length_error(\"sand cells\");\n    }\n    low = std::max(low,\
    \ r);\n  };\n  for (auto &v : lines) {\n    if (v.empty()) {\n      continue;\n\
    \    }\n    I r = v[0].r, c = v[0].c;\n    mark(r, c);\n    for (std::size_t i\
    \ = 1; i < v.size(); ++i) {\n      I y = v[i].r, x = v[i].c;\n      if (y != r\
    \ && x != c) {\n        throw std::invalid_argument(\"diagonal rock\");\n    \
    \  }\n      int dr = (y > r) - (y < r), dc = (x > c) - (x < c);\n      while (r\
    \ != y || c != x) {\n        r += dr;\n        c += dc;\n        mark(r, c);\n\
    \      }\n    }\n  }\n  SandFill out;\n  P start{source.r, source.c};\n  if (solid.count(start))\
    \ {\n    return out;\n  }\n  std::vector<P> path{start};\n  while (!path.empty())\
    \ {\n    auto [r, c] = path.back();\n    bool advanced = false;\n    for (int\
    \ dc : {0, -1, 1}) {\n      I nr = r + 1, nc = c + dc;\n      if (!floor && nr\
    \ > low) {\n        out.escaped = true;\n        return out;\n      }\n      if\
    \ ((!floor || nr < low + 2) && !solid.count({nr, nc})) {\n        path.emplace_back(nr,\
    \ nc);\n        if (path.size() > cap) {\n          throw std::length_error(\"\
    sand depth\");\n        }\n        advanced = true;\n        break;\n      }\n\
    \    }\n    if (!advanced) {\n      solid.emplace(r, c);\n      out.sand.emplace(r,\
    \ c);\n      if (solid.size() > cap) {\n        throw std::length_error(\"sand\
    \ cells\");\n      }\n      path.pop_back();\n    }\n  }\n  return out;\n}\n}\
    \ // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RockShelfSandFill.hpp
  requiredBy:
  - tests/sequence_grid2_36_samples.cpp
  - tests/sequence_grid2_36.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RockShelfSandFill.hpp
layout: document
title: "\u6BB5\u72B6\u306E\u5CA9\u306E\u9593\u3067\u7802\u3092\u4E00\u7C92\u305A\u3064\
  \u843D\u3068\u3057\u3001\u505C\u6B62\u307E\u3067\u306E\u5806\u7A4D\u3092\u6C42\u3081\
  \u308B"
---

水平・垂直の岩の折線と投入口から砂を一粒ずつ落とす。下・左下・右下の順で最初に空いているセルへ進み、どこにも進めなければ堆積する。最深の岩を越えたら終了する方式と、最深の2段下を床にする方式を扱う。

## API

`rock_shelf_sand_fill(polylines,source,floor,cell_limit=5000000)`。セルは (行,列)、行正方向が下。岩なし・全岩が入口より高いときは入口の行を基準とする。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RockShelfSandFill.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=rock_shelf_sand_fill({}, {0,0},true); assert(!p.escaped && p.sand.size()==4);
}
~~~
{% endraw %}

## 正当性

二粒目は直前に堆積したセルの直上まで同じ経路を辿る。未確定の降下経路をスタックに残し、終端を塞いだら一つ戻って次候補を調べれば、毎回入口から再走査せず同じ順序の全堆積を得る。

## 計算量・制約

折線を展開する長さ $L$、堆積数 $S$、最大深さ $D$、占有点数 $M$。時間 $O((L+S+D)\log(M+2))$、空間 $O(M+D)$（明示上限あり）。
