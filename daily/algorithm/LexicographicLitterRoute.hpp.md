---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_24.cpp
    title: tests/sequence_grid2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_24_samples.cpp
    title: tests/sequence_grid2_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicLitterRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicLitterRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LexicographicLitterRoute.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LexicographicLitterRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LexicographicLitterRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <functional>\n\
    namespace eez::daily::board {\ninline std::optional<std::pair<int, int>> lexicographic_litter_route(const\
    \ Bits &a, Cell s,\n                                                         \
    \            Cell t) {\n  auto [h, w] = detail::shape(a);\n  for (auto &row :\
    \ a) {\n    for (char x : row) {\n      if (x != '.' && x != 'g' && x != '#')\
    \ {\n        throw std::invalid_argument(\"cell\");\n      }\n    }\n  }\n  for\
    \ (auto [r, c] : {s, t}) {\n    if (r < 0 || r >= h || c < 0 || c >= w || a[r][c]\
    \ == '#') {\n      throw std::invalid_argument(\"endpoint\");\n    }\n  }\n  using\
    \ P = std::pair<int, int>;\n  using Q = std::pair<P, int>;\n  std::vector<P> costs(h\
    \ * w), dist(h * w, P{std::numeric_limits<int>::max(), 0});\n  for (int r = 0;\
    \ r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (Cell{r, c} == s\
    \ || Cell{r, c} == t) {\n        continue;\n      }\n      auto &v = costs[r *\
    \ w + c];\n      if (a[r][c] == 'g') {\n        v.first = 1;\n      } else if\
    \ (a[r][c] == '.') {\n        for (int k = 0; k < 4; ++k) {\n          int y =\
    \ r + detail::dr[k], x = c + detail::dc[k];\n          if (y >= 0 && y < h &&\
    \ x >= 0 && x < w && a[y][x] == 'g') {\n            v.second = 1;\n          }\n\
    \        }\n      }\n    }\n  }\n  std::priority_queue<Q, std::vector<Q>, std::greater<Q>>\
    \ q;\n  int src = s.r * w + s.c, dst = t.r * w + t.c;\n  dist[src] = {0, 0};\n\
    \  q.push({{0, 0}, src});\n  while (!q.empty()) {\n    auto [v, i] = q.top();\n\
    \    q.pop();\n    if (v != dist[i]) {\n      continue;\n    }\n    if (i == dst)\
    \ {\n      return v;\n    }\n    for (int d = 0; d < 4; ++d) {\n      int y =\
    \ i / w + detail::dr[d], x = i % w + detail::dc[d];\n      if (y < 0 || y >= h\
    \ || x < 0 || x >= w || a[y][x] == '#') {\n        continue;\n      }\n      int\
    \ j = y * w + x;\n      P nd{v.first + costs[j].first, v.second + costs[j].second};\n\
    \      if (nd < dist[j]) {\n        dist[j] = nd;\n        q.push({nd, j});\n\
    \      }\n    }\n  }\n  return std::nullopt;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LexicographicLitterRoute.hpp
  requiredBy:
  - tests/sequence_grid2_24.cpp
  - tests/sequence_grid2_24_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LexicographicLitterRoute.hpp
layout: document
title: "\u6307\u5B9A\u30BB\u30EB\u306E\u901A\u904E\u6570\u3068\u305D\u306E\u96A3\u63A5\
  \u30BB\u30EB\u306E\u901A\u904E\u6570\u306E\u8F9E\u66F8\u9806\u6700\u77ED\u8DEF"
---

清潔な床・ごみ・壁からなる盤と始点・終点に対し、四近傍路で踏むごみ数をまず最小化し、同数ならごみの隣にある清潔な床の通過数を最小化する。両端は数えない。

## API

`lexicographic_litter_route(board,start,goal)`。床 .、ごみ g、壁 #。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LexicographicLitterRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=lexicographic_litter_route({".g."},{0,0},{0,2}); assert(p && p->first==1 && p->second==0);
}
~~~
{% endraw %}

## 正当性

移動先の状態に応じて非負の二成分重みを加える。辞書順は成分ごとの加算で保たれるので、ダイクストラ法で最小の組が確定する。

## 計算量・制約

$S=HW$ として時間 $O(S\log S)$、空間 $O(S)$。
