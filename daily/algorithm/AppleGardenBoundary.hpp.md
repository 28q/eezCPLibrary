---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_41.cpp
    title: tests/sequence_grid2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_41_samples.cpp
    title: tests/sequence_grid2_41_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AppleGardenBoundary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AppleGardenBoundary.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/AppleGardenBoundary.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/AppleGardenBoundary.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AppleGardenBoundary.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct AppleGardenBoundary {\n  std::uint64_t radius, perimeter;\n};\ninline\
    \ AppleGardenBoundary apple_garden_boundary(std::uint64_t a) {\n  using U = std::uint64_t;\n\
    \  if (!a) {\n    return {0, 0};\n  }\n  auto enough = [&](U r) {\n    U v = 2\
    \ * r * (r + 1), w = 2 * r + 1;\n    return v >= a / w + (a % w != 0);\n  };\n\
    \  U lo = 0, hi = 1;\n  while (!enough(hi)) {\n    hi *= 2;\n  }\n  while (lo\
    \ + 1 < hi) {\n    auto m = (lo + hi) / 2;\n    if (enough(m)) {\n      hi = m;\n\
    \    } else {\n      lo = m;\n    }\n  }\n  return {hi, 8 * hi};\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/AppleGardenBoundary.hpp
  requiredBy:
  - tests/sequence_grid2_41.cpp
  - tests/sequence_grid2_41_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AppleGardenBoundary.hpp
layout: document
title: "\u539F\u70B9\u304B\u3089\u306E\u8DDD\u96E2\u3067\u4E0E\u3048\u3089\u308C\u308B\
  \u683C\u5B50\u70B9\u5024\u306E\u4E2D\u5FC3\u6B63\u65B9\u5F62\u7BC4\u56F2\u548C\u95BE\
  \u5024"
---

整数格子の点(x,y)に |x|+|y| 個の実がある。原点中心の軸平行正方形を格子点まで拡げ、指定した総数に達する最小の半辺長と周長を求める。

## API

`apple_garden_boundary(required)`。必要数は64bit符号なし。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/AppleGardenBoundary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=apple_garden_boundary(13); assert(z.radius==2 && z.perimeter==16);
}
~~~
{% endraw %}

## 正当性

半辺rなら各軸成分の絶対値の総和を等しい2r+1本の行・列で数えると、総数は2r(r+1)(2r+1)。この単調な式のしきい値を二分探索する。

## 計算量・制約

必要数 $A$ に対して時間 $O(\log(A+2))$、空間 $O(1)$。判定は除算で積のオーバーフローを避ける。
