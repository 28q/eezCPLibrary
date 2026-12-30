---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/LazySegmentTree.hpp
    title: "\u9045\u5EF6\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u533A\u9593\u4F5C\
      \u7528\u30FB\u533A\u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/SegmentTree.hpp
    title: "\u30BB\u30B0\u30E1\u30F3\u30C8\u6728\uFF08\u70B9\u66F4\u65B0\u30FB\u533A\
      \u9593\u7A4D\u30FB\u5883\u754C\u63A2\u7D22\uFF09"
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FallingHorizontalBars.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingHorizontalBars.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/FallingHorizontalBars.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/daily/algorithm/FallingHorizontalBars.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingHorizontalBars.hpp\n\
    #pragma once\n#include \"detail/grid_operation_base.inc\"\n#include \"../data-structure/LazySegmentTree.hpp\"\
    \nnamespace eez::daily::board {\nstruct HorizontalBar {int row,left,right;};\n\
    inline std::vector<int> falling_horizontal_bars(int h,int w,const std::vector<HorizontalBar>&\
    \ bars){\n    if(h<=0||w<=0||bars.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()/2))throw\
    \ std::invalid_argument(\"board or bar count\");\n    int n=static_cast<int>(bars.size());if(!n)return\
    \ {};\n    std::vector<int> x,order(n),ans(n);\n    for(int i=0;i<n;++i){\n  \
    \      auto [r,l,b]=bars[i];if(r<0||r>=h||l<0||l>=b||b>w)throw std::invalid_argument(\"\
    bar bounds\");\n        x.push_back(l);x.push_back(b);order[i]=i;\n    }\n   \
    \ std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \    std::sort(order.begin(),order.end(),[&](int i,int j){\n        return bars[i].row!=bars[j].row?bars[i].row>bars[j].row:bars[i].left<bars[j].left;});\n\
    \    auto mn=[](int a,int b){return std::min(a,b);};\n    auto assign=[](int a,int){return\
    \ a;};\n    eez::daily::LazySegmentTree<int,int,decltype(mn),decltype(assign),decltype(assign)>\
    \ top(x.size()-1,h,mn,assign,assign);\n    int prev=-1;\n    for(int i:order){\n\
    \        auto [r,l,b]=bars[i];if(prev>=0&&bars[prev].row==r&&bars[prev].right>l)throw\
    \ std::invalid_argument(\"overlapping bars\");\n        auto a=std::lower_bound(x.begin(),x.end(),l)-x.begin(),z=std::lower_bound(x.begin(),x.end(),b)-x.begin();\n\
    \        ans[i]=top.fold(a,z)-1;top.apply(a,z,ans[i]);prev=i;\n    }\n    return\
    \ ans;\n}\n} // namespace eez::daily::board\n"
  dependsOn:
  - daily/data-structure/LazySegmentTree.hpp
  - daily/data-structure/SegmentTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FallingHorizontalBars.hpp
  requiredBy:
  - tests/sequence_grid2_02_samples.cpp
  - tests/sequence_grid2_02.cpp
  timestamp: '2026-12-27 02:05:48+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FallingHorizontalBars.hpp
layout: document
title: "\u4E92\u3044\u306B\u91CD\u306A\u3089\u306A\u3044\u6C34\u5E73\u533A\u9593\u306E\
  \u5782\u76F4\u79FB\u52D5\u5F8C\u306E\u505C\u6B62\u5EA7\u6A19"
---

長方形の盤に重ならない横棒を置き、他の棒や床に支えられるまで全てを下へ落とす。すべてが停止したときの各棒の行番号を求める。

## API

`falling_horizontal_bars(h,w,bars)`。各 `HorizontalBar{row,left,right}` は列の半開区間で、行は上から数える。初期に重なる棒は拒否。

名前空間は `eez::daily::board`。座標は0始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/FallingHorizontalBars.hpp"
#include <cassert>
int main() {
    using namespace eez::daily::board;
    auto r=falling_horizontal_bars(8,10,{{0,0,4},{5,2,3},{2,5,7}});
    assert((r==std::vector<int>{6,7,7}));
}
~~~
{% endraw %}

## 正当性

下の棒は上の棒に押し下げられない。初期に下にあるものから確定すれば、現在の範囲を支える障害物の最上行の一つ上が停止行である。全ての棒端で座標圧縮し、区間最小値・区間代入を行う。

## 計算量・制約

棒数 $B$ に対し時間 $O(B\log B)$、追加領域 $O(B)$。盤の面積を確保しない。
