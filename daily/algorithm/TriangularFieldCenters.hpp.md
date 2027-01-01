---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_40.cpp
    title: tests/sequence_grid2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_40_samples.cpp
    title: tests/sequence_grid2_40_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TriangularFieldCenters.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriangularFieldCenters.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TriangularFieldCenters.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TriangularFieldCenters.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriangularFieldCenters.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <cmath>\n\
    namespace eez::daily::board {\nstruct TriangleFieldCenter {\n  long double x,\
    \ y;\n};\ninline TriangleFieldCenter triangular_field_center(std::uint32_t id)\
    \ {\n  std::uint64_t lo = 0, hi = 65536;\n  while (lo + 1 < hi) {\n    auto m\
    \ = (lo + hi) / 2;\n    if (m * m <= id) {\n      lo = m;\n    } else {\n    \
    \  hi = m;\n    }\n  }\n  auto r = static_cast<std::int64_t>(lo), c = std::int64_t(id\
    \ - lo * lo);\n  return {(c - r) / 2.L, (r + (c % 2 ? 1.L / 3 : 2.L / 3)) * std::sqrt(3.L)\
    \ / 2};\n}\ninline long double triangular_field_distance(std::uint32_t i, std::uint32_t\
    \ j) {\n  auto a = triangular_field_center(i), b = triangular_field_center(j);\n\
    \  return std::hypot(a.x - b.x, a.y - b.y);\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TriangularFieldCenters.hpp
  requiredBy:
  - tests/sequence_grid2_40_samples.cpp
  - tests/sequence_grid2_40.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TriangularFieldCenters.hpp
layout: document
title: "\u4E09\u89D2\u5F62\u30BF\u30A4\u30EB\u306E\u884C\u512A\u5148\u901A\u756A\u304B\
  \u3089\u91CD\u5FC3\u3068\u91CD\u5FC3\u9593\u8DDD\u96E2\u3092\u6C42\u3081\u308B"
---

単位正三角形を上から1,3,5,…枚ずつ左右対称に並べ、各段を左から番号付けする。二つの番号に対応するタイル重心の座標と直線距離を求める。

## API

`triangular_field_center(id),triangular_field_distance(i,j)`。0始まり。原点は最上段の上頂点、y下向き。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TriangularFieldCenters.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(std::abs(triangular_field_distance(9,10)-1/std::sqrt(3.0L))<1e-10L);
}
~~~
{% endraw %}

## 正当性

第r段までのタイル数が平方数なので、番号はr²から(r+1)²−1。横は半辺刻み、重心の高さは偶数列で三角形高さの2/3、奇数列で1/3だけ段の上端から下にある。

## 計算量・制約

32bit非負整数IDに対し整数二分探索で時間 $O(\log(\mathrm{ID}+2))$、空間 $O(1)$。
