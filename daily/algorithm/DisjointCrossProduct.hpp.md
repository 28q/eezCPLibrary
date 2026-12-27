---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_18.cpp
    title: tests/sequence_grid2_18.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_18_samples.cpp
    title: tests/sequence_grid2_18_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointCrossProduct.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointCrossProduct.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DisjointCrossProduct.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointCrossProduct.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointCrossProduct.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int disjoint_cross_product(const Bits &a) {\n  auto [h, w] = detail::bits(a);\n\
    \  if (h > 60 || w > 60) {\n    throw std::length_error(\"side\");\n  }\n  struct\
    \ X {\n    int r, c, k;\n  };\n  std::vector<X> xs;\n  for (int i = 0; i < h;\
    \ ++i) {\n    for (int j = 0; j < w; ++j) {\n      if (a[i][j] == '1') {\n   \
    \     int k = 0;\n        while (k <= i && k < h - i && k <= j && k < w - j &&\
    \ a[i - k][j] == '1' &&\n               a[i + k][j] == '1' && a[i][j - k] == '1'\
    \ && a[i][j + k] == '1') {\n          xs.push_back({i, j, k});\n          ++k;\n\
    \        }\n      }\n    }\n  }\n  int best = 0;\n  for (std::size_t i = 0; i\
    \ < xs.size(); ++i) {\n    for (std::size_t j = 0; j < i; ++j) {\n      auto p\
    \ = xs[i], q = xs[j];\n      int y = std::abs(p.r - q.r), x = std::abs(p.c - q.c);\n\
    \      if ((y == 0 && x <= p.k + q.k) || (x == 0 && y <= p.k + q.k) || (y <= p.k\
    \ && x <= q.k) ||\n          (x <= p.k && y <= q.k)) {\n        continue;\n  \
    \    }\n      best = std::max(best, (4 * p.k + 1) * (4 * q.k + 1));\n    }\n \
    \ }\n  return best;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DisjointCrossProduct.hpp
  requiredBy:
  - tests/sequence_grid2_18.cpp
  - tests/sequence_grid2_18_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DisjointCrossProduct.hpp
layout: document
title: "\u91CD\u306A\u3089\u306A\u3044\u5341\u5B57\u5F62\u4E8C\u679A\u306E\u9762\u7A4D\
  \u7A4D\u3092\u6700\u5927\u5316\u3059\u308B"
---

使用可能マスに、中心と同じ長さの上下左右四本の腕から成る十字形を二枚置く。互いにマスを共有せず得られる面積の積の最大値を求める。

## API

`disjoint_cross_product(usable)`。1 は使用可。腕長0の十字も可。各辺60以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DisjointCrossProduct.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(disjoint_cross_product({"111","111","111"})==5);
}
~~~
{% endraw %}

## 正当性

全ての中心から、四方向が使用できる間だけ腕を伸ばして候補を列挙する。二つの十字の交差は縦線分同士、横線分同士、縦横の二通りを調べるだけで判定できる。

## 計算量・制約

列挙した候補を $K$ 個とすると時間 $O(HW+K^2)$、空間 $O(K)$。
