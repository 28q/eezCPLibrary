---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_02.cpp
    title: tests/sequence_grid2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LateralCostRowSelection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LateralCostRowSelection.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/LateralCostRowSelection.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/LateralCostRowSelection.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LateralCostRowSelection.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t lateral_cost_row_selection(const Matrix& points,const\
    \ std::vector<std::int32_t>& costs){\n    auto [h,w]=detail::shape(points);if(!h||!w||costs.size()!=static_cast<std::size_t>(h-1))throw\
    \ std::invalid_argument(\"shape\");\n    std::vector<std::int64_t> dp(points[0].begin(),points[0].end());\n\
    \    for(int i=1;i<h;++i){\n        int c=costs[i-1];if(c<0)throw std::invalid_argument(\"\
    negative cost\");\n        for(int j=1;j<w;++j)dp[j]=std::max(dp[j],dp[j-1]-c);\n\
    \        for(int j=w-1;j>0;--j)dp[j-1]=std::max(dp[j-1],dp[j]-c);\n        for(int\
    \ j=0;j<w;++j)dp[j]+=points[i][j];\n    }\n    return *std::max_element(dp.begin(),dp.end());\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/LateralCostRowSelection.hpp
  requiredBy:
  - tests/sequence_grid2_02.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LateralCostRowSelection.hpp
layout: document
title: "\u9023\u7D9A\u884C\u306E\u9078\u629E\u5217\u9593\u306E\u7D76\u5BFE\u5DEE\u8CBB\
  \u7528\u4ED8\u304D\u884C\u5225\u9078\u629EDP"
---

整数の得点表から各行ちょうど一セルを選ぶ。次行に移るとき、列の違いの絶対値と指定された単価の積だけ費用を払う。合計得点から費用を引いた最大値を求める。

## API

`lateral_cost_row_selection(points,costs)`。非空表、行間単価は非負の32ビット整数で $H-1$ 個。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/LateralCostRowSelection.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(lateral_cost_row_selection({{4,0},{0,5}},{2})==7);
}
~~~
{% endraw %}

## 正当性

前行の列から今行の列への到着価値を、左から伝播する場合と右から伝播する場合に分ける。1列移るごとに単価を引いた値とその列から直接来る値の大きい方を保てば全出発列を考慮できる。

## 計算量・制約

時間 $O(HW)$、領域 $O(W)$。結果は符号付き64ビット。
