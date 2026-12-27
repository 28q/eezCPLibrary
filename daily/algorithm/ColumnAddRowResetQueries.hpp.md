---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/FenwickTree.hpp
    title: "Fenwick \u6728\uFF081 \u70B9\u30FB\u533A\u9593\u52A0\u7B97\u3068\u533A\
      \u9593\u548C\uFF09"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid2_02.cpp
    title: tests/sequence_grid2_02.cpp
  - icon: ':warning:'
    path: tests/sequence_grid2_02_samples.cpp
    title: tests/sequence_grid2_02_samples.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ColumnAddRowResetQueries.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColumnAddRowResetQueries.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/ColumnAddRowResetQueries.hpp: line 3: #pragma once found in\
    \ a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/ColumnAddRowResetQueries.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ColumnAddRowResetQueries.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../data-structure/FenwickTree.hpp\"\
    \nnamespace eez::daily::board {\nstruct MatrixEdit {\n    enum class Kind{add,reset,get};Kind\
    \ kind;int i,j;std::int32_t value;\n    static MatrixEdit add(int l,int r,std::int32_t\
    \ v){return {Kind::add,l,r,v};}\n    static MatrixEdit reset(int row,std::int32_t\
    \ v){return {Kind::reset,row,0,v};}\n    static MatrixEdit get(int row,int col){return\
    \ {Kind::get,row,col,0};}\n};\ninline std::vector<std::int64_t> column_add_row_reset_queries(int\
    \ h,int w,const std::vector<MatrixEdit>& ops){\n    using K=MatrixEdit::Kind;\n\
    \    if(h<=0||w<=0||ops.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()-1))throw\
    \ std::invalid_argument(\"invalid shape or event count\");\n    int n=static_cast<int>(ops.size());std::vector<int>\
    \ latest(h,-1),slot(n,-1);\n    std::vector<std::vector<int>> at(n);std::vector<std::int64_t>\
    \ ans;\n    for(int q=0;q<n;++q){\n        auto [k,i,j,v]=ops[q];(void)v;\n  \
    \      if(k==K::add){if(i<0||i>j||j>w)throw std::invalid_argument(\"column range\"\
    );continue;}\n        if(i<0||i>=h)throw std::invalid_argument(\"row\");\n   \
    \     if(k==K::reset){latest[i]=q;continue;}\n        if(k!=K::get||j<0||j>=w)throw\
    \ std::invalid_argument(\"column\");\n        if(latest[i]>=0)at[latest[i]].push_back(q);\n\
    \        slot[q]=static_cast<int>(ans.size());ans.push_back(0);\n    }\n    eez::daily::FenwickTree<std::int64_t>\
    \ bit(w);\n    for(int q=0;q<n;++q){\n        auto [k,i,j,v]=ops[q];\n       \
    \ if(k==K::add){if(i<j){bit.add(i,v);if(j<w)bit.add(j,-std::int64_t(v));}}\n \
    \       else if(k==K::reset){for(int z:at[q])ans[slot[z]]=v-bit.prefix_sum(ops[z].j+1);}\n\
    \        else ans[slot[q]]+=bit.prefix_sum(j+1);\n    }\n    return ans;\n}\n\
    } // namespace eez::daily::board\n"
  dependsOn:
  - daily/data-structure/FenwickTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ColumnAddRowResetQueries.hpp
  requiredBy:
  - tests/sequence_grid2_02.cpp
  - tests/sequence_grid2_02_samples.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ColumnAddRowResetQueries.hpp
layout: document
title: "\u5217\u533A\u9593\u3078\u306E\u52A0\u7B97\u30FB\u884C\u5168\u4F53\u306E\u521D\
  \u671F\u5316\u5F8C\u306E\u70B9\u306E\u5024"
---

全0の整数行列で、連続する列への全行加算、指定行全体を定数にする代入、セル値照会が順に与えられる。全照会への答えを求める。

## API

`column_add_row_reset_queries(h,w,ops)`。`MatrixEdit::add(l,r,value)` は半開列区間、`reset(row,value)` は行代入、`get(row,col)` は照会。加算量・代入値は32ビット。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/ColumnAddRowResetQueries.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    using E=MatrixEdit;
    auto ans=column_add_row_reset_queries(2,3,{E::add(0,2,3),E::reset(1,9),E::add(1,3,-4),E::get(1,1)});
    assert(ans.front()==5);
}
~~~
{% endraw %}

## 正当性

照会を直前の同行代入に紐づけ、代入時点の列加算累計を引く。照会時に同列の現在の累計を足すと、代入後の差分だけが残る。列区間加算は両端の差分をFenwick木で管理する。

## 計算量・制約

操作数 $Q$ として時間 $O(H+W+Q\log(W+1))$、領域 $O(H+W+Q)$。$1\le H,W$、$Q<2^{31}$。
