---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_39.cpp
    title: tests/sequence_grid2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_39_samples.cpp
    title: tests/sequence_grid2_39_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/BoxLatticeTriangleArea.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoxLatticeTriangleArea.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/BoxLatticeTriangleArea.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/BoxLatticeTriangleArea.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoxLatticeTriangleArea.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::optional<std::array<Cell, 3>> box_lattice_triangle_area(int\
    \ w, int h, std::int64_t a) {\n  if (w < 0 || h < 0 || a <= 0) {\n    throw std::invalid_argument(\"\
    bounds and positive area\");\n  }\n  if (a > std::int64_t(w) * h) {\n    return\
    \ {};\n  }\n  auto t = (a - 1) / w + 1;\n  return std::array<Cell, 3>{Cell{0,\
    \ 0}, Cell{1, w},\n                             Cell{static_cast<int>(t), static_cast<int>(w\
    \ * t - a)}};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/BoxLatticeTriangleArea.hpp
  requiredBy:
  - tests/sequence_grid2_39_samples.cpp
  - tests/sequence_grid2_39.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/BoxLatticeTriangleArea.hpp
layout: document
title: "\u9577\u65B9\u5F62\u5185\u306B\u6307\u5B9A\u306E\u9762\u7A4D\u3092\u3082\u3064\
  \u683C\u5B50\u4E09\u89D2\u5F62\u3092\u69CB\u6210\u3059\u308B"
---

横幅W・高さHの閉長方形に含まれる三つの格子点を選び、三角形の面積の二倍を正整数Aに一致させる。

## API

`box_lattice_triangle_area(w,h,a)`。戻り値の `Cell` は行y、列x。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/BoxLatticeTriangleArea.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=box_lattice_triangle_area(5,3,13); assert(v && (*v)[2].c==2 && (*v)[2].r==3);
}
~~~
{% endraw %}

## 正当性

有向二倍面積は各頂点の各座標について一次なので極値は箱の隅で取り、最大はWH。A≤WHなら t=⌈A/W⌉ とし、(0,0),(W,1),(Wt−A,t) の行列式がAになる。

## 計算量・制約

時間・空間 $O(1)$。辺長は非負の32bit整数、二倍面積は64bit整数。
