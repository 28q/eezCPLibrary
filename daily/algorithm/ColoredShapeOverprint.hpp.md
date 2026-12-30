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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ColoredShapeOverprint.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColoredShapeOverprint.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ColoredShapeOverprint.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ColoredShapeOverprint.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColoredShapeOverprint.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\n\
    namespace eez::daily::board {\nstruct ColorInkShape {\n  bool circle;\n  int x,\
    \ y, size;\n  std::array<int, 3> rgb;\n};\ninline std::array<int, 3> colored_shape_overprint(const\
    \ std::vector<ColorInkShape> &a, int x,\n                                    \
    \              int y) {\n  using I = std::int64_t;\n  auto valid = [](int p) {\
    \ return std::abs(I(p)) <= 100000000; };\n  if (!valid(x) || !valid(y)) {\n  \
    \  throw std::out_of_range(\"query\");\n  }\n  std::array<I, 3> sum{};\n  I n\
    \ = 0;\n  bool border = false;\n  for (auto z : a) {\n    if (!valid(z.x) || !valid(z.y)\
    \ || z.size < 0 || z.size > 100000000) {\n      throw std::out_of_range(\"shape\"\
    );\n    }\n    for (int c : z.rgb) {\n      if (c < 0 || c > 255) {\n        throw\
    \ std::out_of_range(\"RGB\");\n      }\n    }\n    I u = I(x) - z.x, v = I(y)\
    \ - z.y;\n    bool inside = false;\n    if (z.circle) {\n      I s = u * u + v\
    \ * v, d = I(z.size) * z.size;\n      border |= s == d;\n      inside = s < d;\n\
    \    } else if (u >= 0 && v >= 0 && u <= z.size && v <= z.size) {\n      bool\
    \ edge = u == 0 || v == 0 || u == z.size || v == z.size;\n      border |= edge;\n\
    \      inside = !edge;\n    }\n    if (inside) {\n      ++n;\n      for (int k\
    \ = 0; k < 3; ++k) {\n        sum[k] += z.rgb[k];\n      }\n    }\n  }\n  if (border)\
    \ {\n    return {0, 0, 0};\n  }\n  if (!n) {\n    return {255, 255, 255};\n  }\n\
    \  std::array<int, 3> v{};\n  for (int k = 0; k < 3; ++k) {\n    v[k] = int((sum[k]\
    \ + n / 2) / n);\n  }\n  return v;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ColoredShapeOverprint.hpp
  requiredBy:
  - tests/sequence_grid2_48_samples.cpp
  - tests/sequence_grid2_48.cpp
  timestamp: '2026-12-28 18:03:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ColoredShapeOverprint.hpp
layout: document
title: "\u5186\u30FB\u6B63\u65B9\u5F62\u306E\u91CD\u8907\u88AB\u8986\u306B\u304A\u3051\
  \u308B\u70B9\u306E\u8272\u6210\u5206\u5E73\u5747"
---

整数座標の着色円・軸平行正方形を重ねる。いずれかの輪郭上は黒、被覆されなければ白、他は内部図形のRGB成分の平均を四捨五入した色を返す。

## API

`colored_shape_overprint(shapes,x,y)`。circle=trueは中心と半径、falseは左下と一辺。座標±1億、寸法1億以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColoredShapeOverprint.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    std::array<int,3> c{40,20,0};assert(colored_shape_overprint({{true,0,0,3,c}},0,0)==c);
}
~~~
{% endraw %}

## 正当性

円では中心距離の二乗、正方形では四辺への座標差により内部・輪郭・外部を厳密に区別する。輪郭判定が平均より優先する。

## 計算量・制約

図形数 $N$ につき時間 $O(N)$、空間 $O(1)$。
