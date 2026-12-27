---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_21.cpp
    title: tests/sequence_grid2_21.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_21_samples.cpp
    title: tests/sequence_grid2_21_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctMarginMaximumBoard.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctMarginMaximumBoard.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/DistinctMarginMaximumBoard.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctMarginMaximumBoard.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctMarginMaximumBoard.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::optional<Matrix> distinct_margin_maximum_board(const std::vector<int>\
    \ &row,\n                                                           const std::vector<int>\
    \ &col) {\n  if (row.empty() || col.empty() ||\n      row.size() > std::size_t(std::numeric_limits<int>::max()\
    \ - 1) / col.size()) {\n    throw std::invalid_argument(\"dimensions\");\n  }\n\
    \  int h = row.size(), w = col.size(), S = h * w;\n  std::vector<int> rr(S + 1,\
    \ -1), cc(S + 1, -1), activeR, activeC;\n  for (int r = 0; r < h; ++r) {\n   \
    \ int x = row[r];\n    if (x < 1 || x > S || rr[x] >= 0) {\n      return std::nullopt;\n\
    \    }\n    rr[x] = r;\n  }\n  for (int c = 0; c < w; ++c) {\n    int x = col[c];\n\
    \    if (x < 1 || x > S || cc[x] >= 0) {\n      return std::nullopt;\n    }\n\
    \    cc[x] = c;\n  }\n  std::vector<Cell> avail;\n  Matrix a(h, std::vector<std::int32_t>(w));\n\
    \  for (int x = S; x > 0; --x) {\n    int r = rr[x], c = cc[x];\n    if (r >=\
    \ 0) {\n      if (c < 0 && activeC.empty()) {\n        return std::nullopt;\n\
    \      }\n      for (int j : activeC) {\n        avail.push_back({r, j});\n  \
    \    }\n    }\n    if (c >= 0) {\n      if (r < 0 && activeR.empty()) {\n    \
    \    return std::nullopt;\n      }\n      for (int i : activeR) {\n        avail.push_back({i,\
    \ c});\n      }\n    }\n    if (r >= 0 && c >= 0) {\n      a[r][c] = x;\n    }\
    \ else {\n      if (avail.empty()) {\n        return std::nullopt;\n      }\n\
    \      Cell v = avail.back();\n      avail.pop_back();\n      a[v.r][v.c] = x;\n\
    \    }\n    if (r >= 0) {\n      activeR.push_back(r);\n    }\n    if (c >= 0)\
    \ {\n      activeC.push_back(c);\n    }\n  }\n  return a;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/DistinctMarginMaximumBoard.hpp
  requiredBy:
  - tests/sequence_grid2_21.cpp
  - tests/sequence_grid2_21_samples.cpp
  timestamp: '2026-12-27 17:10:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DistinctMarginMaximumBoard.hpp
layout: document
title: "\u5168\u3066\u7570\u306A\u308B\u756A\u53F7\u3067\u6307\u5B9A\u3055\u308C\u305F\
  \u884C\u6700\u5927\u30FB\u5217\u6700\u5927\u3092\u5B9F\u73FE\u3059\u308B"
---

1 から HW をそれぞれ一度ずつ並べ、与えた列が各行の最大値、別の列が各列の最大値になる盤を一つ求める。

## API

`distinct_margin_maximum_board(row_max,col_max)`。正の行列数を指定する。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/DistinctMarginMaximumBoard.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto a=distinct_margin_maximum_board({4,3},{3,4}); assert(a && (*a)[0][1]==4);
}
~~~
{% endraw %}

## 正当性

大きい番号から置く。行列双方の最大に指定された値は交点に固定される。片方だけなら新しく使えるようになったその線のセルに置く。指定のない番号は既に両上限が有効な任意の空きセルに置け、将来の指定値は必ず以後に開く別の線へ入るので妨げない。

## 計算量・制約

時間・空間 $O(HW)$。
