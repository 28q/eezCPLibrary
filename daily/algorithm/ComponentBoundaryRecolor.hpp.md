---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_32.cpp
    title: tests/sequence_grid2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_32_samples.cpp
    title: tests/sequence_grid2_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ComponentBoundaryRecolor.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComponentBoundaryRecolor.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ComponentBoundaryRecolor.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ComponentBoundaryRecolor.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComponentBoundaryRecolor.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct RecoloredBorder {\n  Matrix colors;\n  std::vector<Cell> cells;\n\
    };\ninline RecoloredBorder component_boundary_recolor(const Matrix &a, Cell s,\
    \ int color) {\n  auto [h, w] = detail::shape(a);\n  if (s.r < 0 || s.c < 0 ||\
    \ s.r >= h || s.c >= w) {\n    throw std::invalid_argument(\"start\");\n  }\n\
    \  int target = a[s.r][s.c];\n  RecoloredBorder out{a, {}};\n  std::vector<Cell>\
    \ q{s};\n  std::vector<bool> seen(h * w);\n  seen[s.r * w + s.c] = true;\n  for\
    \ (std::size_t t = 0; t < q.size(); ++t) {\n    auto p = q[t];\n    bool border\
    \ = false;\n    for (int d = 0; d < 4; ++d) {\n      int r = p.r + detail::dr[d],\
    \ c = p.c + detail::dc[d];\n      if (r < 0 || c < 0 || r >= h || c >= w || a[r][c]\
    \ != target) {\n        border = true;\n        continue;\n      }\n      if (!seen[r\
    \ * w + c]) {\n        seen[r * w + c] = true;\n        q.push_back({r, c});\n\
    \      }\n    }\n    if (border) {\n      out.cells.push_back(p);\n      out.colors[p.r][p.c]\
    \ = color;\n    }\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ComponentBoundaryRecolor.hpp
  requiredBy:
  - tests/sequence_grid2_32_samples.cpp
  - tests/sequence_grid2_32.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ComponentBoundaryRecolor.hpp
layout: document
title: "\u6307\u5B9A\u3057\u305F\u540C\u8272\u6210\u5206\u306E\u5883\u754C\u30BB\u30EB\
  \u3060\u3051\u3092\u5225\u306E\u8272\u306B\u5857\u308B"
---

色の整数盤、始点と新色に対し、始点と同じ4近傍同色連結成分のうち、盤外か他成分に辺を接するマスだけを同時に新色に変える。

## API

`component_boundary_recolor(matrix,start,new_color)`。内部の穴に接する輪郭も境界。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ComponentBoundaryRecolor.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(3,std::vector<int>(3,1)); auto b=component_boundary_recolor(a,{1,1},4); assert(b.cells.size()==8 && b.colors[1][1]==1);
}
~~~
{% endraw %}

## 正当性

元盤を更新せずに始点と同色の成分をBFSする。この成分のセルが境界であることは、少なくとも一つの隣が盤外または異色であることに等しい。元の色に基づく判定後に出力盤だけを塗る。

## 計算量・制約

時間・空間ともに $O(HW)$。
