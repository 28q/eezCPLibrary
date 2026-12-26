---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MatrixRankCompression.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatrixRankCompression.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/MatrixRankCompression.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/MatrixRankCompression.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MatrixRankCompression.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../data-structure/UnionFind.hpp\"\
    \nnamespace eez::daily::board {\ninline Matrix matrix_rank_compression(const Matrix&\
    \ a){\n    auto [h,w]=detail::shape(a);int n=h*w;Matrix out(h,std::vector<std::int32_t>(w));if(!n)return\
    \ out;\n    std::vector<int> idx(n),rr(h),cc(w),fr(h,-1),fc(w,-1),rank(n);\n \
    \   for(int i=0;i<n;++i)idx[i]=i;\n    auto val=[&](int i){return a[i/w][i%w];};\n\
    \    std::sort(idx.begin(),idx.end(),[&](int i,int j){return val(i)<val(j);});eez::daily::UnionFind\
    \ uf(n);\n    for(int l=0;l<n;){\n        int end=l+1;while(end<n&&val(idx[end])==val(idx[l]))++end;\n\
    \        for(int p=l;p<end;++p){\n            int i=idx[p],r=i/w,c=i%w;\n    \
    \        if(fr[r]>=0)uf.merge(i,fr[r]);\n            if(fc[c]>=0)uf.merge(i,fc[c]);\n\
    \            fr[r]=i;fc[c]=i;\n        }\n        for(int p=l;p<end;++p){int i=idx[p],t=uf.leader(i);rank[t]=std::max(rank[t],1+std::max(rr[i/w],cc[i%w]));}\n\
    \        for(int p=l;p<end;++p){int i=idx[p],r=i/w,c=i%w,t=rank[uf.leader(i)];\n\
    \            out[r][c]=t;rr[r]=std::max(rr[r],t);cc[c]=std::max(cc[c],t);fr[r]=fc[c]=-1;\n\
    \        }\n        l=end;\n    }\n    return out;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/data-structure/UnionFind.hpp
  isVerificationFile: false
  path: daily/algorithm/MatrixRankCompression.hpp
  requiredBy:
  - tests/sequence_grid2_02.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MatrixRankCompression.hpp
layout: document
title: "\u540C\u884C\u30FB\u540C\u5217\u306E\u5927\u5C0F\u3068\u7B49\u53F7\u3092\u4FDD\
  \u5B58\u3059\u308B\u6700\u5C0F\u306E\u9806\u4F4D\u884C\u5217"
---

各行と各列の任意の2セルについて、元の大小・等号をちょうど保つよう正整数の順位を付ける。成分ごとに最小の順位表を求める。

## API

`matrix_rank_compression(a)` は同じ形の `Matrix` を返す。同値でも行または列を共有する等号の連鎖が無い限り同じ順位を強要しない。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MatrixRankCompression.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    assert((matrix_rank_compression({{3,3},{2,1}})==Matrix{{3,3},{2,1}}));
}
~~~
{% endraw %}

## 正当性

同じ値を持つセルのうち行・列を共有するものをDSUでまとめる。成分に必要な下限は、触れる全行・全列での小さい値の最高順位に1を足した最大値。同値グループを一括して確定すればこの下限を達成し、値に関する帰納法で全成分の最小性が従う。

## 計算量・制約

セル数 $N=HW$ に対し時間 $O(N\log N)$、領域 $O(N)$。幅0では形状検査と出力に $O(H)$。
