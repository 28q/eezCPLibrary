---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_43.cpp
    title: tests/sequence_grid2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_43_samples.cpp
    title: tests/sequence_grid2_43_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RecursiveQuadrantRanks.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecursiveQuadrantRanks.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RecursiveQuadrantRanks.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RecursiveQuadrantRanks.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecursiveQuadrantRanks.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nclass RecursiveQuadrantRanks {\n  int d;\n\npublic:\n  explicit RecursiveQuadrantRanks(int\
    \ depth) : d(depth) {\n    if (d < 0 || d > 30) {\n      throw std::invalid_argument(\"\
    depth\");\n    }\n  }\n  int side() const { return 1 << d; }\n  std::uint64_t\
    \ rank(Cell p) const {\n    if (p.r < 0 || p.c < 0 || p.r >= side() || p.c >=\
    \ side()) {\n      throw std::out_of_range(\"cell\");\n    }\n    std::uint64_t\
    \ v = 0;\n    for (int i = d - 1; i >= 0; --i) {\n      int r = p.r >> i & 1,\
    \ c = p.c >> i & 1;\n      v = 4 * v + (c ? r : 3 - r);\n    }\n    return v;\n\
    \  }\n  Cell cell(std::uint64_t v) const {\n    if (v >= (std::uint64_t(1) <<\
    \ (2 * d))) {\n      throw std::out_of_range(\"rank\");\n    }\n    Cell p{0,\
    \ 0};\n    for (int i = 0; i < d; ++i) {\n      int k = v & 3;\n      v >>= 2;\n\
    \      p.r |= (k == 1 || k == 2) << i;\n      p.c |= (k < 2) << i;\n    }\n  \
    \  return p;\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RecursiveQuadrantRanks.hpp
  requiredBy:
  - tests/sequence_grid2_43.cpp
  - tests/sequence_grid2_43_samples.cpp
  timestamp: '2026-12-28 17:13:56+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RecursiveQuadrantRanks.hpp
layout: document
title: "\u56DB\u5206\u5272\u306E\u5927\u5C0F\u9806\u3067\u4E00\u610F\u306B\u6C7A\u307E\
  \u308B\u76E4\u306E\u9806\u4F4D\u3068\u9006\u5EA7\u6A19\u3092\u76F4\u63A5\u6C42\u3081\
  \u308B"
---

辺長2のD乗の正方形を繰り返し四分し、右上・右下・左下・左上の順に連続した小さい順位を割り当てる。盤全体を作らず一点の順位・順位からの座標を返す。

## API

`RecursiveQuadrantRanks(depth)` の `rank(cell),cell(rank)`。depth=0..30。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RecursiveQuadrantRanks.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    RecursiveQuadrantRanks z(2);Cell p{0,3};assert(z.rank(p)==0 && z.cell(0)==p);
}
~~~
{% endraw %}

## 正当性

各段の象限番号0,1,2,3が順位の四進数の一桁になる。逆変換はその桁から行・列の該当二進桁を読む。再帰的な大小条件がこれで必要十分に一致する。

## 計算量・制約

一回の変換は時間 $O(D)$、追加空間 $O(1)$。
