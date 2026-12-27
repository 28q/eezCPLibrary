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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SwappedTransposeMatrixView.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwappedTransposeMatrixView.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/SwappedTransposeMatrixView.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/SwappedTransposeMatrixView.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwappedTransposeMatrixView.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <numeric>\n\
    namespace eez::daily::board {\nclass SwappedTransposeMatrixView {\n  std::vector<int>\
    \ f[2], back[2];\n  bool tr = false;\n  void exch(int a, int i, int j) {\n   \
    \ int x = f[a].at(i), y = f[a].at(j);\n    std::swap(f[a][i], f[a][j]);\n    std::swap(back[a][x],\
    \ back[a][y]);\n  }\n\npublic:\n  SwappedTransposeMatrixView(int h, int w) {\n\
    \    if (h < 0 || w < 0) {\n      throw std::invalid_argument(\"shape\");\n  \
    \  }\n    for (int a = 0; a < 2; ++a) {\n      f[a].resize(a ? w : h);\n     \
    \ std::iota(f[a].begin(), f[a].end(), 0);\n      back[a] = f[a];\n    }\n  }\n\
    \  int height() const { return static_cast<int>(f[tr].size()); }\n  int width()\
    \ const { return static_cast<int>(f[!tr].size()); }\n  void transpose() { tr =\
    \ !tr; }\n  void swap_rows(int i, int j) { exch(tr, i, j); }\n  void swap_cols(int\
    \ i, int j) { exch(!tr, i, j); }\n  Cell original(Cell p) const {\n    if (tr)\
    \ {\n      std::swap(p.r, p.c);\n    }\n    return {f[0].at(p.r), f[1].at(p.c)};\n\
    \  }\n  Cell current(Cell p) const {\n    Cell q{back[0].at(p.r), back[1].at(p.c)};\n\
    \    if (tr) {\n      std::swap(q.r, q.c);\n    }\n    return q;\n  }\n};\n} //\
    \ namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/SwappedTransposeMatrixView.hpp
  requiredBy:
  - tests/sequence_grid2_39.cpp
  - tests/sequence_grid2_39_samples.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SwappedTransposeMatrixView.hpp
layout: document
title: "\u884C\u4EA4\u63DB\u30FB\u5217\u4EA4\u63DB\u30FB\u8EE2\u7F6E\u3092\u53D7\u3051\
  \u308B\u884C\u5217\u306E\u73FE\u5728\u5EA7\u6A19\u3068\u5143\u5EA7\u6A19\u3092\u76F8\
  \u4E92\u5909\u63DB\u3059\u308B"
---

長方形行列に行交換・列交換・転置を順次適用する。全セルを動かさず、指定の現在セルがどの元セルか、また元セルが今どこにあるかを求める。

## API

`SwappedTransposeMatrixView(h,w)` に対し `swap_rows(i,j),swap_cols(i,j),transpose()` を行う。`original(cell),current(cell)` は互いの逆。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/SwappedTransposeMatrixView.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    SwappedTransposeMatrixView z(2,3); z.swap_cols(0,2); z.transpose();
    Cell p{0,1}; assert(z.current(z.original(p))==p);
}
~~~
{% endraw %}

## 正当性

二つの元の軸に個別の順列とその逆を持つ。交換は該当軸で二要素とその逆写像だけを更新し、転置は表示する二軸の順を反転する。

## 計算量・制約

構築は時間・空間 $O(H+W)$、各操作は $O(1)$。
