---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_13.cpp
    title: tests/sequence_grid2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_13_samples.cpp
    title: tests/sequence_grid2_13_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CandyCrossTotals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CandyCrossTotals.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CandyCrossTotals.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CandyCrossTotals.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CandyCrossTotals.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t candy_cross_totals(int h, int w, const std::vector<Cell>\
    \ &marks, int k) {\n  if (h < 1 || w < 1 || k < 0 ||\n      marks.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()\
    \ - 1)) {\n    throw std::invalid_argument(\"dimensions/count\");\n  }\n  std::vector<int>\
    \ row(h), col(w);\n  std::vector<std::pair<int, int>> seen;\n  for (auto p : marks)\
    \ {\n    if (p.r < 0 || p.c < 0 || p.r >= h || p.c >= w) {\n      throw std::invalid_argument(\"\
    mark\");\n    }\n    ++row[p.r];\n    ++col[p.c];\n    seen.emplace_back(p.r,\
    \ p.c);\n  }\n  std::sort(seen.begin(), seen.end());\n  if (std::adjacent_find(seen.begin(),\
    \ seen.end()) != seen.end()) {\n    throw std::invalid_argument(\"duplicate mark\"\
    );\n  }\n  int p = static_cast<int>(marks.size());\n  std::vector<int> freq(std::size_t(p)\
    \ + 1);\n  for (int x : col) {\n    ++freq[x];\n  }\n  std::int64_t ans = 0;\n\
    \  for (int x : row) {\n    if (k >= x && k - x <= p) {\n      ans += freq[k -\
    \ x];\n    }\n  }\n  for (auto q : marks) {\n    auto x = std::int64_t(row[q.r])\
    \ + col[q.c];\n    ans += (x == std::int64_t(k) + 1) - (x == k);\n  }\n  return\
    \ ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CandyCrossTotals.hpp
  requiredBy:
  - tests/sequence_grid2_13_samples.cpp
  - tests/sequence_grid2_13.cpp
  timestamp: '2026-12-27 03:09:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CandyCrossTotals.hpp
layout: document
title: "\u884C\u3068\u5217\u306E\u548C\u96C6\u5408\u4E0A\u306E\u6307\u5B9A\u70B9\u6570\
  \u304C K \u3068\u306A\u308B\u884C\u5217\u6DFB\u5B57\u5BFE\u6570"
---

疎な飴の座標を与える。行と列を1本ずつ選び、両者の和集合に含まれる飴がちょうど K 個となる交点の数を求める。

## API

`candy_cross_totals(h,w,marks,k)`。同じマスの重複登録は拒否。K≥0、縦横正。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CandyCrossTotals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(candy_cross_totals(2,2,{{0,0}},1)==3);
}
~~~
{% endraw %}

## 正当性

行・列ごとの飴数のヒストグラムを掛け合わせ、両者の単純和が K になる組を一度数える。飴のある交点だけ真値は1小さいので、単純和 K なら1を引き、K+1なら1を足す。

## 計算量・制約

飴 $P$ 個で時間 $O(H+W+P\log P)$、領域 $O(H+W+P)$。ソートは重複座標検査のため。
