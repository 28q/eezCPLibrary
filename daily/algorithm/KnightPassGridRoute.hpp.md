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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/KnightPassGridRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightPassGridRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/KnightPassGridRoute.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/KnightPassGridRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightPassGridRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int knight_pass_grid_route(const Bits &a, Cell s, Cell t, int k) {\n\
    \  auto [h, w] = detail::bits(a);\n  for (auto [r, c] : {s, t}) {\n    if (r <\
    \ 0 || r >= h || c < 0 || c >= w || a[r][c] == '1') {\n      throw std::invalid_argument(\"\
    endpoint\");\n    }\n  }\n  if (k < 0) {\n    throw std::invalid_argument(\"negative\
    \ knight budget\");\n  }\n  int n = h * w;\n  k = std::min(k, n - 1);\n  if (std::int64_t(n)\
    \ * (k + 1) > 20000000) {\n    throw std::length_error(\"states\");\n  }\n  int\
    \ src = s.r * w + s.c, dst = t.r * w + t.c;\n  std::vector<int> dist(n * (k +\
    \ 1), -1), q{src};\n  dist[src] = 0;\n  constexpr int dy[] = {-1, 0, 1, 0, -2,\
    \ -2, -1, -1, 1, 1, 2, 2},\n                dx[] = {0, 1, 0, -1, -1, 1, -2, 2,\
    \ -2, 2, -1, 1};\n  for (std::size_t z = 0; z < q.size(); ++z) {\n    int u =\
    \ q[z], i = u % n, used = u / n;\n    if (i == dst) {\n      return dist[u];\n\
    \    }\n    for (int d = 0; d < (used == k ? 4 : 12); ++d) {\n      int y = i\
    \ / w + dy[d], x = i % w + dx[d];\n      if (y < 0 || y >= h || x < 0 || x >=\
    \ w || a[y][x] == '1') {\n        continue;\n      }\n      int j = (used + (d\
    \ >= 4)) * n + y * w + x;\n      if (dist[j] < 0) {\n        dist[j] = dist[u]\
    \ + 1;\n        q.push_back(j);\n      }\n    }\n  }\n  return -1;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/KnightPassGridRoute.hpp
  requiredBy:
  - tests/sequence_grid2_24.cpp
  - tests/sequence_grid2_24_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/KnightPassGridRoute.hpp
layout: document
title: "\u6709\u9650\u679A\u306E\u30CA\u30A4\u30C8\u79FB\u52D5\u5238\u3068\u56DB\u8FD1\
  \u508D\u6B69\u884C\u3067\u6700\u77ED\u8DDD\u96E2\u3092\u6C42\u3081\u308B"
---

壁を避けて上下左右に歩くほか、通過中の壁を飛び越すナイト移動を高々 K 回だけ使える。指定した二点間の最少手数を求める。

## API

`knight_pass_grid_route(walls,start,goal,k)`。1は壁。始点・終点は通行可能とする。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KnightPassGridRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(knight_pass_grid_route({"010","100"},{0,0},{1,2},1)==1);
}
~~~
{% endraw %}

## 正当性

マスと使用券枚数を状態とする。歩行遷移は枚数を保ち、跳躍は一枚消費する。全辺一手なので幅優先探索で最短手数が決まる。マスを再訪する最短路は閉路を除去でき、券をマス数より多く持つ必要はない。

## 計算量・制約

$S=HW,\ K\leftarrow\min(K,S-1)$ として時間・空間 $O(S(K+1))$。状態数は2,000万以下。
