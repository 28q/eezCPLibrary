---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_05.cpp
    title: tests/sequence_grid2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_05_samples.cpp
    title: tests/sequence_grid2_05_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ColumnMajorStarPacking.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColumnMajorStarPacking.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ColumnMajorStarPacking.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ColumnMajorStarPacking.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColumnMajorStarPacking.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<int> column_major_star_packing(const Bits &g, const std::vector<Cell>\
    \ &toggles) {\n  auto [h, w] = detail::bits(g);\n  if (!h || !w) {\n    throw\
    \ std::invalid_argument(\"empty\");\n  }\n  std::vector<int> star(h * w);\n  int\
    \ count = 0, inside = 0;\n  for (int j = 0; j < w; ++j) {\n    for (int i = 0;\
    \ i < h; ++i) {\n      star[j * h + i] = g[i][j] - '0';\n      count += star[j\
    \ * h + i];\n    }\n  }\n  for (int p = 0; p < count; ++p) {\n    inside += star[p];\n\
    \  }\n  std::vector<int> result;\n  result.reserve(toggles.size());\n  for (auto\
    \ [r, c] : toggles) {\n    if (r < 0 || r >= h || c < 0 || c >= w) {\n      throw\
    \ std::invalid_argument(\"cell\");\n    }\n    int p = c * h + r, delta = star[p]\
    \ ? -1 : 1;\n    star[p] += delta;\n    if (p < count) {\n      inside += delta;\n\
    \    }\n    if (delta > 0) {\n      inside += star[count];\n      ++count;\n \
    \   } else {\n      --count;\n      inside -= star[count];\n    }\n    result.push_back(count\
    \ - inside);\n  }\n  return result;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ColumnMajorStarPacking.hpp
  requiredBy:
  - tests/sequence_grid2_05_samples.cpp
  - tests/sequence_grid2_05.cpp
  timestamp: '2026-12-27 02:30:04+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ColumnMajorStarPacking.hpp
layout: document
title: "\u4E8C\u5024\u30BB\u30EB\u53CD\u8EE2\u30AF\u30A8\u30EA\u3068\u5217\u512A\u5148\
  \u63A5\u982D\u8F9E\u3078\u306E\u6700\u5C11\u4EFB\u610F\u4EA4\u63DB\u56DE\u6570"
---

星と空きからなる長方形と、1セルの星の有無を反転する指示列が与えられる。各反転直後の盤について、星を列優先で先頭から詰めるのに必要な任意2セル交換の最少回数を求める。交換は計算上だけ行い、次の指示には持ち越さない。

## API

`column_major_star_packing(g,toggles)`。1が星。座標は列優先順に格納し直す。反転前の答えは返さない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColumnMajorStarPacking.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((column_major_star_packing({"01","00"},{{1,0},{0,0}})==std::vector<int>{1,0}));
}
~~~
{% endraw %}

## 正当性

星が p 個なら先頭 p セルの穴と外側の星を一対一に交換すれば十分で、これより少ない交換では穴を埋めきれない。反転で変わるのは1セルと先頭区間の端1セルだけなので、先頭内の星数を定数時間で維持できる。

## 計算量・制約

$Q$ 回の反転で時間 $O(HW+Q)$、領域 $O(HW+Q)$。縦横正。
