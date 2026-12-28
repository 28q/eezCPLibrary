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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CubeShadowOrientation.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CubeShadowOrientation.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CubeShadowOrientation.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CubeShadowOrientation.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CubeShadowOrientation.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    #include <cmath>\n\nnamespace eez::daily::board {\ninline std::array<std::array<long\
    \ double, 3>, 3> cube_shadow_orientation(long double area) {\n  auto rt2 = std::sqrt(2.L),\
    \ rt3 = std::sqrt(3.L);\n  if (!std::isfinite(area) || area < 1 || area > rt3)\
    \ {\n    throw std::invalid_argument(\"shadow area\");\n  }\n  long double z =\
    \ std::acos(-1.L) / 4, x = 0, lo = 0, hi = area <= rt2 ? z : std::atan(1 / rt2);\n\
    \  for (int i = 0; i < 80; ++i) {\n    auto t = (lo + hi) / 2;\n    auto s = area\
    \ <= rt2 ? std::cos(t) + std::sin(t) : rt2 * std::cos(t) + std::sin(t);\n    if\
    \ (s < area) {\n      lo = t;\n    } else {\n      hi = t;\n    }\n  }\n  if (area\
    \ <= rt2) {\n    z = (lo + hi) / 2;\n  } else {\n    x = (lo + hi) / 2;\n  }\n\
    \  auto cz = std::cos(z) / 2, sz = std::sin(z) / 2, cx = std::cos(x), sx = std::sin(x);\n\
    \  return {{{cz, sz * cx, sz * sx}, {-sz, cz * cx, cz * sx}, {0, -sx / 2, cx /\
    \ 2}}};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CubeShadowOrientation.hpp
  requiredBy:
  - tests/sequence_grid2_47_samples.cpp
  - tests/sequence_grid2_47.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CubeShadowOrientation.hpp
layout: document
title: "\u5358\u4F4D\u7ACB\u65B9\u4F53\u306E\u76F4\u4EA4\u6295\u5F71\u9762\u7A4D\u304C\
  \u6307\u5B9A\u5024\u306B\u306A\u308B\u5411\u304D\u3092\u69CB\u6210\u3059\u308B"
---

中心が原点の単位立方体と目標面積Aに対し、xz平面への直交影の面積がAになる三本の半軸を求める。

## API

`cube_shadow_orientation(area)`。1から√3まで。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CubeShadowOrientation.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=cube_shadow_orientation(1);assert(std::abs(a[0][0]-0.5L)<1e-9L);
}
~~~
{% endraw %}

## 正当性

単位立方体の直交投影面積は三軸単位ベクトルの鉛直成分の絶対値和。まずz軸回りに45度まで回して1..√2を覆う。さらにx軸回りの角tで面積は√2 cos t+sin tとなり、最初の極大√3まで単調。

## 計算量・制約

二分回数80の $O(1)$ 時間・空間。浮動小数。
