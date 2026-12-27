---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_32.cpp
    title: tests/sequence_grid2_32.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_32_samples.cpp
    title: tests/sequence_grid2_32_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelDiagonalOrdering.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelDiagonalOrdering.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ParallelDiagonalOrdering.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelDiagonalOrdering.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelDiagonalOrdering.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Matrix parallel_diagonal_ordering(Matrix a, bool lower_descending\
    \ = false,\n                                         bool upper_descending = false)\
    \ {\n  auto [h, w] = detail::shape(a);\n  auto sort = [&](int r, int c, bool desc)\
    \ {\n    int n = std::min(h - r, w - c);\n    std::vector<int> v;\n    v.reserve(n);\n\
    \    for (int i = 0; i < n; ++i) {\n      v.push_back(a[r + i][c + i]);\n    }\n\
    \    std::sort(v.begin(), v.end());\n    for (int i = 0; i < n; ++i) {\n     \
    \ a[r + i][c + i] = v[desc ? n - 1 - i : i];\n    }\n  };\n  for (int r = 0; r\
    \ < h; ++r) {\n    sort(r, 0, lower_descending);\n  }\n  for (int c = 1; c < w;\
    \ ++c) {\n    sort(0, c, upper_descending);\n  }\n  return a;\n}\n} // namespace\
    \ eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ParallelDiagonalOrdering.hpp
  requiredBy:
  - tests/sequence_grid2_32.cpp
  - tests/sequence_grid2_32_samples.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ParallelDiagonalOrdering.hpp
layout: document
title: "\u5E73\u884C\u306A\u659C\u3081\u5217\u305D\u308C\u305E\u308C\u3092\u6307\u5B9A\
  \u65B9\u5411\u3078\u72EC\u7ACB\u306B\u6574\u5217\u3059\u308B"
---

長方形の整数盤で、左上から右下へ向かう各対角線の要素をその対角線内で並べ替える。主対角線以下と上側で独立に昇順・降順を選んだ結果を求める。

## API

`parallel_diagonal_ordering(matrix,lower_descending,upper_descending)`。既定はいずれも昇順。主対角線は下側に含む。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ParallelDiagonalOrdering.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=parallel_diagonal_ordering({{3,9},{8,1}}); assert(a[0][0]==1 && a[1][1]==3 && a[0][1]==9);
}
~~~
{% endraw %}

## 正当性

同じ r−c のセルが一本の対角線であり、先頭は上辺または左辺にただ一つある。それぞれの値だけを取り出して希望方向にソートし、同じ場所へ戻す。

## 計算量・制約

時間 $O(HW\log(2+\min(H,W)))$、出力を除く空間 $O(\min(H,W))$。
