---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_38.cpp
    title: tests/sequence_grid2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_38_samples.cpp
    title: tests/sequence_grid2_38_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctBlackRectangleOutcomes.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctBlackRectangleOutcomes.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistinctBlackRectangleOutcomes.hpp: line 3: #pragma once found\
    \ in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctBlackRectangleOutcomes.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctBlackRectangleOutcomes.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::uint64_t distinct_black_rectangle_outcomes(const Bits &a) {\n\
    \  auto [h0, w0] = detail::bits(a);\n  int h = std::min(h0, w0), w = std::max(h0,\
    \ w0);\n  if (!h) {\n    return 1;\n  }\n  auto white = [&](int r, int c) { return\
    \ (h == h0 ? a[r][c] : a[c][r]) == '0'; };\n  std::uint64_t ans = 1;\n  std::vector<int>\
    \ col(w), pre(w + 1);\n  for (int top = 0; top < h; ++top) {\n    std::fill(col.begin(),\
    \ col.end(), 0);\n    for (int bot = top; bot < h; ++bot) {\n      int A = -1,\
    \ B = -1;\n      for (int r = 0; r < w; ++r) {\n        bool u = white(top, r),\
    \ v = white(bot, r);\n        col[r] |= v;\n        pre[r + 1] = pre[r] + col[r];\n\
    \        if (u) {\n          A = r;\n        }\n        if (v) {\n          B\
    \ = r;\n        }\n        if (col[r]) {\n          ans += pre[std::min(A, B)\
    \ + 1];\n        }\n      }\n    }\n  }\n  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctBlackRectangleOutcomes.hpp
  requiredBy:
  - tests/sequence_grid2_38_samples.cpp
  - tests/sequence_grid2_38.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctBlackRectangleOutcomes.hpp
layout: document
title: "\u4E00\u56DE\u306E\u9ED2\u9577\u65B9\u5F62\u5857\u308A\u3067\u3067\u304D\u308B\
  \u7570\u306A\u308B\u76E4\u9762\u6570\u3092\u6570\u3048\u308B"
---

0/1盤の軸平行長方形を高々一回すべて1にする。既に1の部分を余分に塗っただけの結果は同じ盤として、異なる最終状態の数を求める。

## API

`distinct_black_rectangle_outcomes(bits)`。0が新しく塗れる白セル。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctBlackRectangleOutcomes.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    Bits b; b.emplace_back("01"); b.emplace_back("11");
    assert(distinct_black_rectangle_outcomes(b)==2);
}
~~~
{% endraw %}

## 正当性

変化した非空セル集合を囲む最小長方形は一意で、上下左右の各辺に少なくとも1つ元の0があることが必要十分。上下端を固定し、各右端までに上・下の0を最後に見た列の小さい方までを左端候補とする。左右端の列が帯内に0を含むかも調べれば、各結果を一度だけ数えられる。

## 計算量・制約

時間 $O(HW\min(H,W))$、補助空間 $O(\max(H,W))$。
