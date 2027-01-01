---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_44.cpp
    title: tests/sequence_grid2_44.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_44_samples.cpp
    title: tests/sequence_grid2_44_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RegularPolygonAxisBox.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RegularPolygonAxisBox.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RegularPolygonAxisBox.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RegularPolygonAxisBox.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RegularPolygonAxisBox.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <cmath>\n\n\
    namespace eez::daily::board {\nstruct RegularBoxPoint {\n  long double x, y;\n\
    };\nstruct RegularAxisBox {\n  long double xmin, xmax, ymin, ymax;\n  long double\
    \ area() const { return (xmax - xmin) * (ymax - ymin); }\n};\ninline RegularAxisBox\
    \ regular_polygon_axis_box(int n, RegularBoxPoint a, RegularBoxPoint b,\n    \
    \                                           RegularBoxPoint c) {\n  if (n < 3)\
    \ {\n    throw std::invalid_argument(\"polygon size\");\n  }\n  long double u\
    \ = b.x - a.x, v = b.y - a.y, s = c.x - a.x, t = c.y - a.y, det = 2 * (u * t -\
    \ v * s);\n  if (det == 0) {\n    throw std::invalid_argument(\"noncollinear vertices\"\
    );\n  }\n  long double f = u * u + v * v, g = s * s + t * t, ox = (f * t - v *\
    \ g) / det,\n              oy = (u * g - f * s) / det;\n  RegularAxisBox z{a.x,\
    \ a.x, a.y, a.y};\n  for (int i = 1; i < n; ++i) {\n    auto theta = 2 * std::acos(-1.L)\
    \ * i / n, si = std::sin(theta), co = std::cos(theta),\n         x = a.x + ox\
    \ - ox * co + oy * si, y = a.y + oy - ox * si - oy * co;\n    z.xmin = std::min(z.xmin,\
    \ x);\n    z.xmax = std::max(z.xmax, x);\n    z.ymin = std::min(z.ymin, y);\n\
    \    z.ymax = std::max(z.ymax, y);\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RegularPolygonAxisBox.hpp
  requiredBy:
  - tests/sequence_grid2_44_samples.cpp
  - tests/sequence_grid2_44.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RegularPolygonAxisBox.hpp
layout: document
title: "\u6B63\u591A\u89D2\u5F62\u306E3\u9802\u70B9\u304B\u3089\u6700\u5C0F\u306E\u8EF8\
  \u5E73\u884C\u5916\u67A0\u3092\u6C42\u3081\u308B"
---

同じ正N角形の3頂点を、頂点順や連続性を仮定せず与える。全頂点を含む最小軸平行長方形を求める。

## API

`regular_polygon_axis_box(n,a,b,c)`。異なる非共線3頂点が同じ正N角形に属することを仮定。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RegularPolygonAxisBox.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=regular_polygon_axis_box(4,{1,0},{0,1},{-1,0});assert(std::abs(z.area()-4)<1e-10L);
}
~~~
{% endraw %}

## 正当性

二本の垂直二等分線で外心が一意。第一頂点を外心の回りに等角回転して全頂点を列挙し、x,yの極値を取る。

## 計算量・制約

時間 $O(N)$、空間 $O(1)$。
