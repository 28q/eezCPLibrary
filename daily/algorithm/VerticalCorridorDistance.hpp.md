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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/VerticalCorridorDistance.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VerticalCorridorDistance.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/VerticalCorridorDistance.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/VerticalCorridorDistance.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VerticalCorridorDistance.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass VerticalCorridorDistance {\n  using I = std::int64_t;\n  struct Node\
    \ {\n    int l = 0, r = 0;\n    I cost = 0;\n    bool fixed = false, empty = true;\n\
    \  };\n  std::vector<std::pair<int, int>> bounds;\n  int base = 1;\n  std::vector<Node>\
    \ seg;\n  static Node open(int l, int r) { return {l, r, 0, false, false}; }\n\
    \  static I gap(int x, int y) { return x > y ? I(x) - y : I(y) - x; }\n  static\
    \ Node join(Node a, Node b) {\n    if (a.empty) {\n      return b;\n    }\n  \
    \  if (b.empty) {\n      return a;\n    }\n    if (a.fixed && b.fixed) {\n   \
    \   return {a.l, b.r, a.cost + b.cost + gap(a.r, b.l), true, false};\n    }\n\
    \    if (a.fixed) {\n      int end = std::clamp(a.r, b.l, b.r);\n      return\
    \ {a.l, end, a.cost + gap(a.r, end), true, false};\n    }\n    if (b.fixed) {\n\
    \      int start = std::clamp(b.l, a.l, a.r);\n      return {start, b.r, b.cost\
    \ + gap(b.l, start), true, false};\n    }\n    int lo = std::max(a.l, b.l), hi\
    \ = std::min(a.r, b.r);\n    if (lo <= hi) {\n      return open(lo, hi);\n   \
    \ }\n    int x = a.r < b.l ? a.r : a.l, y = a.r < b.l ? b.l : b.r;\n    return\
    \ {x, y, gap(x, y), true, false};\n  }\n\npublic:\n  explicit VerticalCorridorDistance(std::vector<std::pair<int,\
    \ int>> a) : bounds(std::move(a)) {\n    if (bounds.size() > (1u << 26)) {\n \
    \     throw std::length_error(\"corridor size\");\n    }\n    int n = int(bounds.size());\n\
    \    while (base < n) {\n      base *= 2;\n    }\n    seg.resize(2 * base);\n\
    \    for (int i = 0; i < n; ++i) {\n      auto [l, r] = bounds[i];\n      if (l\
    \ > r || (i && (l > bounds[i - 1].second || r < bounds[i - 1].first))) {\n   \
    \     throw std::invalid_argument(\"disjoint corridor\");\n      }\n      seg[base\
    \ + i] = open(l, r);\n    }\n    for (int i = base - 1; i > 0; --i) {\n      seg[i]\
    \ = join(seg[2 * i], seg[2 * i + 1]);\n    }\n  }\n  I distance(int l, int y,\
    \ int r, int z) const {\n    for (auto [i, v] : {std::pair{l, y}, std::pair{r,\
    \ z}}) {\n      if (i < 0 || i >= int(bounds.size()) || v < bounds[i].first ||\
    \ v > bounds[i].second) {\n        throw std::invalid_argument(\"endpoint\");\n\
    \      }\n    }\n    if (l > r) {\n      std::swap(l, r);\n      std::swap(y,\
    \ z);\n    }\n    I dx = r - l;\n    Node A = open(y, y), B = open(z, z);\n  \
    \  for (l += base, r += base + 1; l < r; l /= 2, r /= 2) {\n      if (l & 1) {\n\
    \        A = join(A, seg[l++]);\n      }\n      if (r & 1) {\n        B = join(seg[--r],\
    \ B);\n      }\n    }\n    return dx + join(A, B).cost;\n  }\n};\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/VerticalCorridorDistance.hpp
  requiredBy:
  - tests/sequence_grid2_24.cpp
  - tests/sequence_grid2_24_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/VerticalCorridorDistance.hpp
layout: document
title: "\u5217\u3054\u3068\u306E\u901A\u884C\u53EF\u80FD\u306A\u9AD8\u3055\u533A\u9593\
  \u304B\u3089\u4E8C\u70B9\u9593\u8DDD\u96E2\u3092\u5F15\u304F"
---

列ごとに通れる整数高さの閉区間があり、隣同士の区間は交わる。上下左右に一歩ずつ進むとき、指定した二点間の最短距離を繰り返し求める。

## API

`VerticalCorridorDistance index(intervals); index.distance(column1, height1, column2, height2)`。高さは int、結果は int64。区間外の端点は例外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/VerticalCorridorDistance.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    VerticalCorridorDistance index({{0,4},{2,2},{0,5}});
    assert(index.distance(2,4,0,0)==6);
}
~~~
{% endraw %}

## 正当性

余分な左右往復は取り除ける。連続する高さ制限の共通部分が空でなければ、その区間を一度通る条件に縮約できる。共通部分が切れるところでは左右区間の最も近い端点を通るのが最適なので、最適入口・出口とその間の固定移動量に縮約する。これらを順序を保って結合し、最後に水平距離を加える。

## 計算量・制約

前処理時間・空間 $O(N)$。問い合わせ $O(\log N)$。
