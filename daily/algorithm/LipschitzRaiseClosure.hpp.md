---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_28.cpp
    title: tests/sequence_grid2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_28_samples.cpp
    title: tests/sequence_grid2_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LipschitzRaiseClosure.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LipschitzRaiseClosure.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LipschitzRaiseClosure.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LipschitzRaiseClosure.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LipschitzRaiseClosure.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct RaisedTerrain {\n  Matrix heights;\n  std::int64_t added;\n};\ninline\
    \ RaisedTerrain lipschitz_raise_closure(const Matrix &a) {\n  auto [h, w] = detail::shape(a);\n\
    \  RaisedTerrain p{a, 0};\n  auto &b = p.heights;\n  auto pass = [](auto &x, auto\
    \ y) {\n    if (std::int64_t(x) + 1 < y) {\n      x = y - 1;\n    }\n  };\n  for\
    \ (int r = 0; r < h; ++r) {\n    for (int c = 1; c < w; ++c) {\n      pass(b[r][c],\
    \ b[r][c - 1]);\n    }\n    for (int c = w - 2; c >= 0; --c) {\n      pass(b[r][c],\
    \ b[r][c + 1]);\n    }\n  }\n  for (int c = 0; c < w; ++c) {\n    for (int r =\
    \ 1; r < h; ++r) {\n      pass(b[r][c], b[r - 1][c]);\n    }\n    for (int r =\
    \ h - 2; r >= 0; --r) {\n      pass(b[r][c], b[r + 1][c]);\n    }\n  }\n  for\
    \ (int r = 0; r < h; ++r) {\n    for (int c = 0; c < w; ++c) {\n      p.added\
    \ += std::int64_t(b[r][c]) - a[r][c];\n    }\n  }\n  return p;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LipschitzRaiseClosure.hpp
  requiredBy:
  - tests/sequence_grid2_28.cpp
  - tests/sequence_grid2_28_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LipschitzRaiseClosure.hpp
layout: document
title: "\u96A3\u540C\u58EB\u306E\u9AD8\u4F4E\u5DEE\u30921\u4EE5\u5185\u306B\u6291\u3048\
  \u308B\u6700\u5C11\u304B\u3055\u4E0A\u3052"
---

高さの整数盤に対し、マスを1ずつ高くする操作のみで、隣接する全ての高さの差を高々1にする。最少操作数と最終盤を求める。

## API

`lipschitz_raise_closure(heights)`。負の初期高度も許す。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LipschitzRaiseClosure.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=lipschitz_raise_closure({{3,0,0}}); assert(p.added==3 && p.heights[0][2]==1);
}
~~~
{% endraw %}

## 正当性

各地点の最終高度はどの出発点の初期高度からも両点の距離を引いた値以上。これらの最大値自身が隣接差制約を満たす。各行で左右、各列で上下の最大値を伝播させるとこのマンハッタン包絡を正確に計算できる。

## 計算量・制約

時間 $O(HW)$、出力を除く追加空間 $O(1)$。
