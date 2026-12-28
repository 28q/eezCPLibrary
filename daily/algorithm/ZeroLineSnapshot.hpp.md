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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroLineSnapshot.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroLineSnapshot.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ZeroLineSnapshot.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroLineSnapshot.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroLineSnapshot.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline void zero_line_snapshot(Matrix &a) {\n  auto [h, w] = detail::shape(a);\n\
    \  if (h == 0 || w == 0) {\n    return;\n  }\n  bool row = false, col = false;\n\
    \  for (int j = 0; j < w; ++j) {\n    row |= a[0][j] == 0;\n  }\n  for (int i\
    \ = 0; i < h; ++i) {\n    col |= a[i][0] == 0;\n  }\n  for (int i = 1; i < h;\
    \ ++i) {\n    for (int j = 1; j < w; ++j) {\n      if (!a[i][j]) {\n        a[i][0]\
    \ = a[0][j] = 0;\n      }\n    }\n  }\n  for (int i = 1; i < h; ++i) {\n    for\
    \ (int j = 1; j < w; ++j) {\n      if (!a[i][0] || !a[0][j]) {\n        a[i][j]\
    \ = 0;\n      }\n    }\n  }\n  if (col) {\n    for (int i = 0; i < h; ++i) {\n\
    \      a[i][0] = 0;\n    }\n  }\n  if (row) {\n    std::fill(a[0].begin(), a[0].end(),\
    \ 0);\n  }\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ZeroLineSnapshot.hpp
  requiredBy:
  - tests/sequence_grid2_41.cpp
  - tests/sequence_grid2_41_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ZeroLineSnapshot.hpp
layout: document
title: "\u5143\u306E\u96F6\u30BB\u30EB\u3092\u542B\u3080\u884C\u3068\u5217\u3060\u3051\
  \u3092\u540C\u6642\u306B\u96F6\u3067\u57CB\u3081\u308B"
---

整数行列の初期状態で零を含んでいた行・列の和集合を零で埋める。塗り替えで新たに生じた零は次の消去を引き起こさない。

## API

`zero_line_snapshot(matrix)`。追加配列を作らない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ZeroLineSnapshot.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Matrix a(2,std::vector<int>(3,9)); a[0][1]=0; zero_line_snapshot(a); assert(a[1][0]==9 && a[1][1]==0);
}
~~~
{% endraw %}

## 正当性

先頭行と先頭列が元から消去対象かを別に保存する。内部の零で先頭行・先頭列に印を置き、内部を消した後で保存した二つの値に従い先頭を処理する。

## 計算量・制約

時間 $O(HW)$、追加空間 $O(1)$。
