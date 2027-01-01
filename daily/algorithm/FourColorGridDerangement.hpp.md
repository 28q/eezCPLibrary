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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FourColorGridDerangement.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourColorGridDerangement.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FourColorGridDerangement.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FourColorGridDerangement.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FourColorGridDerangement.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Bits four_color_grid_derangement(const Bits &g) {\n  auto [h, w] =\
    \ detail::shape(g);\n  Bits a = g;\n  for (int r = 0; r < h; ++r) {\n    for (int\
    \ c = 0; c < w; ++c) {\n      if (g[r][c] < 'A' || g[r][c] > 'D') {\n        throw\
    \ std::invalid_argument(\"palette\");\n      }\n      for (char v = 'A'; v <=\
    \ 'D'; ++v) {\n        if (v != g[r][c] && (!r || v != a[r - 1][c]) && (!c ||\
    \ v != a[r][c - 1])) {\n          a[r][c] = v;\n          break;\n        }\n\
    \      }\n    }\n  }\n  return a;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/FourColorGridDerangement.hpp
  requiredBy:
  - tests/sequence_grid2_16_samples.cpp
  - tests/sequence_grid2_16.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FourColorGridDerangement.hpp
layout: document
title: "\u5143\u306E\u5168\u30BB\u30EB\u3092\u5909\u3048\u306A\u304C\u3089\u96A3\u63A5\
  \u30BB\u30EB\u3092\u7570\u8272\u306B\u5857\u308A\u76F4\u3059"
---

A,B,C,D の長方形盤を同じ4色で塗り直す。全セルが元と別色で、辺を共有するどの2セルも異色となる盤を一つ構成する。

## API

`four_color_grid_derangement(g)`。最少変更の問題ではなく全セルを必ず変更する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FourColorGridDerangement.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto b=four_color_grid_derangement({"AA"});
    assert(b[0][0]!='A' && b[0][1]!='A' && b[0][0]!=b[0][1]);
}
~~~
{% endraw %}

## 正当性

行優先に塗ると、使用禁止は元色、上の確定色、左の確定色の高々3色。4色のうち常に1色以上が残り、すべての隣接辺は後から塗られる側で一度検査される。

## 計算量・制約

時間・出力領域 $O(HW)$。
