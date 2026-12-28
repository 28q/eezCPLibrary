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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NestedCircularOrbits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedCircularOrbits.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NestedCircularOrbits.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NestedCircularOrbits.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NestedCircularOrbits.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <complex>\n\
    #include <cmath>\n\nnamespace eez::daily::board {\nstruct CircularOrbit {\n  int\
    \ radius;\n  std::int64_t period;\n};\ninline std::vector<std::complex<long double>>\n\
    nested_circular_orbits(const std::vector<CircularOrbit> &o, std::int64_t t) {\n\
    \  std::complex<long double> p{};\n  std::vector<std::complex<long double>> out;\n\
    \  out.reserve(o.size());\n  for (auto z : o) {\n    if (z.radius < 0 || z.period\
    \ <= 0) {\n      throw std::invalid_argument(\"orbit\");\n    }\n    auto a =\
    \ 2 * std::acos(-1.L) * (static_cast<long double>(t % z.period) / z.period);\n\
    \    p += std::polar(static_cast<long double>(z.radius), a);\n    out.push_back(p);\n\
    \  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NestedCircularOrbits.hpp
  requiredBy:
  - tests/sequence_grid2_48_samples.cpp
  - tests/sequence_grid2_48.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NestedCircularOrbits.hpp
layout: document
title: "\u5165\u308C\u5B50\u306E\u5186\u8ECC\u9053\u3092\u6301\u3064\u5168\u3066\u306E\
  \u5929\u4F53\u306E\u4F4D\u7F6E\u3092\u6642\u523B\u3054\u3068\u306B\u6C42\u3081\u308B"
---

親の中心を回る子、その子を回る孫、という円軌道の列を与える。時刻0に各半径が正のx方向を向くとき、指定時刻で各天体の絶対座標を求める。

## API

`nested_circular_orbits(orbits,time)`。半径、正の周期は整数。逆の時刻も可。全軌道の角速度は固定座標系基準。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NestedCircularOrbits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto v=nested_circular_orbits({{2,4},{1,2}},2);assert(std::abs(v.back().real()+1)<1e-9L);
}
~~~
{% endraw %}

## 正当性

各相対位置は半径に回転角2π(T mod 周期)/周期の単位ベクトルを掛けたもの。木が鎖なので、根からの位置はこれらの累積和。

## 計算量・制約

天体数 $N$ に対し時間・出力空間 $O(N)$。
