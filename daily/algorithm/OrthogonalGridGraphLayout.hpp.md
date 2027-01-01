---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_33.cpp
    title: tests/sequence_grid2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_33_samples.cpp
    title: tests/sequence_grid2_33_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrthogonalGridGraphLayout.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrthogonalGridGraphLayout.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrthogonalGridGraphLayout.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OrthogonalGridGraphLayout.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrthogonalGridGraphLayout.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <set>\nnamespace\
    \ eez::daily::board {\ninline std::optional<Matrix>\northogonal_grid_graph_layout(int\
    \ n, const std::vector<std::pair<int, int>> &edges) {\n  if (n < 1) {\n    throw\
    \ std::invalid_argument(\"vertex count\");\n  }\n  std::vector<std::vector<int>>\
    \ adj(n);\n  std::set<std::pair<int, int>> unique;\n  for (auto [u, v] : edges)\
    \ {\n    if (u < 0 || v < 0 || u >= n || v >= n || u == v) {\n      return {};\n\
    \    }\n    if (u > v) {\n      std::swap(u, v);\n    }\n    if (!unique.emplace(u,\
    \ v).second) {\n      return {};\n    }\n    adj[u].push_back(v);\n    adj[v].push_back(u);\n\
    \  }\n  if (n == 1) {\n    return Matrix{{0}};\n  }\n  int a = 0;\n  for (int\
    \ i = 0; i < n; ++i) {\n    if (adj[i].empty() || adj[i].size() > 4) {\n     \
    \ return {};\n    }\n    if (adj[i].size() < adj[a].size()) {\n      a = i;\n\
    \    }\n  }\n  auto bfs = [&](int s) {\n    std::vector<int> d(n, -1), q{s};\n\
    \    d[s] = 0;\n    for (std::size_t t = 0; t < q.size(); ++t) {\n      for (int\
    \ x : adj[q[t]]) {\n        if (d[x] < 0) {\n          d[x] = d[q[t]] + 1;\n \
    \         q.push_back(x);\n        }\n      }\n    }\n    return d;\n  };\n  auto\
    \ d = bfs(a);\n  if (std::find(d.begin(), d.end(), -1) != d.end()) {\n    return\
    \ {};\n  }\n  int w = 1;\n  std::vector<int> e;\n  if (adj[a].size() != 1) {\n\
    \    if (adj[a].size() != 2) {\n      return {};\n    }\n    int b = -1;\n   \
    \ for (int i = 0; i < n; ++i) {\n      if (i != a && adj[i].size() == 2 && (b\
    \ < 0 || d[i] < d[b])) {\n        b = i;\n      }\n    }\n    if (b < 0) {\n \
    \     return {};\n    }\n    w = d[b] + 1;\n    e = bfs(b);\n  }\n  if (n % w)\
    \ {\n    return {};\n  }\n  int h = n / w;\n  if (std::int64_t(h) * (w - 1) +\
    \ std::int64_t(w) * (h - 1) != std::int64_t(edges.size())) {\n    return {};\n\
    \  }\n  Matrix layout(h, std::vector<int>(w, -1));\n  std::vector<Cell> pt(n);\n\
    \  for (int i = 0; i < n; ++i) {\n    std::int64_t u = w == 1 ? 2LL * d[i] : std::int64_t(d[i])\
    \ + e[i] - (w - 1);\n    if (u < 0 || u % 2) {\n      return {};\n    }\n    int\
    \ r = int(u / 2), c = d[i] - r;\n    if (r >= h || c < 0 || c >= w || layout[r][c]\
    \ >= 0) {\n      return {};\n    }\n    layout[r][c] = i;\n    pt[i] = {r, c};\n\
    \  }\n  for (auto [i, j] : edges) {\n    if (std::abs(pt[i].r - pt[j].r) + std::abs(pt[i].c\
    \ - pt[j].c) != 1) {\n      return {};\n    }\n  }\n  return layout;\n}\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrthogonalGridGraphLayout.hpp
  requiredBy:
  - tests/sequence_grid2_33_samples.cpp
  - tests/sequence_grid2_33.cpp
  timestamp: '2026-12-27 18:25:08+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrthogonalGridGraphLayout.hpp
layout: document
title: "\u4E0E\u3048\u3089\u308C\u305F\u96A3\u63A5\u95A2\u4FC2\u304C\u904E\u4E0D\u8DB3\
  \u306A\u304F\u9577\u65B9\u5F62\u683C\u5B50\u306B\u306A\u308B\u914D\u7F6E\u3092\u6C42\
  \u3081\u308B"
---

無向単純グラフの頂点を一度ずつ置く長方形で、上下左右に隣接する頂点対が入力の辺とちょうど一致するものを求める。

## API

`orthogonal_grid_graph_layout(n,edges)`。辺は0始まり。回転・反転の一意性は要求しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrthogonalGridGraphLayout.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=orthogonal_grid_graph_layout(4,{{0,1},{0,2},{1,3},{2,3}}); assert(p && p->size()==2 && p->front().size()==2);
}
~~~
{% endraw %}

## 正当性

二次元なら隅の次数は2。隅Aから最も近い別の隅Bは一辺の両端であり、幅 W=d(A,B)+1。任意頂点の両隅からの距離和・差で行列座標が一意に決まる。一列なら次数1の端からの距離を使う。最後に全座標の一意性、隣接の向きと辺数を検査し、格子でない入力を誤認しない。

## 計算量・制約

時間 $O((N+M)\log(M+2))$、空間 $O(N+M)$。
