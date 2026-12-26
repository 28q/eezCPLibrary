---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_17.cpp
    title: tests/sequence_grid2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_17_samples.cpp
    title: tests/sequence_grid2_17_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OddEvenSquareFlips.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OddEvenSquareFlips.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/OddEvenSquareFlips.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/OddEvenSquareFlips.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OddEvenSquareFlips.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int odd_even_square_flips(const Bits &a) {\n  auto [h, w] = detail::bits(a);\n\
    \  int u = std::min(h, w), v = std::max(h, w);\n  if (u < 2) {\n    return 0;\n\
    \  }\n  if (u >= 4) {\n    return -1;\n  }\n  int q = 1 << u;\n  std::vector<int>\
    \ dp(q), nd(q);\n  auto mask = [&](int j) {\n    int m = 0;\n    for (int i =\
    \ 0; i < u; ++i) {\n      if ((h <= w ? a[i][j] : a[j][i]) == '1') {\n       \
    \ m |= 1 << i;\n      }\n    }\n    return m;\n  };\n  for (int x = 0; x < q;\
    \ ++x) {\n    dp[x] = std::popcount(unsigned(x ^ mask(0)));\n  }\n  for (int j\
    \ = 1; j < v; ++j) {\n    int m = mask(j);\n    for (int y = 0; y < q; ++y) {\n\
    \      int best = std::numeric_limits<int>::max();\n      for (int x = 0; x <\
    \ q; ++x) {\n        int s = x ^ y;\n        if (((s ^ (s >> 1)) & ((q >> 1) -\
    \ 1)) == (q >> 1) - 1) {\n          best = std::min(best, dp[x]);\n        }\n\
    \      }\n      nd[y] = best + std::popcount(unsigned(m ^ y));\n    }\n    dp.swap(nd);\n\
    \  }\n  return *std::min_element(dp.begin(), dp.end());\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/OddEvenSquareFlips.hpp
  requiredBy:
  - tests/sequence_grid2_17.cpp
  - tests/sequence_grid2_17_samples.cpp
  timestamp: '2026-12-27 03:28:51+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OddEvenSquareFlips.hpp
layout: document
title: "\u5076\u6570\u8FBA\u306E\u5168\u6B63\u65B9\u5F62\u306E1\u306E\u500B\u6570\u3092\
  \u5947\u6570\u306B\u3059\u308B"
---

二値盤の1マスを反転する操作に対し、辺長が偶数のすべての正方部分盤に奇数個の1がある状態にする最小反転数を求める。

## API

`odd_even_square_flips(board)`。空盤や一次元の盤では0。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/OddEvenSquareFlips.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(odd_even_square_flips({"00","00"})==1);
}
~~~
{% endraw %}

## 正当性

4×4を四つの2×2に分けると各々が奇数なら全体は偶数なので、縦横とも4以上なら不可能。短辺が3以下なら2×2だけを調べ、短辺の各列マスクを状態とした DP で編集距離を最小化する。

## 計算量・制約

$a=\min(H,W)\le3$ なら時間 $O(HW+\max(H,W)\,a4^a)$、追加空間 $O(2^a)$。長方形の入力検査に $O(HW)$。
