---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_24.cpp
    title: tests/sequence_grid2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_24_samples.cpp
    title: tests/sequence_grid2_24_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CoveredRowColumnSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoveredRowColumnSelection.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/CoveredRowColumnSelection.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/CoveredRowColumnSelection.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoveredRowColumnSelection.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::pair<int, std::vector<int>> covered_row_column_selection(const\
    \ Bits &a, int k) {\n  auto [h, w] = detail::bits(a);\n  if (k < 0 || k > w) {\n\
    \    throw std::invalid_argument(\"column budget\");\n  }\n  if (w > 22) {\n \
    \   throw std::length_error(\"subset width\");\n  }\n  int M = 1 << w;\n  std::vector<int>\
    \ dp(M);\n  for (auto &row : a) {\n    int m = 0;\n    for (int i = 0; i < w;\
    \ ++i) {\n      if (row[i] == '1') {\n        m |= 1 << i;\n      }\n    }\n \
    \   ++dp[m];\n  }\n  for (int i = 0; i < w; ++i) {\n    for (int m = 0; m < M;\
    \ ++m) {\n      if (m >> i & 1) {\n        dp[m] += dp[m ^ (1 << i)];\n      }\n\
    \    }\n  }\n  int v = -1, bm = 0;\n  for (int m = 0; m < M; ++m) {\n    if (std::popcount(unsigned(m))\
    \ == k && dp[m] > v) {\n      v = dp[m];\n      bm = m;\n    }\n  }\n  std::vector<int>\
    \ cols;\n  for (int i = 0; i < w; ++i) {\n    if (bm >> i & 1) {\n      cols.push_back(i);\n\
    \    }\n  }\n  return {v, cols};\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/CoveredRowColumnSelection.hpp
  requiredBy:
  - tests/sequence_grid2_24.cpp
  - tests/sequence_grid2_24_samples.cpp
  timestamp: '2026-12-27 17:31:54+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CoveredRowColumnSelection.hpp
layout: document
title: "\u3061\u3087\u3046\u3069 K \u5217\u3067 1 \u3092\u3059\u3079\u3066\u8986\u3048\
  \u308B\u884C\u6570\u3092\u6700\u5927\u5316\u3059\u308B"
---

二値行列と列の選択数 K に対し、行内の全ての 1 が選択列に入る行の数の最大値と列集合を求める。1 が一つもない行も覆われる。

## API

`covered_row_column_selection(bits,k)`。列数は22以下、Kは0以上列数以下。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/CoveredRowColumnSelection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=covered_row_column_selection({"100","101","000"},2); assert(p.first==3 && p.second.size()==2);
}
~~~
{% endraw %}

## 正当性

行を 1 の列集合のビットマスクに集約する。部分集合ゼータ変換で、選択マスクの部分集合にある全行の頻度和を一度に求め、要素数 K の中で最大を選ぶ。

## 計算量・制約

時間 $O(HW+W2^W)$、空間 $O(2^W+W)$。
