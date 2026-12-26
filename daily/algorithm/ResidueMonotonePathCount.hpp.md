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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueMonotonePathCount.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueMonotonePathCount.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ResidueMonotonePathCount.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueMonotonePathCount.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueMonotonePathCount.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline int residue_monotone_path_count(const Matrix& a,int k,int target,int\
    \ mod){\n    auto [h,w]=detail::shape(a);if(!h||!w||k<=0||mod<=0)throw std::invalid_argument(\"\
    invalid shape/modulus\");\n    auto norm=[k](int x){int y=x%k;return y<0?y+k:y;};\n\
    \    std::vector<std::vector<int>> dp(w,std::vector<int>(k));std::vector<int>\
    \ next(k);\n    for(int r=0;r<h;++r)for(int c=0;c<w;++c){\n        int shift=norm(a[r][c]);if(r==0&&c==0){dp[0][shift]=1%mod;continue;}\n\
    \        for(int j=0;j<k;++j){\n            auto ways=std::int64_t(dp[c][j])+(c?dp[c-1][j]:0);\n\
    \            int at=j>=k-shift?j-(k-shift):j+shift;\n            next[at]=static_cast<int>(ways>=mod?ways-mod:ways);\n\
    \        }\n        dp[c].swap(next);\n    }\n    return dp.back()[norm(target)];\n\
    }\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/ResidueMonotonePathCount.hpp
  requiredBy:
  - tests/sequence_grid2_02.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ResidueMonotonePathCount.hpp
layout: document
title: "\u7D4C\u8DEF\u548C\u304C\u6307\u5B9A\u306E\u4F59\u308A\u306B\u306A\u308B\u5358\
  \u8ABF\u8DEF\u3092\u6570\u3048\u308B"
---

整数の長方形格子と正整数 K が与えられる。右・下だけの左上から右下への経路のうち、通るセル値の総和が K を法として指定値になる本数を求める。

## API

`residue_monotone_path_count(a,k,target,mod)`。入力のセル値と目標は負でもよい。mod は正の32ビット符号付き整数。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ResidueMonotonePathCount.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert(residue_monotone_path_count({{1,-2},{2,1}},3,1,100)==1);
}
~~~
{% endraw %}

## 正当性

終端セルと総和の余りで経路を分類する。左および上から来る経路は排反で、現在値の加算は余りを一対一に回す。したがって二つの前駆の個数を足し、対応する余りに格納すればよい。

## 計算量・制約

時間 $O(HWK)$、領域 $O(WK)$。非空長方形に限る。
