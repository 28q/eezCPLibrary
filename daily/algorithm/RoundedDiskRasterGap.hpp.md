---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_30.cpp
    title: tests/sequence_grid2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_30_samples.cpp
    title: tests/sequence_grid2_30_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedDiskRasterGap.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedDiskRasterGap.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RoundedDiskRasterGap.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundedDiskRasterGap.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundedDiskRasterGap.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t rounded_disk_raster_gap(int R) {\n  if (R < 0 || R >\
    \ 100000) {\n    throw std::invalid_argument(\"radius\");\n  }\n  using I = std::int64_t;\n\
    \  I bound = I(R) * R + R, correct = 0;\n  int y = R;\n  for (int x = 0; x <=\
    \ R; ++x) {\n    while (I(x) * x + I(y) * y > bound) {\n      --y;\n    }\n  \
    \  correct += (x ? 2 : 1) * (2LL * y + 1);\n  }\n  I wrong = 1;\n  int k = 0;\n\
    \  for (int r = 1; r <= R; ++r) {\n    auto four = [&](int x) { return 4 * (I(r)\
    \ * r - I(x) * x); };\n    while (k + 1 <= r && four(k + 1) > (2LL * k + 1) *\
    \ (2LL * k + 1)) {\n      ++k;\n    }\n    bool diagonal = k > 0 && four(k) <\
    \ (2LL * k + 1) * (2LL * k + 1);\n    wrong += 4 + 8LL * k - (diagonal ? 4 : 0);\n\
    \  }\n  return correct - wrong;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RoundedDiskRasterGap.hpp
  requiredBy:
  - tests/sequence_grid2_30_samples.cpp
  - tests/sequence_grid2_30.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RoundedDiskRasterGap.hpp
layout: document
title: "\u5186\u76E4\u3092\u8DDD\u96E2\u4E38\u3081\u3068\u5186\u5468\u306E\u91CD\u306D\
  \u63CF\u304D\u3067\u63CF\u3044\u305F\u3068\u304D\u306E\u5DEE\u5206\u753B\u7D20\u6570"
---

半径Rの円盤を「原点距離を最寄り整数に丸めてR以下」とする描画と、整数半径0からRまで各円周の一方の座標を丸めて対称点を塗る描画で比較する。色の異なる格子点の数を求める。

## API

`rounded_disk_raster_gap(r)`。0≤r≤10⁵。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RoundedDiskRasterGap.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(rounded_disk_raster_gap(2)==4);
}
~~~
{% endraw %}

## 正当性

正しい円盤の不等式は x²+y²≤R²+R。各円周の点は真の半径からの差が1/2未満なので異なる半径どうしは交わらない。円周の1/8領域で x≤丸めた y を満たす x を数え、軸は4点、対角線は4点、それ以外は8対称点に展開する。大きい座標を固定して生成する点は、小さい座標を固定した生成にも現れる（交換すると丸め誤差は増えない）。境界の走査位置は単調に変わる。

## 計算量・制約

時間 $O(R)$、追加空間 $O(1)$。
