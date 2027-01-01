---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/weighted_box_maximum_depth.cpp
    title: benchmarks/weighted_box_maximum_depth.cpp
  - icon: ':warning:'
    path: tests/weighted_box_maximum_depth.cpp
    title: tests/weighted_box_maximum_depth.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/WeightedBoxMaximumDepth.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/WeightedBoxMaximumDepth.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/geometry/WeightedBoxMaximumDepth.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/geometry/WeightedBoxMaximumDepth.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/WeightedBoxMaximumDepth.hpp\n\
    #pragma once\n#include <algorithm>\n#include <array>\n#include <cmath>\n#include\
    \ <cstdint>\n#include <limits>\n#include <set>\n#include <span>\n#include <stdexcept>\n\
    #include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Maximizes the sum of signed weights of 3D half-open boxes covering a\
    \ point.\nstruct WeightedBoxMaximumDepth {\n    using Coordinate = std::int64_t;\n\
    \    using Wide = __int128_t;\n    using Point = std::array<Coordinate,3>;\n \
    \   struct Box { Point lower, upper; Coordinate weight; };\n    struct Result\
    \ {\n        Wide value=0;\n        Point point{std::numeric_limits<Coordinate>::max(),0,0};\n\
    \    };\n    enum class Backend { Automatic, ActiveSections, Slabs };\n    struct\
    \ Options {Backend backend=Backend::Automatic;int slab_block=0;};\n    static\
    \ constexpr int max_boxes=1<<24;\n\nprivate:\n    using I=Coordinate;\n    using\
    \ W=Wide;\n    struct Item {Point l,r;I w;};\n    struct Candidate {W val=0;Point\
    \ p{std::numeric_limits<I>::max(),0,0};};\n    struct Event {I z;int id,sign;};\n\
    \    struct RangeMax {\n     int n=0;std::vector<W>top,lazy;std::vector<int>arg;\n\
    \     void init(int m){\n       n=m;top.assign(4ULL*n,0);lazy.assign(4ULL*n,0);arg.resize(4ULL*n);\n\
    \       auto go=[&](auto&&self,int v,int l,int r)->void{\n          arg[v]=l;int\
    \ k=l+(r-l)/2;if(r-l>1){self(self,v*2,l,k);self(self,v*2+1,k,r);}\n       };go(go,1,0,n);\n\
    \     }\n     void add(int a,int b,W d){\n       if(!d||a>=b)return;\n       auto\
    \ go=[&](auto&& self,int v,int l,int r)->void{\n          if(a<=l&&r<=b){top[v]+=d;lazy[v]+=d;return;}\n\
    \          int k=l+(r-l)/2;\n          if(a<k)self(self,v*2,l,k);\n          if(k<b)self(self,v*2+1,k,r);\n\
    \          int j=top[2*v]>=top[2*v+1]?2*v:2*v+1;\n          top[v]=top[j]+lazy[v];arg[v]=arg[j];\n\
    \       };go(go,1,0,n);\n     }\n     std::pair<W,int> best()const{return {top[1],arg[1]};}\n\
    \    };\n    static std::vector<I> unique_coords(std::vector<I>a){std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());return\
    \ a;}\n    static int ix(const std::vector<I>&a,I x){return int(std::lower_bound(a.begin(),a.end(),x)-a.begin());}\n\
    \    static std::vector<I> cuts(const std::vector<Item>&b,int x,int B){\n    \
    \ std::vector<I>q;q.reserve(2*b.size());for(const auto& t:b){q.push_back(t.l[x]);q.push_back(t.r[x]);}std::sort(q.begin(),q.end());\n\
    \     std::vector<I>a{q.front()};int count=0;\n     for(int i=0;i<int(q.size());){int\
    \ j=i+1;while(j<int(q.size())&&q[j]==q[i])j++;\n       if(i>0&&j<int(q.size())){if(count+j-i>B){a.push_back(q[i]);count=0;}else\
    \ count+=j-i;}\n       i=j;\n     }\n     a.push_back(q.back());return a;\n  \
    \  }\n    static std::pair<int,W> choose_sweep(const std::vector<Item>&b){\n \
    \    std::array<W,3>score{};\n     for(int d=0;d<3;d++){\n       std::vector<I>q;for(auto\
    \ a:b){q.push_back(a.l[d]);q.push_back(a.r[d]);}q=unique_coords(std::move(q));\n\
    \       for(auto a:b)score[d]+=ix(q,a.r[d])-ix(q,a.l[d]);\n     }\n     const\
    \ auto p=std::min_element(score.begin(),score.end());\n     return {int(p-score.begin()),*p};\n\
    \    }\n    static std::vector<Event> order_events(const std::vector<Item>&b,int\
    \ z){\n     std::vector<Event>out;out.reserve(2*b.size());\n     for(int i=0;i<int(b.size());i++){out.push_back({b[i].l[z],i,1});out.push_back({b[i].r[z],i,-1});}\n\
    \     std::sort(out.begin(),out.end(),[](auto a,auto b){return a.z<b.z;});return\
    \ out;\n    }\n    // Sweep z slabs, maintaining sorted x events of the active\
    \ boxes.\n    static Candidate section_solution(const std::vector<Item>& b,int\
    \ z){\n       Candidate ans;\n       const int x=(z+1)%3,y=(z+2)%3;\n       auto\
    \ ez=order_events(b,z);\n       const int n=b.size();\n       std::vector<I>ys;\n\
    \       for(auto a:b){ys.push_back(a.l[y]);ys.push_back(a.r[y]);}ys=unique_coords(std::move(ys));\n\
    \       std::vector<std::pair<int,int>>ry(n);\n       for(int i=0;i<n;i++)ry[i]={ix(ys,b[i].l[y]),ix(ys,b[i].r[y])};\n\
    \       std::set<std::tuple<I,int,int>>active;\n       RangeMax tree;tree.init(int(ys.size())-1);\n\
    \       for(int k=0;k<int(ez.size());){\n         I val=ez[k].z;int r=k;\n   \
    \      for(;r<int(ez.size())&&ez[r].z==val;r++){\n           int a=ez[r].id,s=ez[r].sign;\n\
    \           if(s>0){active.emplace(b[a].l[x],a,1);active.emplace(b[a].r[x],a,-1);}\n\
    \           else{active.erase({b[a].l[x],a,1});active.erase({b[a].r[x],a,-1});}\n\
    \         }\n         k=r;if(active.empty())continue;\n         for(auto t=active.begin();t!=active.end();){\n\
    \           I u=std::get<0>(*t);\n           do{\n             auto[at,id,d]=*t++;const\
    \ auto[a,c]=ry[id];\n             tree.add(a,c,W(d)*b[id].w);\n           }while(t!=active.end()&&std::get<0>(*t)==u);\n\
    \           if(t!=active.end()){\n             auto[w,j]=tree.best();\n      \
    \       if(w>ans.val){ans.val=w;ans.p[z]=val;ans.p[x]=u;ans.p[y]=ys[j];}\n   \
    \        }\n         }\n       }\n       return ans;\n    }\n    struct SlabPlan\
    \ {int x=0; W price=0; std::vector<I> endpoints;};\n\n    static SlabPlan plan_slabs(const\
    \ std::vector<Item>& b,int block){\n       SlabPlan best;\n       for(int x=0;x<3;++x){\n\
    \          auto c=cuts(b,x,block);\n          W price=W(c.size())*b.size();\n\
    \          for(const auto& q:b){\n             const int l=int(std::upper_bound(c.begin(),c.end(),q.l[x])-c.begin())-1;\n\
    \             const int r=int(std::lower_bound(c.begin(),c.end(),q.r[x])-c.begin());\n\
    \             price+=r-l+W(block)*(int(c[l]!=q.l[x])+int(c[r]!=q.r[x]));\n   \
    \       }\n          if(best.endpoints.empty() || price<best.price)best={x,price,std::move(c)};\n\
    \       }\n       return best;\n    }\n\n    // Long boxes contribute an x-independent\
    \ function F(y). Short boxes\n    // contribute max_x S(x,y), recomputed only\
    \ when a short box enters/leaves.\n    static Candidate slab_solution(const std::vector<Item>&b,const\
    \ SlabPlan& plan){\n     const int x=plan.x,y=(x+1)%3,z=(x+2)%3;\n     const auto&\
    \ cx=plan.endpoints;\n     Candidate ans;\n     const auto ez=order_events(b,z);\n\
    \     for(int g=0;g+1<int(cx.size());g++){\n       I a=cx[g],c=cx[g+1];std::vector<I>ys,ys_short,xs{a,c};std::vector<int>ids,shorts;\n\
    \       std::vector<int>in(b.size(),-1),kind(b.size(),-1);\n       for(int i=0;i<int(b.size());i++)if(b[i].l[x]<c&&a<b[i].r[x]){\n\
    \          in[i]=ids.size();ids.push_back(i);ys.push_back(b[i].l[y]);ys.push_back(b[i].r[y]);\n\
    \          if(a<b[i].l[x]||b[i].r[x]<c){\n             kind[i]=shorts.size();shorts.push_back(i);\n\
    \             ys_short.push_back(b[i].l[y]);ys_short.push_back(b[i].r[y]);xs.push_back(std::max(a,b[i].l[x]));xs.push_back(std::min(c,b[i].r[x]));\n\
    \          }\n       }\n       if(ids.empty())continue;\n\n       ys=unique_coords(std::move(ys));ys_short.push_back(ys.front());ys_short.push_back(ys.back());ys_short=unique_coords(std::move(ys_short));\n\
    \       xs=unique_coords(std::move(xs));\n       std::vector<int>iyshort;for(auto\
    \ v:ys_short)iyshort.push_back(ix(ys,v));\n       std::vector<std::pair<int,int>>yy;\n\
    \       for(int i:ids)yy.emplace_back(ix(ys,b[i].l[y]),ix(ys,b[i].r[y]));\n  \
    \     std::vector<std::pair<int,int>>xx;\n       std::vector<Event>ey;\n     \
    \  for(int i:shorts){\n         ey.push_back({b[i].l[y],kind[i],1});ey.push_back({b[i].r[y],kind[i],-1});\n\
    \         xx.emplace_back(ix(xs,std::max(a,b[i].l[x])),ix(xs,std::min(c,b[i].r[x])));\n\
    \       }\n       std::sort(ey.begin(),ey.end(),[](auto p,auto q){return p.z<q.z;});\n\
    \       std::vector<bool>on(shorts.size());\n       std::vector<W>old(ys_short.size()-1);\n\
    \       std::vector<int>arg(ys_short.size()-1,0);\n       RangeMax full,xTree;full.init(int(ys.size())-1);\n\
    \       auto set_short_profile=[&]{\n          xTree.init(int(xs.size())-1);\n\
    \          std::size_t e=0;\n          for(int i=0;i+1<int(ys_short.size());i++){\n\
    \            for(;e<ey.size()&&ey[e].z==ys_short[i];e++)if(on[ey[e].id]){\n  \
    \             const auto[p,q]=xx[ey[e].id];xTree.add(p,q,W(ey[e].sign)*b[shorts[ey[e].id]].w);\n\
    \            }\n            auto[v,j]=xTree.best();arg[i]=j;\n            full.add(iyshort[i],iyshort[i+1],v-old[i]);old[i]=v;\n\
    \          }\n       };\n       for(int k=0;k<int(ez.size());){\n         I t=ez[k].z;int\
    \ r=k;bool changed=false;\n         for(;r<int(ez.size())&&ez[r].z==t;r++){\n\
    \           const int i=ez[r].id,f=in[i];\n           if(f<0)continue;\n     \
    \      if(kind[i]>=0){on[kind[i]]=ez[r].sign>0;changed=true;}\n           else{const\
    \ auto[l,u]=yy[f];full.add(l,u,W(ez[r].sign)*b[i].w);}\n         }\n         k=r;\n\
    \         if(changed)set_short_profile();\n         if(k<int(ez.size())){\n  \
    \         auto[w,iy]=full.best();\n           if(w>ans.val){\n              int\
    \ i=int(std::upper_bound(iyshort.begin(),iyshort.end(),iy)-iyshort.begin())-1;\n\
    \              ans.val=w;ans.p[x]=xs[arg[i]];ans.p[y]=ys[iy];ans.p[z]=t;\n   \
    \        }\n         }\n       }\n     }\n     return ans;\n    }\n\npublic:\n\
    \    [[nodiscard]] static Result solve(std::span<const Box> boxes,Options options){\n\
    \        if(boxes.size()>max_boxes)\n            throw std::length_error(\"WeightedBoxMaximumDepth:\
    \ too many boxes\");\n        if(options.slab_block<0 || options.slab_block>2*max_boxes\
    \ ||\n           (options.backend!=Backend::Automatic && options.backend!=Backend::ActiveSections\
    \ &&\n            options.backend!=Backend::Slabs))\n            throw std::invalid_argument(\"\
    WeightedBoxMaximumDepth: options\");\n        std::vector<Item> b;\n        for(const\
    \ auto& q:boxes){\n            bool nonempty=q.weight!=0;\n            for(int\
    \ i=0;i<3;++i){\n                if(q.lower[i]>q.upper[i])\n                 \
    \   throw std::invalid_argument(\"WeightedBoxMaximumDepth: reversed bounds\");\n\
    \                nonempty &= q.lower[i]<q.upper[i];\n            }\n         \
    \   if(nonempty)b.push_back({q.lower,q.upper,q.weight});\n        }\n        if(b.empty())return\
    \ {};\n        const auto convert=[](Candidate a){return Result{a.val,a.p};};\n\
    \        const int block=options.slab_block?std::min(options.slab_block,int(b.size())):\n\
    \                        std::max(1,int(std::sqrt(double(b.size()))));\n     \
    \   if(options.backend==Backend::ActiveSections)\n            return convert(section_solution(b,choose_sweep(b).first));\n\
    \        if(options.backend==Backend::Slabs)\n            return convert(slab_solution(b,plan_slabs(b,block)));\n\
    \n        const auto [axis,load]=choose_sweep(b);\n        if(b.size()<=32 ||\
    \ load<=W(b.size())*8)\n            return convert(section_solution(b,axis));\n\
    \        const auto p=plan_slabs(b,block);\n        if(load<=p.price)\n      \
    \      return convert(section_solution(b,axis));\n        return convert(slab_solution(b,p));\n\
    \    }\n    [[nodiscard]] static Result solve(std::span<const Box> boxes){return\
    \ solve(boxes,Options{});}\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/geometry/WeightedBoxMaximumDepth.hpp
  requiredBy:
  - tests/weighted_box_maximum_depth.cpp
  - benchmarks/weighted_box_maximum_depth.cpp
  timestamp: '2026-12-22 13:57:12+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/WeightedBoxMaximumDepth.hpp
layout: document
title: "3\u6B21\u5143\u8EF8\u5E73\u884C\u76F4\u65B9\u4F53\u306E\u88AB\u8986\u91CD\u307F\
  \u548C\u306E\u6700\u5927\u5024"
---

## 問題

符号付きの重み $w_i$ を持つ3次元の軸平行な箱
$B_i=[l_{ix},r_{ix})\times[l_{iy},r_{iy})\times[l_{iz},r_{iz})$ が与えられる。
点 $p$ を含む箱の重みの和 $\sum_{i:p\in B_i} w_i$ の最大値と、
その値を取る点を一つ求める。

領域外の点も選べる。負の箱しかない場合などは、実在する領域外の点で重み0を返す。
箱は**半開**なので、隣り合う箱の接触面は両方には含まれない。

## API

| API | 内容 |
| --- | --- |
| `Box{lower, upper, weight}` | 符号付き64ビットの3座標を2組、符号付き64ビットの重みを1個。 |
| `solve(boxes)` | `Result{value, point}`。値は符号付き128ビット、点は整数座標。 |
| `solve(boxes, {backend, slab_block})` | `Automatic`, `ActiveSections`, `Slabs`。ブロック指定0で自動。 |

上下限が逆転する入力はエラー。空の箱や重み0の箱は無視する。
箱の個数は $2^{24}$ 以下。これは添字上限であり、実行時間・メモリが実用的である保証ではない。
整数座標の箱では値が変わる各セルの左端も整数なので、実数上の最大値と一致する。
閉区間や、有界な探索範囲の内部だけでの最大値には対応しない。

~~~cpp
#include <cassert>
#include <vector>
#include "fast/geometry/WeightedBoxMaximumDepth.hpp"

int main() {
    using S = eez::fast::WeightedBoxMaximumDepth;
    const std::vector<S::Box> boxes{
        { {0,0,0}, {4,4,4}, 6},
        { {2,2,2}, {5,5,5}, 5},
        { {2,2,2}, {3,3,3}, -9}
    };
    const auto ans = S::solve(boxes);
    assert(ans.value == 11);
    assert(ans.point[0] >= 2 && ans.point[0] < 4);
}
~~~

## 計算量

入力を $M$ 個、うち非空かつ非ゼロの箱を $N$ 個とする。最初の入力検査に $O(M)$ 時間がかかる。以下は検査後の計算量で、$N\le1$ なら時間・領域とも定数。
`Slabs` は幅方向の内部端点数を $B$ 以下にした断面帯に分割する。
箱数 $N\ge2$ で時間 $O((N^2/B+NB)\log N)$、領域 $O(N)$。
既定の $B\approx\sqrt{N}$ で $O(N^{3/2}\log N)$ 時間。

断面帯全体を覆う箱は $x$ に依存しない。断面帯を部分的に覆う短い箱だけ
$y$ ごとに $x$ 方向の最大値を計算すれば、残りは全幅の箱の寄与との和の最大化になる。
外側の掃引で座標が同じ開始・終了イベントはまとめて処理する。

`ActiveSections` は活動中の箱だけで平面掃引をやり直す。
断面に現れる箱の延べ数を $I$ として、$N\ge2$ で $O((N+I)\log N)$ 時間、領域 $O(N)$。
自動では延べ数と断面帯の処理量の見積もりを比較する。
3次元の完全動的な最大重なりを扱う実装ではない。

考え方の参考: [Suri・Xue・Yang・Zhu, SoCG 2025, Lemma 7](https://doi.org/10.4230/LIPIcs.SoCG.2025.77)。

## 実測と使い分け

GCC C++20、前処理・最大点の復元込みの3回中央値。
広く重なる箱2,300個では、活動断面法 3,194 ms → 自動 196 ms。
一方、狭い座標に重なりが偏る箱2,000個では、強制断面帯法 38.2 ms に対して自動 8.78 ms。
1層に揃った箱では断面帯法の 3.47 ms に対して自動 4.76 ms で、選択は実測最速を保証しない。
