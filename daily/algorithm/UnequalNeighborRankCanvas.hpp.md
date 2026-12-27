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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnequalNeighborRankCanvas.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequalNeighborRankCanvas.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/UnequalNeighborRankCanvas.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/UnequalNeighborRankCanvas.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnequalNeighborRankCanvas.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline Matrix unequal_neighbor_rank_canvas(int h, int w) {\n  if (h < 2 ||\
    \ w < 2) {\n    throw std::invalid_argument(\"side below two\");\n  }\n  if (std::int64_t(h)\
    \ * w >= std::numeric_limits<int>::max()) {\n    throw std::length_error(\"board\"\
    );\n  }\n  Matrix z(h, std::vector<std::int32_t>(w));\n  int t = 0;\n  for (int\
    \ p = 0; p < 2; ++p) {\n    for (int r = p; r < h; r += 2) {\n      for (int c\
    \ = 0; c < w; ++c) {\n        z[r][c] = ++t;\n      }\n    }\n  }\n  return z;\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/UnequalNeighborRankCanvas.hpp
  requiredBy:
  - tests/sequence_grid2_39.cpp
  - tests/sequence_grid2_39_samples.cpp
  timestamp: '2026-12-27 18:43:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnequalNeighborRankCanvas.hpp
layout: document
title: "\u516B\u8FD1\u508D\u3067\u3088\u308A\u5C0F\u3055\u3044\u6570\u3068\u3088\u308A\
  \u5927\u304D\u3044\u6570\u304C\u540C\u6570\u3067\u306A\u3044\u9806\u4F4D\u76E4\u3092\
  \u69CB\u6210\u3059\u308B"
---

縦横2以上の盤面を1からHWまでの相異なる順位で埋める。各セルの周囲八方向の盤内セルについて、そのセルより順位が小さい個数と大きい個数が異なる配置を返す。

## API

`unequal_neighbor_rank_canvas(h,w)`。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/UnequalNeighborRankCanvas.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto z=unequal_neighbor_rank_canvas(3,4); assert(z[1][0]>z[2][3]);
}
~~~
{% endraw %}

## 正当性

0始まり偶数行を先に、奇数行を後に埋め、行内は左から昇順にする。境界の近傍数は奇数。内側のセルは同列近傍の六つが全て大きいか全て小さく、左右から小・大を一つずつ得る。

## 計算量・制約

時間・出力空間 $O(HW)$。
