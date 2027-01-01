---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_11.cpp
    title: tests/sequence_grid2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_11_samples.cpp
    title: tests/sequence_grid2_11_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NumberedChessTour.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NumberedChessTour.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NumberedChessTour.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NumberedChessTour.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NumberedChessTour.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include <functional>\nnamespace eez::daily::board {\ninline std::pair<int, int>\
    \ numbered_chess_tour(const Matrix &a) {\n  auto [n, w] = detail::shape(a);\n\
    \  if (n < 1 || n > 10 || n != w) {\n    throw std::invalid_argument(\"square\
    \ size 1..10\");\n  }\n  int count = n * n;\n  std::vector<int> where(count, -1);\n\
    \  for (int i = 0; i < count; ++i) {\n    int k = a[i / n][i % n];\n    if (k\
    \ < 1 || k > count || where[k - 1] != -1) {\n      throw std::invalid_argument(\"\
    not numbered permutation\");\n    }\n    where[k - 1] = i;\n  }\n  std::vector<std::vector<int>>\
    \ adj(3 * count);\n  for (int i = 0; i < count; ++i) {\n    for (int j = 0; j\
    \ < count; ++j) {\n      if (i == j) {\n        continue;\n      }\n      int\
    \ dr = std::abs(i / n - j / n), dc = std::abs(i % n - j % n);\n      if (dr *\
    \ dc == 2) {\n        adj[3 * i].push_back(3 * j);\n      }\n      if (dr == dc)\
    \ {\n        adj[3 * i + 1].push_back(3 * j + 1);\n      }\n      if (!dr || !dc)\
    \ {\n        adj[3 * i + 2].push_back(3 * j + 2);\n      }\n    }\n  }\n  using\
    \ P = std::pair<int, int>;\n  constexpr P inf{1000000, 1000000};\n  std::array<P,\
    \ 3> carry{};\n  for (int k = 1; k < count; ++k) {\n    std::vector<P> dist(3\
    \ * count, inf);\n    using Item = std::pair<P, int>;\n    std::priority_queue<Item,\
    \ std::vector<Item>, std::greater<Item>> q;\n    for (int t = 0; t < 3; ++t) {\n\
    \      int v = 3 * where[k - 1] + t;\n      q.push({carry[t], v});\n      dist[v]\
    \ = carry[t];\n    }\n    while (!q.empty()) {\n      auto [p, v] = q.top();\n\
    \      q.pop();\n      if (p != dist[v]) {\n        continue;\n      }\n     \
    \ auto relax = [&](int u, int change) {\n        P b{p.first + 1, p.second + change};\n\
    \        if (b < dist[u]) {\n          dist[u] = b;\n          q.push({b, u});\n\
    \        }\n      };\n      for (int u : adj[v]) {\n        relax(u, 0);\n   \
    \   }\n      for (int t = 0; t < 3; ++t) {\n        if (t != v % 3) {\n      \
    \    relax(v / 3 * 3 + t, 1);\n        }\n      }\n    }\n    for (int t = 0;\
    \ t < 3; ++t) {\n      carry[t] = dist[3 * where[k] + t];\n    }\n  }\n  return\
    \ *std::min_element(carry.begin(), carry.end());\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NumberedChessTour.hpp
  requiredBy:
  - tests/sequence_grid2_11_samples.cpp
  - tests/sequence_grid2_11.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NumberedChessTour.hpp
layout: document
title: "\u99D2\u7A2E3\u7A2E\u985E\u306E\u79FB\u52D5\u30FB\u5207\u66FF\u3067\u9806\u5217\
  \u756A\u53F7\u9806\u306B\u8A2A\u554F\u3059\u308B\u8F9E\u66F8\u9806\u6700\u77ED\u8DEF"
---

1から N² までの番号が1個ずつ並ぶ正方形で、ナイト・ビショップ・ルークから初期駒を選び、番号順に全番号を訪れる。移動とその場の駒替えを各1手として、手数を最小化し、その範囲で駒替えを最小化する。

## API

`numbered_chess_tour(a)`。N≤10。未到達の大きい番号を先に通過しても回収したことにはならない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NumberedChessTour.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((numbered_chess_tour({{1,2},{4,3}})==std::pair{3,0}));
}
~~~
{% endraw %}

## 正当性

次の番号まで、現在位置と駒の種類の状態グラフを辞書順非負重みで探索する。次の番号に着いた3種類すべての最適費用を残して以後を続ける。これで目先だけの駒選択を固定せず、辞書順の最適性を保てる。

## 計算量・制約

時間 $O(N^5\log N)$、領域 $O(N^3)$。
