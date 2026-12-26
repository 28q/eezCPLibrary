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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/KnightCircuitEight.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightCircuitEight.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/KnightCircuitEight.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/KnightCircuitEight.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KnightCircuitEight.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <array>\n\
    namespace eez::daily::board {\ninline std::array<Cell, 64> knight_circuit_eight(Cell\
    \ s) {\n  if (s.r < 0 || s.r > 7 || s.c < 0 || s.c > 7) {\n    throw std::invalid_argument(\"\
    start\");\n  }\n  constexpr std::array<int, 64> cycle{\n      0,  17, 32, 49,\
    \ 59, 53, 63, 46, 61, 55, 38, 23, 6,  12, 2,  8,  25, 40, 57, 51, 34, 24,\n  \
    \    9,  3,  13, 7,  22, 5,  15, 30, 47, 62, 45, 39, 54, 60, 50, 56, 41, 58, 48,\
    \ 42, 52, 35,\n      18, 28, 43, 33, 16, 1,  11, 26, 36, 19, 29, 44, 27, 37, 31,\
    \ 21, 4,  14, 20, 10};\n  static_assert([](auto p) {\n    unsigned long long used\
    \ = 0;\n    for (int i = 0; i < 64; ++i) {\n      int u = p[i], v = p[(i + 1)\
    \ % 64];\n      if (u < 0 || u >= 64 || used >> u & 1ULL) {\n        return false;\n\
    \      }\n      used |= 1ULL << u;\n      int a = u / 8 - v / 8, b = u % 8 - v\
    \ % 8;\n      if (a * a + b * b != 5) {\n        return false;\n      }\n    }\n\
    \    return true;\n  }(cycle));\n  int offset =\n      static_cast<int>(std::find(cycle.begin(),\
    \ cycle.end(), s.r * 8 + s.c) - cycle.begin());\n  std::array<Cell, 64> out{};\n\
    \  for (int i = 0; i < 64; ++i) {\n    int v = cycle[(i + offset) % 64];\n   \
    \ out[i] = {v / 8, v % 8};\n  }\n  return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/KnightCircuitEight.hpp
  requiredBy:
  - tests/sequence_grid2_16.cpp
  - tests/sequence_grid2_16_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/KnightCircuitEight.hpp
layout: document
title: "8\xD78\u306E\u3069\u306E\u958B\u59CB\u30DE\u30B9\u304B\u3089\u3067\u3082\u9589\
  \u3058\u305F\u30CA\u30A4\u30C8\u5168\u5468\u8DEF\u3092\u8FD4\u3059"
---

通常の8×8盤と開始セルを与える。全64セルを一度ずつ通り、最後のセルから開始セルにもナイトの1手で戻れる巡回を返す。

## API

`knight_circuit_eight(start)`。開始を最後に重ねて返すことはない。障害・他サイズ・任意の終点指定は対象外。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/KnightCircuitEight.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=knight_circuit_eight({3,4});
    assert((p.front()==Cell{3,4}));
}
~~~
{% endraw %}

## 正当性

ヘッダ内の巡回証人は0..63の順列で、最後→最初を含む各隣接対の差の絶対値が (1,2) または (2,1)。この2条件はコンパイル時にも検査する。巡回を指定開始位置へ回転しても両条件は不変。

## 計算量・制約

8×8固定で時間・領域 $O(1)$（64座標を返す）。
