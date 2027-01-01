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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RigidSegmentMotion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RigidSegmentMotion.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RigidSegmentMotion.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RigidSegmentMotion.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RigidSegmentMotion.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <complex>\n\
    #include <cmath>\n\nnamespace eez::daily::board {\nusing MotionPoint = std::complex<long\
    \ double>;\nenum class SegmentMotionKind { stationary, translate, rotate };\n\
    struct RigidSegmentTransform {\n  SegmentMotionKind kind;\n  MotionPoint parameter;\n\
    \  long double degrees;\n};\ninline RigidSegmentTransform rigid_segment_motion(MotionPoint\
    \ a, MotionPoint b, MotionPoint A,\n                                         \
    \         MotionPoint B, long double eps = 1e-7L) {\n  auto u = b - a, v = B -\
    \ A;\n  if (!(eps >= 0) || std::abs(u) <= eps || std::abs(v) <= eps ||\n     \
    \ std::abs(std::abs(u) - std::abs(v)) > eps * std::max(1.L, std::abs(u))) {\n\
    \    throw std::invalid_argument(\"same nonzero length\");\n  }\n  if (std::abs(u\
    \ - v) <= eps) {\n    if (std::abs(A - a) <= eps) {\n      return {SegmentMotionKind::stationary,\
    \ {0, 0}, 0};\n    }\n    return {SegmentMotionKind::translate, A - a, 0};\n \
    \ }\n  auto rot = v / u;\n  rot /= std::abs(rot);\n  auto center = (A - rot *\
    \ a) / (MotionPoint{1, 0} - rot);\n  long double deg = std::arg(rot) * 180 / std::acos(-1.L);\n\
    \  if (deg < 0) {\n    deg += 360;\n  }\n  return {SegmentMotionKind::rotate,\
    \ center, deg};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RigidSegmentMotion.hpp
  requiredBy:
  - tests/sequence_grid2_47.cpp
  - tests/sequence_grid2_47_samples.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RigidSegmentMotion.hpp
layout: document
title: "\u5BFE\u5FDC\u3059\u308B\u4E8C\u7AEF\u70B9\u304B\u3089\u5E73\u9762\u306E\u5E73\
  \u884C\u79FB\u52D5\u307E\u305F\u306F\u56DE\u8EE2\u4E2D\u5FC3\u3092\u6C7A\u5B9A\u3059\
  \u308B"
---

向き付き線分が同じ長さの線分へ向きを保つ剛体運動で移る。恒等・平行移動・回転を区別し、平行移動量または回転中心と角度を求める。

## API

`rigid_segment_motion(a,b,after_a,after_b,eps)`。非退化、長さが許容差で等しいこと。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RigidSegmentMotion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=rigid_segment_motion({0,0},{1,0},{1,1},{2,1});assert(z.kind==SegmentMotionKind::translate);
}
~~~
{% endraw %}

## 正当性

端点差の比から回転Rを決める。同方向なら両端共通の並進、そうでなければ中心pは(p−Rp)=a′−Raで一意。

## 計算量・制約

時間・空間 $O(1)$。小角回転の中心は数値的に悪条件。
