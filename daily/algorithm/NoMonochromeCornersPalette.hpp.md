---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_39.cpp
    title: tests/sequence_grid2_39.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_39_samples.cpp
    title: tests/sequence_grid2_39_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoMonochromeCornersPalette.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoMonochromeCornersPalette.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/NoMonochromeCornersPalette.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/NoMonochromeCornersPalette.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoMonochromeCornersPalette.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Matrix no_monochrome_corners_palette(int h, int w) {\n  if (h < 1\
    \ || w < 1 || h > 529 || w > 529) {\n    throw std::invalid_argument(\"side 1..529\"\
    );\n  }\n  int q = 23;\n  for (int p : {2, 3, 5, 7, 11, 13, 17, 19, 23}) {\n \
    \   if (p * p >= std::max(h, w)) {\n      q = p;\n      break;\n    }\n  }\n \
    \ Matrix z(h, std::vector<std::int32_t>(w));\n  for (int i = 0; i < h; ++i) {\n\
    \    for (int j = 0; j < w; ++j) {\n      z[i][j] = 1 + (i / q * (j / q) + i %\
    \ q + j % q) % q;\n    }\n  }\n  return z;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/NoMonochromeCornersPalette.hpp
  requiredBy:
  - tests/sequence_grid2_39_samples.cpp
  - tests/sequence_grid2_39.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoMonochromeCornersPalette.hpp
layout: document
title: "\u540C\u8272\u306E\u56DB\u9685\u3092\u4F5C\u3089\u306A\u304425\u8272\u4EE5\
  \u4E0B\u306E\u683C\u5B50\u3092\u69CB\u6210\u3059\u308B"
---

指定された高さと幅の盤面を25色以下で塗り、どの相異なる二行・二列を選んでも四隅がすべて同色にはならないようにする。

## API

`no_monochrome_corners_palette(h,w)`。各辺1から529まで。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/NoMonochromeCornersPalette.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=no_monochrome_corners_palette(25,50); assert(z.size()==25 && z[0].size()==50);
}
~~~
{% endraw %}

## 正当性

行を(a,b)、列を(x,y)とし色を ax+b+y (mod q) とする。傾きが違う二行が一致する x は高々一つ。同じ x の異なる y は異色であり、傾きが同じ二行は一致しない。

## 計算量・制約

両辺を $q^2$ 以下とする素数 $q\le23$ を選ぶ。時間・出力空間 $O(HW)$。
