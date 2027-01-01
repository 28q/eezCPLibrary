---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_28.cpp
    title: tests/sequence_grid2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_28_samples.cpp
    title: tests/sequence_grid2_28_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RowRangeRectangle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowRangeRectangle.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RowRangeRectangle.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RowRangeRectangle.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowRangeRectangle.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include <deque>\n\
    namespace eez::daily::board {\ninline int row_range_rectangle(const Matrix &a,\
    \ std::int64_t k) {\n  auto [h, w] = detail::shape(a);\n  if (k < 0) {\n    throw\
    \ std::invalid_argument(\"negative span\");\n  }\n  std::vector<int> width(h *\
    \ w);\n  for (int r = 0; r < h; ++r) {\n    std::deque<int> mn, mx;\n    int l\
    \ = 0;\n    for (int c = 0; c < w; ++c) {\n      while (!mn.empty() && a[r][mn.back()]\
    \ >= a[r][c]) {\n        mn.pop_back();\n      }\n      while (!mx.empty() &&\
    \ a[r][mx.back()] <= a[r][c]) {\n        mx.pop_back();\n      }\n      mn.push_back(c);\n\
    \      mx.push_back(c);\n      while (std::int64_t(a[r][mx.front()]) - a[r][mn.front()]\
    \ > k) {\n        if (mn.front() == l) {\n          mn.pop_front();\n        }\n\
    \        if (mx.front() == l) {\n          mx.pop_front();\n        }\n      \
    \  ++l;\n      }\n      width[r * w + c] = c - l + 1;\n    }\n  }\n  int ans =\
    \ 0;\n  for (int c = 0; c < w; ++c) {\n    std::vector<std::pair<int, int>> st;\n\
    \    for (int r = 0; r <= h; ++r) {\n      int x = r == h ? 0 : width[r * w +\
    \ c], l = r;\n      while (!st.empty() && st.back().second >= x) {\n        auto\
    \ [p, v] = st.back();\n        st.pop_back();\n        ans = std::max(ans, v *\
    \ (r - p));\n        l = p;\n      }\n      st.emplace_back(l, x);\n    }\n  }\n\
    \  return ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RowRangeRectangle.hpp
  requiredBy:
  - tests/sequence_grid2_28_samples.cpp
  - tests/sequence_grid2_28.cpp
  timestamp: '2026-12-27 17:55:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RowRangeRectangle.hpp
layout: document
title: "\u5404\u884C\u306E\u5024\u306E\u632F\u5E45\u304C\u4E0A\u9650\u5185\u3068\u306A\
  \u308B\u6700\u5927\u77E9\u5F62"
---

整数行列と上限 K に対し、含まれる各行で最大値と最小値の差が K 以下となる軸平行部分矩形の最大面積を求める。

## API

`row_range_rectangle(matrix,k)`。K は非負。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowRangeRectangle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(row_range_rectangle({{1,2,7},{9,9,3}},1)==4);
}
~~~
{% endraw %}

## 正当性

各行を左から走査し、最大・最小の単調キューで各右端の有効な最大幅を求める。右端を固定すると行をまたぐ矩形の幅はその行区間の最小幅。幅を高さとみなすヒストグラムの最大長方形で全行区間を調べられる。

## 計算量・制約

時間・空間ともに $O(HW)$。
