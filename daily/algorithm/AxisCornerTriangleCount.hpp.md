---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_27.cpp
    title: tests/sequence_grid2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_27_samples.cpp
    title: tests/sequence_grid2_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AxisCornerTriangleCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AxisCornerTriangleCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AxisCornerTriangleCount.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AxisCornerTriangleCount.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AxisCornerTriangleCount.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t axis_corner_triangle_count(const Bits &a) {\n  auto [h,\
    \ w] = detail::bits(a);\n  std::vector<int> R(h), C(w);\n  for (int r = 0; r <\
    \ h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if (a[r][c] == '1') {\n\
    \        ++R[r];\n        ++C[c];\n      }\n    }\n  }\n  std::int64_t ans = 0;\n\
    \  for (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      if\
    \ (a[r][c] == '1') {\n        ans += std::int64_t(R[r] - 1) * (C[c] - 1);\n  \
    \    }\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AxisCornerTriangleCount.hpp
  requiredBy:
  - tests/sequence_grid2_27.cpp
  - tests/sequence_grid2_27_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AxisCornerTriangleCount.hpp
layout: document
title: "\u5370\u4E09\u3064\u304B\u3089\u3067\u304D\u308B\u8EF8\u306B\u5E73\u884C\u306A\
  \u76F4\u89D2\u4E09\u89D2\u5F62\u3092\u6570\u3048\u308B"
---

印のうち一つを直角の頂点、残り一つをその行上、もう一つを列上に選んでできる異なる直角三角形の数を求める。三点は隣接していなくてよい。

## API

`axis_corner_triangle_count(marks)`。1が印。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AxisCornerTriangleCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(axis_corner_triangle_count({"101","100","100"})==2);
}
~~~
{% endraw %}

## 正当性

各三角形の直角頂点は一意。その行の別の印とその列の別の印は独立に選べるので、両個数の積を直角頂点ごとに足す。

## 計算量・制約

時間 $O(HW)$、空間 $O(H+W)$。
