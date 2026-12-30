---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_01.cpp
    title: tests/sequence_grid2_01.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_01_samples.cpp
    title: tests/sequence_grid2_01_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RowQuotaHarvest.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowQuotaHarvest.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/RowQuotaHarvest.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/RowQuotaHarvest.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RowQuotaHarvest.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::int64_t row_quota_harvest(const Matrix& value,const std::vector<int>&\
    \ limit){\n    auto [h,w]=detail::shape(value);\n    if(h==0||w==0||static_cast<std::size_t>(h)!=limit.size())throw\
    \ std::invalid_argument(\"invalid dimensions\");\n    constexpr auto inf=std::numeric_limits<std::int64_t>::min();\n\
    \    std::vector<std::int64_t> above(w,inf);above[0]=0;\n    for(int r=0;r<h;++r){\n\
    \        if(limit[r]<0)throw std::invalid_argument(\"negative quota\");\n    \
    \    int k=std::min(w,limit[r]);std::vector<std::int64_t> left(k+1,inf);\n   \
    \     for(int c=0;c<w;++c){\n            left[0]=std::max(left[0],above[c]);\n\
    \            for(int j=k;j>0;--j)if(left[j-1]!=inf)left[j]=std::max(left[j],left[j-1]+value[r][c]);\n\
    \            above[c]=*std::max_element(left.begin(),left.end());\n        }\n\
    \    }\n    return above.back();\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/RowQuotaHarvest.hpp
  requiredBy:
  - tests/sequence_grid2_01_samples.cpp
  - tests/sequence_grid2_01.cpp
  timestamp: '2026-12-27 01:46:33+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RowQuotaHarvest.hpp
layout: document
title: "\u884C\u3054\u3068\u306E\u9078\u629E\u6570\u4E0A\u9650\u4ED8\u304D\u53F3\u4E0B\
  \u5358\u8ABF\u8DEF\u306E\u6700\u5927\u91CD\u307F\u548C"
---

各セルに一つの価値と行ごとの回収上限がある。左上から右・下だけで右下まで進み、通ったセルの品を任意に回収するときの最大合計価値を求める。

## API

`row_quota_harvest(value,limit)`。非空長方形 `Matrix`、非負 int の上限が各行に1個。負の価値は取らなくてよい。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/RowQuotaHarvest.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(row_quota_harvest({{3,4},{1,2}},{1,1})==6);
}
~~~
{% endraw %}

## 正当性

現在行の取得数別の最良値を左から更新する。上から入れば同じ行での取得数は0へリセットされるため、上のセルは最大値一つだけを保存する。同じ列で個数を降順更新すれば同じ品を二度選ばない。

## 計算量・制約

横幅 $W$、各行の上限を幅で切った最大を $K$ として時間 $O(HW(K+1))$、領域 $O(W+K)$。盤の形状検査込み。
