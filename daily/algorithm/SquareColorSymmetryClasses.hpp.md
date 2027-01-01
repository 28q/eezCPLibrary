---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_16.cpp
    title: tests/sequence_grid2_16.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_16_samples.cpp
    title: tests/sequence_grid2_16_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SquareColorSymmetryClasses.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareColorSymmetryClasses.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SquareColorSymmetryClasses.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SquareColorSymmetryClasses.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SquareColorSymmetryClasses.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct SquareColorClasses {\n  std::uint32_t rotations, dihedral;\n};\ninline\
    \ SquareColorClasses square_color_symmetry_classes(std::uint64_t n, std::uint32_t\
    \ colors) {\n  constexpr std::uint64_t p = 1000000007;\n  if (!n || n > 1000000000)\
    \ {\n    throw std::invalid_argument(\"size\");\n  }\n  auto pow = [&](std::uint64_t\
    \ e) {\n    std::uint64_t a = colors % p, x = 1;\n    while (e) {\n      if (e\
    \ & 1) {\n        x = x * a % p;\n      }\n      a = a * a % p;\n      e >>= 1;\n\
    \    }\n    return x;\n  };\n  auto S = n * n, odd = n & 1;\n  auto rot = (pow(S)\
    \ + pow((S + odd) / 2) + 2 * pow((S + 3 * odd) / 4)) % p;\n  auto refl = (2 *\
    \ pow((S + n) / 2) + 2 * pow((S + odd * n) / 2)) % p;\n  return {static_cast<std::uint32_t>(rot\
    \ * 250000002 % p),\n          static_cast<std::uint32_t>((rot + refl) * 125000001\
    \ % p)};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SquareColorSymmetryClasses.hpp
  requiredBy:
  - tests/sequence_grid2_16_samples.cpp
  - tests/sequence_grid2_16.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SquareColorSymmetryClasses.hpp
layout: document
title: "\u56DE\u8EE2\u307E\u305F\u306F\u93E1\u6620\u3067\u4E00\u81F4\u3059\u308B\u6B63\
  \u65B9\u5F62\u306E\u5857\u308A\u5206\u3051\u3092\u540C\u4E00\u8996\u3057\u3066\u6570\
  \u3048\u308B"
---

N×N盤の全セルを Q 色で独立に塗る。90度回転で一致する塗り方を同一視する場合と、さらに鏡映も同一視する場合の異なる塗り方数を求める。

## API

`square_color_symmetry_classes(n,q)`。1≤N≤10^9、Q≥0。色の置換自体は同一視しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SquareColorSymmetryClasses.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto n=square_color_symmetry_classes(2,2);
    assert(n.rotations==6 && n.dihedral==6);
}
~~~
{% endraw %}

## 正当性

各固定対称変換について、写り合うセルの各サイクルで色を1つ選ぶ。回転で固定される塗り方数の平均が回転同値類数（Burnside の補題）。鏡軸は主・副対角が常にNセルを固定し、水平・垂直は奇数辺のときだけNセルを固定する。残りは2セルの組なので8変換の平均も計算できる。

## 計算量・制約

時間 $O(\log N)$、領域 $O(1)$。
