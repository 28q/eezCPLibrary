---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_06.cpp
    title: tests/sequence_grid2_06.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SparseBlockedSquareEscape.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseBlockedSquareEscape.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SparseBlockedSquareEscape.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseBlockedSquareEscape.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseBlockedSquareEscape.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline bool sparse_blocked_square_escape(int side, const std::vector<Cell>\
    \ &blocked, Cell start,\n                                         Cell goal) {\n\
    \  if (side <= 0) {\n    throw std::invalid_argument(\"side\");\n  }\n  std::vector<int>\
    \ ys{0, side - 1}, xs = ys;\n  auto add = [&](Cell p) {\n    if (p.r < 0 || p.r\
    \ >= side || p.c < 0 || p.c >= side) {\n      throw std::invalid_argument(\"cell\"\
    );\n    }\n    for (int d = -1; d <= 1; ++d) {\n      if (p.r + d >= 0 && p.r\
    \ + d < side) {\n        ys.push_back(p.r + d);\n      }\n      if (p.c + d >=\
    \ 0 && p.c + d < side) {\n        xs.push_back(p.c + d);\n      }\n    }\n  };\n\
    \  add(start);\n  add(goal);\n  for (Cell p : blocked) {\n    add(p);\n  }\n \
    \ auto compress = [](auto &v) {\n    std::sort(v.begin(), v.end());\n    v.erase(std::unique(v.begin(),\
    \ v.end()), v.end());\n  };\n  compress(ys);\n  compress(xs);\n  if (ys.size()\
    \ > static_cast<std::size_t>(std::numeric_limits<int>::max() - 1) / xs.size())\
    \ {\n    throw std::length_error(\"compressed board\");\n  }\n  int h = static_cast<int>(ys.size()),\
    \ w = static_cast<int>(xs.size());\n  auto id = [&](Cell p) {\n    int i = static_cast<int>(std::lower_bound(ys.begin(),\
    \ ys.end(), p.r) - ys.begin()),\n        j = static_cast<int>(std::lower_bound(xs.begin(),\
    \ xs.end(), p.c) - xs.begin());\n    return i * w + j;\n  };\n  std::vector<char>\
    \ seen(h * w);\n  for (Cell p : blocked) {\n    seen[id(p)] = 1;\n  }\n  int s\
    \ = id(start), t = id(goal);\n  if (seen[s] || seen[t]) {\n    return false;\n\
    \  }\n  std::queue<int> q;\n  q.push(s);\n  seen[s] = 1;\n  while (!q.empty())\
    \ {\n    int u = q.front();\n    q.pop();\n    if (u == t) {\n      return true;\n\
    \    }\n    for (int d = 0; d < 4; ++d) {\n      int i = u / w + detail::dr[d],\
    \ j = u % w + detail::dc[d];\n      if (i < 0 || i >= h || j < 0 || j >= w) {\n\
    \        continue;\n      }\n      int v = i * w + j;\n      if (!seen[v]) {\n\
    \        seen[v] = 1;\n        q.push(v);\n      }\n    }\n  }\n  return false;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SparseBlockedSquareEscape.hpp
  requiredBy:
  - tests/sequence_grid2_06.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SparseBlockedSquareEscape.hpp
layout: document
title: "\u5DE8\u5927\u306A\u6B63\u65B9\u5F62\u76E4\u306E\u5C11\u6570\u306E\u969C\u5BB3\
  \u7269\u3092\u8FC2\u56DE\u3067\u304D\u308B\u304B\u5224\u5B9A"
---

一辺 L の正方形格子のうち、指定された少数の点だけが通れない。盤全体を確保せず、四近傍で与えられた二セル間を移動できるか求める。

## API

`sparse_blocked_square_escape(side,blocked,start,goal)`。各軸に障害物と端点の座標、その直前と直後、外枠を残す。重複した障害物も可。圧縮後のセル数は int に収まること。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseBlockedSquareEscape.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(sparse_blocked_square_escape(1000000,{{1,1}},{0,0},{999999,999999}));
}
~~~
{% endraw %}

## 正当性

残した2座標の間に障害物の行や列は無い。各無障害帯の内部の経路を端の残存線に寄せられ、圧縮グラフの水平・垂直辺を元の格子の直線へ戻すこともできる。よって圧縮盤の到達性と実際の到達性が一致する。

## 計算量・制約

障害物 $B$ 個、残す異なる行数・列数を $R,C$ とする。時間 $O(B\log(B+2)+RC)$、領域 $O(B+RC)$。Lには比例しない。
