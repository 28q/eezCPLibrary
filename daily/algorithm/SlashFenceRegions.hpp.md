---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_04.cpp
    title: tests/sequence_grid2_04.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_04_samples.cpp
    title: tests/sequence_grid2_04_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SlashFenceRegions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlashFenceRegions.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SlashFenceRegions.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SlashFenceRegions.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SlashFenceRegions.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int slash_fence_regions(const Bits &g) {\n  auto [h, w] = detail::shape(g);\n\
    \  if (!h || !w || h * w > std::numeric_limits<int>::max() / 4) {\n    throw std::invalid_argument(\"\
    dimensions\");\n  }\n  int count = 4 * h * w;\n  std::vector<int> parent(count,\
    \ -1);\n  auto root = [&](int a) {\n    while (parent[a] >= 0) {\n      if (parent[parent[a]]\
    \ >= 0) {\n        parent[a] = parent[parent[a]];\n      }\n      a = parent[a];\n\
    \    }\n    return a;\n  };\n  auto link = [&](int a, int b) {\n    a = root(a);\n\
    \    b = root(b);\n    if (a == b) {\n      return;\n    }\n    if (parent[a]\
    \ > parent[b]) {\n      std::swap(a, b);\n    }\n    parent[a] += parent[b];\n\
    \    parent[b] = a;\n    --count;\n  };\n  for (int i = 0; i < h; ++i) {\n   \
    \ for (int j = 0; j < w; ++j) {\n      int x = 4 * (i * w + j);\n      char ch\
    \ = g[i][j];\n      if (ch != ' ' && ch != '/' && ch != '\\\\') {\n        throw\
    \ std::invalid_argument(\"fence\");\n      }\n      if (ch != '/') {\n       \
    \ link(x, x + 1);\n        link(x + 2, x + 3);\n      }\n      if (ch != '\\\\\
    ') {\n        link(x, x + 3);\n        link(x + 1, x + 2);\n      }\n      if\
    \ (i) {\n        link(x, x - 4 * w + 2);\n      }\n      if (j) {\n        link(x\
    \ + 3, x - 4 + 1);\n      }\n    }\n  }\n  return count;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SlashFenceRegions.hpp
  requiredBy:
  - tests/sequence_grid2_04.cpp
  - tests/sequence_grid2_04_samples.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SlashFenceRegions.hpp
layout: document
title: "\u5347\u76EE\u306B\u5F15\u3044\u305F\u659C\u7DDA\u3067\u4ED5\u5207\u3089\u308C\
  \u308B\u9818\u57DF\u3092\u6570\u3048\u308B"
---

長方形の各セルに右上がりまたは右下がりの対角柵を1本まで設置したとき、長方形内がいくつの領域に分かれるかを求める。

## API

`slash_fence_regions(g)`。空白・スラッシュ・逆スラッシュの3種類。外枠を越えて移動できない。縦横正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SlashFenceRegions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(slash_fence_regions({"/ " ," /"})==3);
}
~~~
{% endraw %}

## 正当性

一セルを上・右・下・左の四つの三角形に分ける。セル内は柵の同じ側にある三角形をつなぎ、共有辺をまたぐ三角形同士もつなぐ。開領域は得られたグラフの連結成分と一致する。

## 計算量・制約

時間 $O(HW\,\alpha(HW))$、領域 $O(HW)$。内部の三角形数は int に収まること。
