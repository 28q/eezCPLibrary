---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_31.cpp
    title: tests/sequence_grid2_31.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_31_samples.cpp
    title: tests/sequence_grid2_31_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LatticeCentroidTriples.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatticeCentroidTriples.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LatticeCentroidTriples.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LatticeCentroidTriples.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatticeCentroidTriples.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t lattice_centroid_triples(const std::vector<Cell> &p)\
    \ {\n  if (p.size() > 1000000) {\n    throw std::length_error(\"point count\"\
    );\n  }\n  std::int64_t c[9] = {}, ans = 0;\n  auto rem = [](int x) { return (x\
    \ % 3 + 3) % 3; };\n  for (auto q : p) {\n    ++c[rem(q.r) * 3 + rem(q.c)];\n\
    \  }\n  for (int i = 0; i < 9; ++i) {\n    for (int j = i; j < 9; ++j) {\n   \
    \   for (int k = j; k < 9; ++k) {\n        if ((i / 3 + j / 3 + k / 3) % 3 ==\
    \ 0 && (i % 3 + j % 3 + k % 3) % 3 == 0) {\n          if (i == k) {\n        \
    \    ans += c[i] * (c[i] - 1) * (c[i] - 2) / 6;\n          } else if (i == j)\
    \ {\n            ans += c[i] * (c[i] - 1) / 2 * c[k];\n          } else if (j\
    \ == k) {\n            ans += c[j] * (c[j] - 1) / 2 * c[i];\n          } else\
    \ {\n            ans += c[i] * c[j] * c[k];\n          }\n        }\n      }\n\
    \    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LatticeCentroidTriples.hpp
  requiredBy:
  - tests/sequence_grid2_31_samples.cpp
  - tests/sequence_grid2_31.cpp
  timestamp: '2026-12-27 18:09:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LatticeCentroidTriples.hpp
layout: document
title: "\u91CD\u5FC3\u304C\u683C\u5B50\u70B9\u306B\u306A\u308B\u4E09\u70B9\u306E\u9078\
  \u3073\u65B9"
---

整数座標の点列から相異なる三つの入力番号を選び、重心の両座標が整数になる組数を求める。同一直線上の三点も数える。

## API

`lattice_centroid_triples(points)`。重複する座標があっても入力番号で区別する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LatticeCentroidTriples.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(lattice_centroid_triples({{0,0},{1,1},{2,2},{0,1}})==1);
}
~~~
{% endraw %}

## 正当性

重心が格子点である条件は両座標和がそれぞれ3の倍数であること。各点を9種類の剰余対に分類し、剰余対の三つ組を非減少順に列挙する。同種の選び方は二項係数を用いる。

## 計算量・制約

時間 $O(N)$、追加空間 $O(1)$。$N\le10^6$。
