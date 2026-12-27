---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_30.cpp
    title: tests/sequence_grid2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_30_samples.cpp
    title: tests/sequence_grid2_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StackedFilledTriangles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedFilledTriangles.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/StackedFilledTriangles.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/StackedFilledTriangles.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StackedFilledTriangles.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int stacked_filled_triangles(const Bits &a, int k) {\n  auto [h, w]\
    \ = detail::bits(a);\n  if (k < 1 || h > 100 || w > 100) {\n    throw std::invalid_argument(\"\
    triangle stack\");\n  }\n  if (k > h || !h || !w) {\n    return 0;\n  }\n  std::vector<int>\
    \ height(h * w), prev(h * w), next(h * w);\n  for (int i = h * w - 1; i >= 0;\
    \ --i) {\n    if (a[i / w][i % w] == '1') {\n      int r = i / w, c = i % w;\n\
    \      height[i] = 1 + (r + 1 < h && c && c + 1 < w\n                        \
    \   ? std::min({height[i + w - 1], height[i + w], height[i + w + 1]})\n      \
    \                     : 0);\n      prev[i] = height[i] * height[i];\n    }\n \
    \ }\n  for (int t = 2; t <= k; ++t) {\n    int levels = std::bit_width(unsigned(w));\n\
    \    std::vector<std::vector<int>> rmq(levels, prev);\n    for (int j = 1; j <\
    \ levels; ++j) {\n      for (int r = 0; r < h; ++r) {\n        for (int c = 0;\
    \ c + (1 << j) <= w; ++c) {\n          rmq[j][r * w + c] =\n              std::max(rmq[j\
    \ - 1][r * w + c], rmq[j - 1][r * w + c + (1 << (j - 1))]);\n        }\n     \
    \ }\n    }\n    std::fill(next.begin(), next.end(), 0);\n    for (int i = 0; i\
    \ < h * w; ++i) {\n      int r = i / w, c = i % w;\n      for (int d = 1; d <=\
    \ height[i] && r + d < h; ++d) {\n        int l = c - d + 1, v = c + d - 1, j\
    \ = std::bit_width(unsigned(v - l + 1)) - 1,\n            base = (r + d) * w;\n\
    \        int best = std::max(rmq[j][base + l], rmq[j][base + v - (1 << j) + 1]);\n\
    \        if (best) {\n          next[i] = std::max(next[i], d * d + best);\n \
    \       }\n      }\n    }\n    prev.swap(next);\n  }\n  return *std::max_element(prev.begin(),\
    \ prev.end());\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/StackedFilledTriangles.hpp
  requiredBy:
  - tests/sequence_grid2_30.cpp
  - tests/sequence_grid2_30_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StackedFilledTriangles.hpp
layout: document
title: "\u571F\u53F0\u306B\u3064\u306A\u304C\u308B\u7DD1\u306E\u4E09\u89D2\u5F62\u3092\
  \u3061\u3087\u3046\u3069K\u6BB5\u7A4D\u3093\u3060\u6700\u5927\u9762\u7A4D"
---

二値盤で、下に向けて各段が2マスずつ広がる中身の埋まった三角形をK個縦に積む。直下の三角形の頂点を直上の底辺の真下に置くとき、覆える最大面積を求める。

## API

`stacked_filled_triangles(bits,k)`。高さ1も1段の三角形。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/StackedFilledTriangles.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(stacked_filled_triangles({"010","111","010"},2)==5);
}
~~~
{% endraw %}

## 正当性

各頂点で作れる三角形の最大高は次行3頂点の高さの最小に1を加えた値。最上三角形の高さを決めれば、次の頂点は底辺直下の連続列に限られ、残り段数のDP値の区間最大を足す。段ごとに横方向の区間最大表を前計算する。

## 計算量・制約

時間 $O(KHW(\min(H,W)+\log W))$、空間 $O(HW\log W)$。各辺100以下。
