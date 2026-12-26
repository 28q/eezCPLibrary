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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingRookCellChain.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingRookCellChain.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/IncreasingRookCellChain.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/IncreasingRookCellChain.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncreasingRookCellChain.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n\nnamespace eez::daily::board\
    \ {\ninline std::vector<Cell> increasing_rook_cell_chain(const Matrix& g){\n \
    \   auto [h,w]=detail::shape(g);int n=h*w;if(n==0)return {};\n    std::vector<int>\
    \ idx(n),dist(n),pre(n,-1),row(h,-1),col(w,-1);\n    for(int p=0;p<n;++p)idx[p]=p;\n\
    \    auto val=[&](int p){return g[p/w][p%w];};\n    std::sort(idx.begin(),idx.end(),[&](int\
    \ a,int b){return val(a)<val(b);});\n    auto best=[&](int a,int b){return a<0?b:b<0?a:dist[a]>=dist[b]?a:b;};\n\
    \    int finish=-1;\n    for(int i=0;i<n;){int j=i+1;while(j<n&&val(idx[j])==val(idx[i]))++j;\n\
    \        for(int k=i;k<j;++k){int p=idx[k];pre[p]=best(row[p/w],col[p%w]);dist[p]=1+(pre[p]<0?0:dist[pre[p]]);}\n\
    \        for(int k=i;k<j;++k){int p=idx[k];row[p/w]=best(row[p/w],p);col[p%w]=best(col[p%w],p);finish=best(finish,p);}\n\
    \        i=j;\n    }\n    std::vector<Cell> path;for(int p=finish;p>=0;p=pre[p])path.push_back({p/w,p%w});std::reverse(path.begin(),path.end());return\
    \ path;\n}\n} // namespace eez::daily::board\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/IncreasingRookCellChain.hpp
  requiredBy:
  - tests/sequence_grid2_02.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IncreasingRookCellChain.hpp
layout: document
title: "\u540C\u884C\u30FB\u540C\u5217\u3067\u5024\u3092\u5897\u3084\u3057\u306A\u304C\
  \u3089\u9032\u3080\u6700\u9577\u306E\u5217"
---

整数行列の任意のセルから始め、同じ行または同じ列の任意のより大きな値へ移れる。訪問するセル数が最大となる経路を一つ求める。

## API

`increasing_rook_cell_chain(g)`。任意の32ビット整数と等値を許す。空なら空列。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/IncreasingRookCellChain.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto p=increasing_rook_cell_chain({{3,1},{3,4}});
    assert(p.size()==2);
}
~~~
{% endraw %}

## 正当性

値の小さい順に処理し、各行・列に既に確定した最長経路の終点を保存する。等しい値は移動禁止なので同値グループを一括計算してから更新する。最良の前駆をたどれば最大長の経路を復元できる。

## 計算量・制約

セル数 $N=HW$ に対し時間 $O(N\log N)$、領域 $O(N)$。幅0では形状検査 $O(H)$。
