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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SingleDiskRopeRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleDiskRopeRoute.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SingleDiskRopeRoute.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleDiskRopeRoute.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleDiskRopeRoute.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <complex>\n\
    #include <cmath>\n\nnamespace eez::daily::board {\nusing RopePoint = std::complex<long\
    \ double>;\nstruct DiskRope {\n  long double length, arc;\n};\ninline DiskRope\
    \ single_disk_rope_route(RopePoint a, RopePoint b, RopePoint o, long double r)\
    \ {\n  a -= o;\n  b -= o;\n  auto da = std::abs(a), db = std::abs(b), line = std::abs(b\
    \ - a);\n  if (!std::isfinite(r) || r < 0 || da < r || db < r) {\n    throw std::invalid_argument(\"\
    outside disk\");\n  }\n  if (r == 0 || line == 0) {\n    return {line, 0};\n \
    \ }\n  auto x = b - a;\n  auto t = std::clamp(-std::real(a * std::conj(x)) / std::norm(x),\
    \ 0.L, 1.L);\n  if (std::abs(a + t * x) >= r) {\n    return {line, 0};\n  }\n\
    \  auto ac = [](long double z) { return std::acos(std::clamp(z, -1.L, 1.L)); };\n\
    \  auto phi = ac(std::real(a * std::conj(b)) / (da * db)),\n       arc = r * std::max(0.L,\
    \ phi - ac(r / da) - ac(r / db));\n  return {std::sqrt((da - r) * (da + r)) +\
    \ std::sqrt((db - r) * (db + r)) + arc, arc};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SingleDiskRopeRoute.hpp
  requiredBy:
  - tests/sequence_grid2_47.cpp
  - tests/sequence_grid2_47_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SingleDiskRopeRoute.hpp
layout: document
title: "\u4E00\u3064\u306E\u5186\u67F1\u3092\u6A2A\u5207\u3089\u306A\u3044\u4E8C\u70B9\
  \u9593\u306E\u6700\u77ED\u30ED\u30FC\u30D7\u9577\u3092\u6C42\u3081\u308B"
---

平面上の二点と円形の立入禁止領域を与える。境界に触れてよいが内部を通らずに二点を結ぶ最短経路長と、そのうち円弧の長さを求める。

## API

`single_disk_rope_route(a,b,center,radius)`。両端は円外または円周上。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SingleDiskRopeRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=single_disk_rope_route({-1,0},{1,0},{0,0},1);assert(std::abs(z.length-std::acos(-1.L))<1e-10L);
}
~~~
{% endraw %}

## 正当性

線分が円内部を通らなければ直線が最短。通る場合は両端からの接線2本と、その接点を結ぶ短い円弧からなる。中心から両端を見た小角から両接線の接点角を引く。

## 計算量・制約

時間・空間 $O(1)$。浮動小数近似。
