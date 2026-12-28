---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_48.cpp
    title: tests/sequence_grid2_48.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_48_samples.cpp
    title: tests/sequence_grid2_48_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TangentCircleRingGaps.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TangentCircleRingGaps.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TangentCircleRingGaps.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TangentCircleRingGaps.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TangentCircleRingGaps.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <cmath>\n\n\
    namespace eez::daily::board {\nstruct CircleRingGaps {\n  long double radius,\
    \ center_area, rim_area;\n};\ninline CircleRingGaps tangent_circle_ring_gaps(long\
    \ double R, int n) {\n  if (!std::isfinite(R) || R < 0 || n < 1) {\n    throw\
    \ std::invalid_argument(\"radius/count\");\n  }\n  const long double pi = std::acos(-1.L);\n\
    \  if (n == 1) {\n    return {R, 0, 0};\n  }\n  if (n == 2) {\n    return {R /\
    \ 2, 0, pi * R * R / 2};\n  }\n  auto t = pi / n, s = std::sin(t), r = R * s /\
    \ (1 + s), d = R - r;\n  auto inner = n * (d * d * std::sin(2 * t) / 2 - r * r\
    \ * (pi / 2 - t));\n  return {r, inner, pi * (R * R - n * r * r) - inner};\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TangentCircleRingGaps.hpp
  requiredBy:
  - tests/sequence_grid2_48_samples.cpp
  - tests/sequence_grid2_48.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TangentCircleRingGaps.hpp
layout: document
title: "\u5186\u306E\u5185\u5074\u306B\u7B49\u5186\u306E\u74B0\u3092\u4F5C\u3063\u305F\
  \u3068\u304D\u306E\u534A\u5F84\u3068\u4E2D\u5FC3\u5074\u30FB\u5916\u5074\u306E\u3059\
  \u304D\u9593\u9762\u7A4D\u3092\u6C42\u3081\u308B"
---

半径Rの円に、隣同士が接し外周にも内接する同じ円を等間隔にN個配置する。小円の半径、小円に囲まれた部分と外周側に残る部分の面積を求める。

## API

`tangent_circle_ring_gaps(radius,n)`。N=1では同じ円を置く。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TangentCircleRingGaps.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=tangent_circle_ring_gaps(10,2);assert(z.radius==5&&z.center_area==0);
}
~~~
{% endraw %}

## 正当性

中心を結ぶ正N角形の半辺は(R−r) sin(π/N)=r。正多角形の面積からその内部にあるN個の扇形を引くと中央のすき間。全円から小円と中央の面積を引くと外側。

## 計算量・制約

時間・空間 $O(1)$。浮動小数近似。
