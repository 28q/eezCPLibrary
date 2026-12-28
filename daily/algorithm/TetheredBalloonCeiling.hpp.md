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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TetheredBalloonCeiling.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TetheredBalloonCeiling.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/TetheredBalloonCeiling.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/TetheredBalloonCeiling.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TetheredBalloonCeiling.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <cmath>\n\n\
    namespace eez::daily::board {\nstruct BalloonAnchor {\n  int x, y, length;\n};\n\
    struct BalloonCeiling {\n  long double x, y, height;\n};\ninline std::optional<BalloonCeiling>\
    \ tethered_balloon_ceiling(const std::vector<BalloonAnchor> &a) {\n  using F =\
    \ long double;\n  if (a.empty()) {\n    throw std::invalid_argument(\"no tethers\"\
    );\n  }\n  for (auto c : a) {\n    if (std::abs(std::int64_t(c.x)) > 1000000 ||\
    \ std::abs(std::int64_t(c.y)) > 1000000 ||\n        c.length < 0 || c.length >\
    \ 1000000) {\n      throw std::out_of_range(\"tether\");\n    }\n  }\n  F best\
    \ = -std::numeric_limits<F>::infinity(), bx = 0, by = 0;\n  auto sq = [](F t)\
    \ { return t * t; };\n  auto check = [&](F x, F y) {\n    F z = std::numeric_limits<F>::infinity();\n\
    \    for (auto c : a) {\n      z = std::min(z, sq(c.length) - sq(x - c.x) - sq(y\
    \ - c.y));\n    }\n    if (z > best) {\n      best = z;\n      bx = x;\n     \
    \ by = y;\n    }\n  };\n  for (std::size_t i = 0; i < a.size(); ++i) {\n    auto\
    \ p = a[i];\n    check(p.x, p.y);\n    for (std::size_t j = 0; j < i; ++j) {\n\
    \      auto q = a[j];\n      F x = q.x - p.x, y = q.y - p.y, s = x * x + y * y;\n\
    \      if (s == 0) {\n        continue;\n      }\n      F d = (sq(p.length) -\
    \ sq(q.length) + s) / 2;\n      check(p.x + x * d / s, p.y + y * d / s);\n   \
    \   for (std::size_t k = 0; k < j; ++k) {\n        F u = a[k].x - p.x, v = a[k].y\
    \ - p.y, det = x * v - y * u;\n        if (det == 0) {\n          continue;\n\
    \        }\n        F e = (sq(p.length) - sq(a[k].length) + u * u + v * v) / 2;\n\
    \        check(p.x + (d * v - e * y) / det, p.y + (x * e - u * d) / det);\n  \
    \    }\n    }\n  }\n  F scale = 1;\n  for (auto c : a) {\n    scale = std::max(scale,\
    \ sq(c.length));\n  }\n  if (best < -64 * std::numeric_limits<F>::epsilon() *\
    \ scale) {\n    return {};\n  }\n  return BalloonCeiling{bx, by, std::sqrt(std::max(F(0),\
    \ best))};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/TetheredBalloonCeiling.hpp
  requiredBy:
  - tests/sequence_grid2_27.cpp
  - tests/sequence_grid2_27_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TetheredBalloonCeiling.hpp
layout: document
title: "\u5730\u9762\u306E\u8907\u6570\u306E\u7DB1\u3067\u3064\u306A\u304C\u308C\u305F\
  \u6C17\u7403\u306E\u6700\u5927\u9AD8\u5EA6\u3068\u6C34\u5E73\u4F4D\u7F6E\u3092\u6C42\
  \u3081\u308B"
---

平面上の固定点と綱の長さに対し、どの固定点からの三次元距離も綱の長さ以下となる気球の最大高度とその水平位置を求める。

## API

`tethered_balloon_ceiling(anchors)`。各要素はx,y,綱長。座標は整数±100万、綱長0..100万。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/TetheredBalloonCeiling.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=tethered_balloon_ceiling({{0,0,5},{6,0,5}});assert(z&&std::abs(z->height-4)<1e-9L);
}
~~~
{% endraw %}

## 正当性

水平位置pでの許容高度の二乗は、各固定点cと長さLに対する L²−‖p−c‖² の最小値。最大点は最小値を与える固定点の凸包に含まれる（外なら全てへの距離を同時に縮められる）。平面では高々3個で足りる。1個なら固定点自身、2個なら結線と等値直線の交点、非共線3個なら二本の等値直線の交点を調べればよい。

## 計算量・制約

綱 $N$ 本について時間 $O(N^4)$、入力外の空間 $O(1)$。浮動小数近似。
