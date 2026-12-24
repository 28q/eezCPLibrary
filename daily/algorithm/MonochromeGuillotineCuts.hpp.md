---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_grid_02.cpp
    title: tests/sequence_grid_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeGuillotineCuts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeGuillotineCuts.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 401, in update\n    self.update(self._resolve(pathlib.Path(included), included_from=path))\n\
    \    ~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ daily/algorithm/detail/grid_operation_base.inc: line 2: #pragma once found in\
    \ a non-first line\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeGuillotineCuts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeGuillotineCuts.hpp.html\n\
    #include \"detail/grid_operation_base.inc\"\nnamespace eez::daily::board {\nstruct\
    \ GuillotineCut{int top,left,bottom,right;bool horizontal;int boundary;};\nenum\
    \ class CutVerdict{solved,state_limit};\nstruct GuillotinePlan{CutVerdict verdict;std::vector<GuillotineCut>\
    \ cuts;};\n// Cut one current rectangular piece across completely. Terminal pieces\
    \ must be monochrome.\ninline GuillotinePlan monochrome_guillotine_cuts(const\
    \ Matrix& q,std::size_t max_states=1000000){\n    auto [h,w]=detail::shape(q);if(!h||!w)return\
    \ {CutVerdict::solved,{}};\n    bool same=true;for(auto const& r:q)for(auto v:r)if(v!=q[0][0])same=false;\n\
    \    if(same)return {CutVerdict::solved,{}};\n    using U=std::uint64_t;auto count=[](int\
    \ n){return U(n)*(n+U(1))/2;};auto hr=count(h),wc=count(w);\n    if(hr>max_states/wc)return\
    \ {CutVerdict::state_limit,{}};\n    auto id=[](int n,int a,int b){return U(a)*(2*U(n)-a+1)/2+(b-a-1);};\n\
    \    auto ix=[&](int t,int l,int b,int r){return static_cast<std::size_t>(id(h,t,b)*wc+id(w,l,r));};\n\
    \    using G=std::vector<std::vector<int>>;G dh(h,std::vector<int>(w)),dv=dh;\n\
    \    for(int i=0;i<h;++i){int x=0,y=0;for(int j=0;j<w;++j){x+=(i&&q[i][j]!=q[i-1][j]);y+=(j&&q[i][j]!=q[i][j-1]);dh[i][j]=x+(i?dh[i-1][j]:0);dv[i][j]=y+(i?dv[i-1][j]:0);}}\n\
    \    auto rect=[](const G& v,int t,int l,int b,int r){if(t==b||l==r)return false;\n\
    \        auto pref=[&](int y,int x)->std::int64_t{return y&&x?v[y-1][x-1]:0;};return\
    \ pref(b,r)-pref(t,r)-pref(b,l)+pref(t,l)!=0;};\n    struct Node{int cost,cut;};std::vector<Node>\
    \ dp(static_cast<std::size_t>(hr*wc));\n    for(int a=1;a<=h;++a)for(int b=1;b<=w;++b)for(int\
    \ t=0;t<=h-a;++t)for(int l=0;l<=w-b;++l){\n        int y=t+a,x=l+b;auto& n=dp[ix(t,l,y,x)];if(!rect(dh,t+1,l,y,x)&&!rect(dv,t,l+1,y,x))continue;\n\
    \        n.cost=std::numeric_limits<int>::max();\n        for(int k=t+1;k<y;++k){int\
    \ z=1+dp[ix(t,l,k,x)].cost+dp[ix(k,l,y,x)].cost;if(z<n.cost)n={z,k};}\n      \
    \  for(int k=l+1;k<x;++k){int z=1+dp[ix(t,l,y,k)].cost+dp[ix(t,k,y,x)].cost;if(z<n.cost)n={z,-k};}\n\
    \    }\n    struct Box{int t,l,b,r;};std::vector<Box> todo{{0,0,h,w}};GuillotinePlan\
    \ out{CutVerdict::solved,{}};\n    while(!todo.empty()){auto [t,l,b,r]=todo.back();todo.pop_back();int\
    \ k=dp[ix(t,l,b,r)].cut;if(!k)continue;\n        out.cuts.push_back({t,l,b,r,k>0,std::abs(k)});if(k>0){todo.push_back({k,l,b,r});todo.push_back({t,l,k,r});}else\
    \ {k=-k;todo.push_back({t,k,b,r});todo.push_back({t,l,b,k});}}\n    return out;\n\
    }\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/algorithm/MonochromeGuillotineCuts.hpp
  requiredBy:
  - tests/sequence_grid_02.cpp
  timestamp: '2026-12-25 01:52:22+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MonochromeGuillotineCuts.hpp
layout: document
title: "\u5358\u8272\u306E\u9577\u65B9\u5F62\u306B\u5206\u3051\u308B\u30AE\u30ED\u30C1\
  \u30F3\u5207\u65AD\u306E\u6700\u5C0F\u56DE\u6570"
---

整数色の長方形盤面に対し、現在の一片を端から端まで水平または垂直に切る。すべての片が単色になる最小切断回数と切り方を求める。

## API

`monochrome_guillotine_cuts(q,max_states=1000000)`（名前空間 `eez::daily::board`）

`GuillotinePlan{verdict,cuts}`。`solved` なら最少手順（親片の半開座標、向き、切れ目）。`state_limit` は未計算であって不可能ではない。単色または空なら上限にかかわらず切断なし。 添字は 0 始まり。

{% raw %}
~~~cpp
#include "daily/algorithm/MonochromeGuillotineCuts.hpp"
#include <cassert>
int main(){
    using namespace eez::daily::board;
    auto p=monochrome_guillotine_cuts({{1,1},{2,2}});
    assert(p.verdict==CutVerdict::solved && p.cuts.size()==1);
}
~~~
{% endraw %}

## 判定の根拠

最初の切り方を一つ選べば両側は独立な同種の問題。単色なら零回、それ以外では各切れ目について両片の最小値の和に一を足して最小を取る。異色の上下隣接・左右隣接ペアの二次元累積和により、ある片に異色があるかを定数時間で判定する。

## 計算量と契約

$S=H(H+1)W(W+1)/4$ として、上限内なら時間 $O(S(H+W))$、空間 $O(S)$。 幅ゼロの入力も行数に比例する形状検査を行う。行長が不揃いなら `invalid_argument`。各辺とセル数は `INT_MAX-1` 以下。
