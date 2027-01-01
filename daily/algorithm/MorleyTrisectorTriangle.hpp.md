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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MorleyTrisectorTriangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MorleyTrisectorTriangle.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MorleyTrisectorTriangle.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MorleyTrisectorTriangle.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MorleyTrisectorTriangle.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <complex>\n\
    #include <array>\n#include <cmath>\n\nnamespace eez::daily::board {\nusing MorleyPoint\
    \ = std::complex<long double>;\ninline std::array<MorleyPoint, 3> morley_trisector_triangle(MorleyPoint\
    \ a, MorleyPoint b,\n                                                        \
    \    MorleyPoint c) {\n  auto cross = [](MorleyPoint u, MorleyPoint v) { return\
    \ std::imag(std::conj(u) * v); };\n  if (cross(b - a, c - a) == 0) {\n    throw\
    \ std::invalid_argument(\"degenerate triangle\");\n  }\n  auto point = [&](MorleyPoint\
    \ p, MorleyPoint q, MorleyPoint r) {\n    auto u = q - p, v = p - q;\n    u *=\
    \ std::polar(1.L, std::arg((r - p) / u) / 3);\n    v *= std::polar(1.L, std::arg((r\
    \ - q) / v) / 3);\n    return p + u * (cross(q - p, v) / cross(u, v));\n  };\n\
    \  return {point(b, c, a), point(c, a, b), point(a, b, c)};\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MorleyTrisectorTriangle.hpp
  requiredBy:
  - tests/sequence_grid2_48.cpp
  - tests/sequence_grid2_48_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MorleyTrisectorTriangle.hpp
layout: document
title: "\u96A3\u308A\u5408\u3046\u5185\u89D2\u4E09\u7B49\u5206\u7DDA\u304B\u3089\u30E2\
  \u30FC\u30EA\u30FC\u306E\u6B63\u4E09\u89D2\u5F62\u3092\u69CB\u6210\u3059\u308B"
---

非退化な三角形ABCに対し、辺BC,CA,ABの各々に最も近い両端の内角三等分線の交点を順番に求める。

## API

`morley_trisector_triangle(a,b,c)`。時計・反時計どちらの頂点順も可。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MorleyTrisectorTriangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=morley_trisector_triangle({0,0},{1,0},{0,1});assert(std::abs(std::abs(a[0]-a[1])-std::abs(a[1]-a[2]))<1e-10L);
}
~~~
{% endraw %}

## 正当性

各辺端で、対象辺ベクトルから他辺への符号付き内角の1/3だけ回した半直線を得る。二半直線の交点を外積で決め、辺を巡回して3回繰り返す。

## 計算量・制約

時間・空間 $O(1)$。極端に平らな三角形では数値誤差に注意。
