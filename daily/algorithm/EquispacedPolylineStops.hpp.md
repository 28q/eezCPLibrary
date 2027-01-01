---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_47.cpp
    title: tests/sequence_grid2_47.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_47_samples.cpp
    title: tests/sequence_grid2_47_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/EquispacedPolylineStops.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EquispacedPolylineStops.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/EquispacedPolylineStops.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/EquispacedPolylineStops.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EquispacedPolylineStops.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <complex>\n\
    #include <cmath>\n\nnamespace eez::daily::board {\nusing PolylineStop = std::complex<long\
    \ double>;\ninline std::vector<PolylineStop> equispaced_polyline_stops(const std::vector<PolylineStop>\
    \ &p,\n                                                           int k) {\n \
    \ if (p.empty() || k < 2) {\n    throw std::invalid_argument(\"path/count\");\n\
    \  }\n  std::vector<PolylineStop> a;\n  std::vector<long double> s;\n  for (auto\
    \ z : p) {\n    if (!std::isfinite(z.real()) || !std::isfinite(z.imag())) {\n\
    \      throw std::invalid_argument(\"finite coordinate\");\n    }\n    if (a.empty()\
    \ || a.back() != z) {\n      s.push_back(a.empty() ? 0 : s.back() + std::abs(z\
    \ - a.back()));\n      a.push_back(z);\n    }\n  }\n  std::vector<PolylineStop>\
    \ out(k, a.front());\n  if (a.size() == 1) {\n    return out;\n  }\n  std::size_t\
    \ j = 1;\n  for (int i = 1; i < k - 1; ++i) {\n    long double x = s.back() *\
    \ (static_cast<long double>(i) / (k - 1));\n    while (j + 1 < a.size() && s[j]\
    \ < x) {\n      ++j;\n    }\n    out[i] = a[j - 1] + (a[j] - a[j - 1]) * ((x -\
    \ s[j - 1]) / (s[j] - s[j - 1]));\n  }\n  out.back() = a.back();\n  return out;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/EquispacedPolylineStops.hpp
  requiredBy:
  - tests/sequence_grid2_47.cpp
  - tests/sequence_grid2_47_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/EquispacedPolylineStops.hpp
layout: document
title: "\u6298\u308C\u7DDA\u306B\u6CBF\u3046\u8DDD\u96E2\u3067\u4E21\u7AEF\u3092\u542B\
  \u3081\u3066\u7B49\u9593\u9694\u306E\u4F4D\u7F6E\u3092\u914D\u7F6E\u3059\u308B"
---

順序付きの道路頂点列と個数Kに対し、始点と終点を含め、道に沿った距離が等しいK個の位置を歩く順に求める。

## API

`equispaced_polyline_stops(points,k)`。k≥2、全長0なら全て始点。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/EquispacedPolylineStops.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=equispaced_polyline_stops({{0,0},{2,0},{2,2}},3);assert(std::abs(p[1]-std::complex<long double>(2,0))<1e-10L);
}
~~~
{% endraw %}

## 正当性

各区間の累積長を記録し、全長のi/(K−1)が属する区間を一方向に進める。区間内の残距離から線形補間すると正しい点になる。

## 計算量・制約

頂点数 $N$ に対し時間・空間 $O(N+K)$。
