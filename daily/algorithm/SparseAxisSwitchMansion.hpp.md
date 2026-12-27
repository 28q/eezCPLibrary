---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_25.cpp
    title: tests/sequence_grid2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_25_samples.cpp
    title: tests/sequence_grid2_25_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SparseAxisSwitchMansion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseAxisSwitchMansion.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SparseAxisSwitchMansion.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseAxisSwitchMansion.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseAxisSwitchMansion.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <functional>\n\
    namespace eez::daily::board {\ninline std::int64_t sparse_axis_switch_mansion(int\
    \ h, int w, const std::vector<Cell> &sw) {\n  if (h < 1 || w < 1 || sw.size()\
    \ > 1000000) {\n    throw std::invalid_argument(\"dimensions\");\n  }\n  using\
    \ P = std::pair<int, int>;\n  using I = std::int64_t;\n  std::map<P, bool> m{{{0,\
    \ 0}, false}, {{h - 1, w - 1}, false}};\n  for (auto [r, c] : sw) {\n    if (r\
    \ < 0 || r >= h || c < 0 || c >= w) {\n      throw std::invalid_argument(\"switch\"\
    );\n    }\n    m[{r, c}] = true;\n  }\n  int n = m.size();\n  std::vector<std::vector<P>>\
    \ g(2 * n);\n  auto join = [&](int a, int b, int d) {\n    g[a].push_back({b,\
    \ d});\n    g[b].push_back({a, d});\n  };\n  std::map<int, P> prev;\n  int row\
    \ = -1, col = -1, i = 0;\n  for (auto [p, toggle] : m) {\n    auto [r, c] = p;\n\
    \    if (row == r) {\n      join(2 * (i - 1) + 1, 2 * i + 1, c - col);\n    }\n\
    \    if (auto j = prev.find(c); j != prev.end()) {\n      join(2 * j->second.first,\
    \ 2 * i, r - j->second.second);\n    }\n    if (toggle) {\n      join(2 * i, 2\
    \ * i + 1, 1);\n    }\n    prev[c] = {i, r};\n    row = r;\n    col = c;\n   \
    \ ++i;\n  }\n  using Q = std::pair<I, int>;\n  std::priority_queue<Q, std::vector<Q>,\
    \ std::greater<Q>> q;\n  std::vector<I> d(2 * n, std::numeric_limits<I>::max());\n\
    \  d[0] = 0;\n  q.push({0, 0});\n  while (!q.empty()) {\n    auto [v, j] = q.top();\n\
    \    q.pop();\n    if (v != d[j]) {\n      continue;\n    }\n    if (j / 2 ==\
    \ n - 1) {\n      return v;\n    }\n    for (auto [u, c] : g[j]) {\n      if (v\
    \ + c < d[u]) {\n        d[u] = v + c;\n        q.push({d[u], u});\n      }\n\
    \    }\n  }\n  return -1;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SparseAxisSwitchMansion.hpp
  requiredBy:
  - tests/sequence_grid2_25_samples.cpp
  - tests/sequence_grid2_25.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SparseAxisSwitchMansion.hpp
layout: document
title: "\u5168\u6249\u306E\u958B\u304F\u8EF8\u3092\u5207\u308A\u66FF\u3048\u3089\u308C\
  \u308B\u5DE8\u5927\u5C4B\u6577\u3092\u6700\u77ED\u3067\u629C\u3051\u308B"
---

格子内では縦か横の一方にだけ進める。指定した部屋だけで1手使って軸を交換できる。縦移動で左上から出発し右下へ着く最少手数を求める。

## API

`sparse_axis_switch_mansion(h,w,switches)`。一歩1手、スイッチ重複は一つと扱う。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SparseAxisSwitchMansion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(sparse_axis_switch_mansion(3,4,{{2,0}})==6);
}
~~~
{% endraw %}

## 正当性

曲がるのはスイッチ上だけである。同じ行・列の重要点を並べて隣同士を距離重みで結び、縦横別の二状態と軸交換辺を用意すれば一歩ずつの移動と同じ最短距離を得る。

## 計算量・制約

スイッチ数 $K$ に対して時間 $O((K+1)\log(K+2))$、空間 $O(K+1)$。
