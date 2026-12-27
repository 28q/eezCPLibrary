---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_27.cpp
    title: tests/sequence_grid2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_27_samples.cpp
    title: tests/sequence_grid2_27_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMatrixRankIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMatrixRankIndex.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OrderedMatrixRankIndex.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedMatrixRankIndex.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedMatrixRankIndex.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\nstruct OrderedMatrixRank {\n  int value;\n  std::int64_t below, at_most;\n\
    };\nclass OrderedMatrixRankIndex {\n  Matrix a;\n  int h, w;\n  std::int64_t count(std::int64_t\
    \ x) const {\n    int c = w;\n    std::int64_t n = 0;\n    for (int r = 0; r <\
    \ h; ++r) {\n      while (c && a[r][c - 1] > x) {\n        --c;\n      }\n   \
    \   n += c;\n    }\n    return n;\n  }\n\npublic:\n  explicit OrderedMatrixRankIndex(Matrix\
    \ v) : a(std::move(v)) {\n    auto s = detail::shape(a);\n    h = s.h;\n    w\
    \ = s.w;\n    for (int r = 0; r < h; ++r) {\n      for (int c = 0; c < w; ++c)\
    \ {\n        if ((r && a[r - 1][c] > a[r][c]) || (c && a[r][c - 1] > a[r][c]))\
    \ {\n          throw std::invalid_argument(\"not sorted\");\n        }\n     \
    \ }\n    }\n  }\n  OrderedMatrixRank select(std::int64_t k) const {\n    if (k\
    \ < 1 || k > std::int64_t(h) * w) {\n      throw std::out_of_range(\"rank\");\n\
    \    }\n    std::int64_t lo = a[0][0], hi = a[h - 1][w - 1];\n    while (lo <\
    \ hi) {\n      auto m = lo + (hi - lo) / 2;\n      if (count(m) >= k) {\n    \
    \    hi = m;\n      } else {\n        lo = m + 1;\n      }\n    }\n    return\
    \ {int(lo), count(lo - 1), count(lo)};\n  }\n};\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OrderedMatrixRankIndex.hpp
  requiredBy:
  - tests/sequence_grid2_27.cpp
  - tests/sequence_grid2_27_samples.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedMatrixRankIndex.hpp
layout: document
title: "\u884C\u30FB\u5217\u304C\u6574\u5217\u3057\u305F\u884C\u5217\u304B\u3089\u91CD\
  \u8907\u3092\u542B\u3080\u7B2C K \u8981\u7D20\u3068\u9806\u4F4D\u533A\u9593\u3092\
  \u5F15\u304F"
---

各行・各列が昇順の整数行列から重複も別に数える第 K 小値と、その値が占める順位の区間を求める。

## API

`OrderedMatrixRankIndex index(board); index.select(k)`。kは1始まり。構築時に整列条件を検査する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedMatrixRankIndex.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    OrderedMatrixRankIndex ix({{1,2},{2,5}}); auto r=ix.select(3); assert(r.value==2 && r.below==1 && r.at_most==3);
}
~~~
{% endraw %}

## 正当性

ある値以下の各行の接頭長は下の行ほど短くなる。右上から階段状に走査すれば総個数を線形時間で求められる。累積個数が K 以上になる最小の値を二分探索する。

## 計算量・制約

構築・保存 $O(HW)$、値幅 $V$ のとき各問い合わせ時間 $O((H+W)\log(V+2))$、追加空間 $O(1)$。
