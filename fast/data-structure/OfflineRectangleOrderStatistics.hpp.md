---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/offline_rectangle_order_statistics.cpp
    title: benchmarks/offline_rectangle_order_statistics.cpp
  - icon: ':warning:'
    path: benchmarks/rectangle_top_k_index.cpp
    title: benchmarks/rectangle_top_k_index.cpp
  - icon: ':warning:'
    path: tests/offline_rectangle_order_statistics.cpp
    title: tests/offline_rectangle_order_statistics.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineRectangleOrderStatistics.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineRectangleOrderStatistics.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/data-structure/OfflineRectangleOrderStatistics.hpp: line 3: #pragma once\
    \ found in a non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/data-structure/OfflineRectangleOrderStatistics.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/data-structure/OfflineRectangleOrderStatistics.hpp\n\
    #pragma once\n#include <algorithm>\n#include <cstdint>\n#include <limits>\n#include\
    \ <numeric>\n#include <optional>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n// Treat each point\
    \ as multiplicity copies of its score. For each half-open\n// rectangle, select\
    \ the kth copy and independently sum its k smallest copies.\nstruct OfflineRectangleOrderStatistics\
    \ {\n    using I64=std::int64_t;\n    using Wide=__int128_t;\n    struct Point\
    \ { I64 x,y,score,multiplicity=1; };\n    struct Query { I64 l,r,b,t,k; };\n \
    \   struct Result { I64 kth; Wide sum; bool operator==(const Result&) const =\
    \ default; };\n\nprivate:\n    struct Count { I64 mass=0; Wide sum=0; };\n   \
    \ struct Fenwick {\n        std::vector<I64> mass;\n        std::vector<Wide>\
    \ sum;\n        std::vector<int> touched;\n        explicit Fenwick(int n):mass(std::size_t(n)+1),sum(mass.size()){}\n\
    \        template<bool weighted> void insert(int i,I64 m,Wide s){\n          \
    \  for(std::size_t j=std::size_t(i)+1;j<mass.size();j+=j&-j){\n              \
    \  if(mass[j]==0)touched.push_back(static_cast<int>(j));\n                mass[j]+=m;\n\
    \                if constexpr(weighted)sum[j]+=s;\n            }\n        }\n\
    \        template<bool weighted> Count range(int l,int r) const {\n          \
    \  Count v;\n            // Common Fenwick suffixes cancel before being read.\n\
    \            while(l!=r){\n                if(l<r){v.mass+=mass[r];if constexpr(weighted)v.sum+=sum[r];r&=r-1;}\n\
    \                else {v.mass-=mass[l];if constexpr(weighted)v.sum-=sum[l];l&=l-1;}\n\
    \            }\n            return v;\n        }\n        void clear(){\n    \
    \        for(int i:touched){mass[i]=0;sum[i]=0;}\n            touched.clear();\n\
    \        }\n    };\n    struct State { int yl=0,yr=0; I64 k=0,seen=0; Wide result=0,small=0;\
    \ bool left=false; };\n    struct Event { int cut,id; bool upper; };\n    struct\
    \ PackedPoint { I64 score,mass; int x_index,y,rank; };\n\n    static std::optional<Result>\
    \ select(std::vector<std::pair<I64,I64>>& hits,I64 k,I64 total) {\n        if(total<k)return\
    \ std::nullopt;\n        if(hits.size()<=32){\n            std::sort(hits.begin(),hits.end());\n\
    \            Wide out=0;\n            for(auto [v,m]:hits){\n                if(k<=m)return\
    \ Result{v,out+Wide(k)*v};\n                k-=m;out+=Wide(m)*v;\n           \
    \ }\n            return std::nullopt;\n        }\n        auto l=hits.begin(),r=hits.end();\n\
    \        Wide out=0;\n        while(l<r){\n            auto m=l+(r-l)/2;\n   \
    \         std::nth_element(l,m,r,[](auto x,auto y){return x.first<y.first;});\n\
    \            const I64 v=m->first;\n            auto b=std::partition(l,r,[&](auto\
    \ x){return x.first<v;});\n            auto e=std::partition(b,r,[&](auto x){return\
    \ x.first==v;});\n            I64 lower=0,same=0;Wide sum=0;\n            for(auto\
    \ p=l;p<b;++p){lower+=p->second;sum+=Wide(p->first)*p->second;}\n            if(k<=lower){r=b;continue;}\n\
    \            for(auto p=b;p<e;++p)same+=p->second;\n            out+=sum;k-=lower;\n\
    \            if(k<=same)return Result{v,out+Wide(k)*v};\n            out+=Wide(same)*v;k-=same;l=e;\n\
    \        }\n        return std::nullopt;\n    }\n\npublic:\n    static std::vector<std::optional<Result>>\
    \ solve(std::span<const Point> points,\n                                     \
    \              std::span<const Query> queries) {\n        constexpr auto max=std::size_t(std::numeric_limits<int>::max());\n\
    \        if(points.size()>=max || queries.size()>=max/2)\n            throw std::length_error(\"\
    rectangle order-statistics index count too large\");\n        std::vector<Point>\
    \ sorted;\n        sorted.reserve(points.size());\n        I64 total=0;\n    \
    \    for(const auto& p:points){\n            if(p.multiplicity<0)throw std::invalid_argument(\"\
    negative point multiplicity\");\n            if(p.multiplicity>std::numeric_limits<I64>::max()-total)\n\
    \                throw std::overflow_error(\"total point multiplicity exceeds\
    \ int64\");\n            total+=p.multiplicity;\n            if(p.multiplicity)sorted.push_back(p);\n\
    \        }\n        std::vector<std::optional<Result>> out(queries.size());\n\
    \        if(!total || queries.empty())return out;\n\n        std::sort(sorted.begin(),sorted.end(),[](const\
    \ Point& a,const Point& b){return a.x<b.x;});\n        auto cut=[&](I64 x){return\
    \ int(std::lower_bound(sorted.begin(),sorted.end(),x,\n                      \
    \   [](const Point& p,I64 v){return p.x<v;})-sorted.begin());};\n        std::vector<State>\
    \ state(queries.size());\n        std::vector<Event> events;\n        std::vector<std::pair<I64,I64>>\
    \ hits;\n        for(int i=0;i<int(queries.size());++i){\n            const auto&\
    \ q=queries[i];\n            if(q.k<=0 || q.k>total || q.l>=q.r || q.b>=q.t)continue;\n\
    \            int l=cut(q.l),r=cut(q.r);\n            if(l==r)continue;\n     \
    \       if(r-l<=512 || queries.size()<=24){\n                hits.clear();I64\
    \ mass=0;\n                for(int j=l;j<r;++j){\n                    const Point&\
    \ p=sorted[j];\n                    if(q.b<=p.y && p.y<q.t){\n               \
    \         mass+=p.multiplicity;hits.emplace_back(p.score,p.multiplicity);\n  \
    \                  }\n                }\n                out[i]=select(hits,q.k,mass);\n\
    \                continue;\n            }\n            events.push_back({l,i,false});events.push_back({r,i,true});\n\
    \        }\n        if(events.empty())return out;\n        std::vector<I64> ys;ys.reserve(sorted.size());\n\
    \        {\n            std::vector<int> by_y(sorted.size());std::iota(by_y.begin(),by_y.end(),0);\n\
    \            std::sort(by_y.begin(),by_y.end(),[&](int i,int j){return sorted[i].y<sorted[j].y;});\n\
    \            for(int i:by_y)if(ys.empty() || ys.back()!=sorted[i].y)ys.push_back(sorted[i].y);\n\
    \            auto y_cut=[&](I64 y){return int(std::lower_bound(by_y.begin(),by_y.end(),y,\n\
    \                              [&](int i,I64 v){return sorted[i].y<v;})-by_y.begin());};\n\
    \            for(auto e:events)if(e.upper){\n                const Query& q=queries[e.id];\n\
    \                int l=y_cut(q.b),r=y_cut(q.t);\n                if(r-l<=512){\n\
    \                    hits.clear();I64 mass=0;\n                    for(int i=l;i<r;++i){\n\
    \                        const Point& p=sorted[by_y[i]];\n                   \
    \     if(q.l<=p.x && p.x<q.r){\n                            mass+=p.multiplicity;hits.emplace_back(p.score,p.multiplicity);\n\
    \                        }\n                    }\n                    out[e.id]=select(hits,q.k,mass);\n\
    \                }else state[e.id]={int(std::lower_bound(ys.begin(),ys.end(),q.b)-ys.begin()),\n\
    \                                   int(std::lower_bound(ys.begin(),ys.end(),q.t)-ys.begin()),q.k};\n\
    \            }\n        }\n        events.erase(std::remove_if(events.begin(),events.end(),[&](Event\
    \ e){\n            return state[e.id].k==0;\n        }),events.end());\n     \
    \   if(events.empty())return out;\n        std::sort(events.begin(),events.end(),[](Event\
    \ a,Event b){return a.cut<b.cut;});\n        std::vector<I64> values;values.reserve(sorted.size());\n\
    \        for(const auto& p:sorted)values.push_back(p.score);\n        std::sort(values.begin(),values.end());\n\
    \        values.erase(std::unique(values.begin(),values.end()),values.end());\n\
    \        auto rank=[](const std::vector<I64>& v,I64 x){\n            return int(std::lower_bound(v.begin(),v.end(),x)-v.begin());\n\
    \        };\n        std::vector<PackedPoint> p;\n        p.reserve(sorted.size());\n\
    \        std::vector<int> score_prefix(values.size()+1);\n        for(int i=0;i<int(sorted.size());++i){\n\
    \            const auto& z=sorted[i];const int c=rank(values,z.score);\n     \
    \       p.push_back({z.score,z.multiplicity,i,rank(ys,z.y),c});++score_prefix[c+1];\n\
    \        }\n        for(std::size_t i=1;i<score_prefix.size();++i)score_prefix[i]+=score_prefix[i-1];\n\
    \        std::vector<PackedPoint> scratch(p.size());\n        std::vector<Event>\
    \ other(events.size());\n        Fenwick bit(int(ys.size()));\n\n        auto\
    \ recurse=[&](auto&& self,auto& points_here,auto& points_next,auto& ev,auto& ev_next,\n\
    \                        int l,int r,int a,int b,int val_l,int val_r)->void{\n\
    \            if(a==b)return;\n            const int mid=val_l+(val_r-val_l)/2;\n\
    \            const bool leaf=val_r-val_l==1;\n            const auto sweep=[&]<bool\
    \ weighted>(){\n                int z=l;\n                for(int i=a;i<b;++i){\n\
    \                    const Event e=ev[i];\n                    while(z<r && points_here[z].x_index<e.cut){\n\
    \                        const PackedPoint x=points_here[z++];\n             \
    \           if(!weighted || x.rank<mid)\n                            bit.insert<weighted>(x.y,x.mass,weighted?Wide(x.score)*x.mass:0);\n\
    \                    }\n                    State& q=state[e.id];\n          \
    \          const Count v=bit.range<weighted>(q.yl,q.yr);\n                   \
    \ if(e.upper){q.seen+=v.mass;if constexpr(weighted)q.small+=v.sum;}\n        \
    \            else{q.seen-=v.mass;if constexpr(weighted)q.small-=v.sum;}\n    \
    \            }\n                bit.clear();\n            };\n            if(leaf)sweep.template\
    \ operator()<false>();else sweep.template operator()<true>();\n            int\
    \ left_events=a;\n            for(int i=a;i<b;++i)if(ev[i].upper){\n         \
    \       const int id=ev[i].id;State& q=state[id];\n                if(leaf){\n\
    \                    if(q.seen>=q.k)out[id]=Result{values[val_l],q.result+Wide(q.k)*values[val_l]};\n\
    \                }else{\n                    q.left=q.seen>=q.k;\n           \
    \         if(q.left)left_events+=2;\n                    else{q.k-=q.seen;q.result+=q.small;}\n\
    \                }\n                q.seen=0;q.small=0;\n            }\n     \
    \       if(leaf)return;\n            const int pm=l+(score_prefix[mid]-score_prefix[val_l]);\n\
    \            int pl=l,pr=pm;\n            for(int i=l;i<r;++i){\n            \
    \    const PackedPoint x=points_here[i];\n                points_next[x.rank<mid?pl++:pr++]=x;\n\
    \            }\n            pl=a;pr=left_events;\n            for(int i=a;i<b;++i){\n\
    \                Event e=ev[i];ev_next[state[e.id].left?pl++:pr++]=e;\n      \
    \      }\n            self(self,points_next,points_here,ev_next,ev,l,pm,a,left_events,val_l,mid);\n\
    \            self(self,points_next,points_here,ev_next,ev,pm,r,left_events,b,mid,val_r);\n\
    \        };\n        recurse(recurse,p,scratch,events,other,0,int(p.size()),0,int(events.size()),0,int(values.size()));\n\
    \        return out;\n    }\n};\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/data-structure/OfflineRectangleOrderStatistics.hpp
  requiredBy:
  - tests/offline_rectangle_order_statistics.cpp
  - benchmarks/offline_rectangle_order_statistics.cpp
  - benchmarks/rectangle_top_k_index.cpp
  timestamp: '2026-12-22 13:08:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/data-structure/OfflineRectangleOrderStatistics.hpp
layout: document
title: "\u9577\u65B9\u5F62\u5185\u306E k \u756A\u76EE\u306E\u5024\u3068\u5C0F\u3055\
  \u3044\u65B9\u304B\u3089 k \u500B\u306E\u548C\uFF08\u30AA\u30D5\u30E9\u30A4\u30F3\
  \uFF09"
---

## 問題

整数座標 $(x_i,y_i)$、値 $v_i$、個数 $m_i$ を持つ点が与えられる。各クエリで、長方形 $[l,r)\times[b,t)$ に入る点の値をそれぞれ $m_i$ 個ずつ並べた多重集合から、**小さい方から $k$ 番目の値**と、**小さい方から $k$ 個の和**を求める。順位は1始まり。

例えば長方形の中に値 $-3$ が2個、値 $5$ が3個ある場合、$k=3$ の答えは値 $5$、和 $-1$。

## API

`S = eez::fast::OfflineRectangleOrderStatistics` とする。

| 型・呼び出し | 意味 |
| --- | --- |
| `Point{x,y,score,multiplicity}` | 点の座標、比較する値、個数。個数の既定は1。 |
| `Query{l,r,b,t,k}` | 横方向 $[l,r)$、縦方向 $[b,t)$、1始まりの順位。 |
| `S::solve(points,queries)` | 各クエリの答えを `vector<optional<Result>>` で入力順に返す。 |
| `Result::kth` / `Result::sum` | $k$ 番目の値（`int64_t`）と小さい方から $k$ 個の和（符号付き128ビット）。 |

座標・値・個数・順位の型は `int64_t`。同じ座標の点は別のレコードとして扱い、同じ値のコピーは個数に含める。個数0の点は無視する。負の個数は `std::invalid_argument`、全点の個数の合計が `INT64_MAX` を超えると `std::overflow_error`。入力の点数は `INT_MAX` 未満、クエリ数は `INT_MAX/2` 未満。C++20 と128ビット整数に対応したGCC/Clang向け。

$k\le0$、長方形が空または端点が逆、または長方形内の個数が $k$ 未満のとき、そのクエリは `std::nullopt`。右・上の端点は含めない。座標の比較時に1を足し引きしない。

## 計算量と仕組み

点数を $N$、クエリ数を $Q$、個数が正の点に現れる値の種類数を $U$ とする。$N\ge2$ で値の分割を使う経路は、整列を含めて

$$
O((N+Q)(\log(N+Q)+\log N\log U))
$$

時間、$O(N+Q)$ 領域。$U=1$ なら分割せず、1回の掃引の費用は第1項で抑えられる。$U=0$ なら候補がない。バッチが小さい、または横か縦の範囲に入る点が少ない場合は、その点だけを抽出し、個数を考慮した選択で処理する。

値を小さい側と大きい側に分け、小さい側の点だけを使ってクエリ長方形の個数と値の和を求める。横座標で掃引し、縦座標を Fenwick 木で集計する。求める順位が小さい側に収まるならそちらに進む。収まらなければ、小さい側の全ての和を加え、その個数を順位から引いて大きい側に進む。

値が1種類になるまで繰り返した後、その長方形に十分な個数がある場合だけ答えを返す。点と長方形の左右端のイベントは横順を保ったまま分割し、作業領域を再利用する。固定された値の和だけなら [OfflinePointRectangleSum](https://28q.github.io/eezCPLibrary/daily/data-structure/OfflinePointRectangleSum.hpp.html) を使える。

## 使用例

~~~cpp
#include "fast/data-structure/OfflineRectangleOrderStatistics.hpp"
#include <cassert>
int main() {
    using S=eez::fast::OfflineRectangleOrderStatistics;
    std::vector<S::Point> p{ {1,1,-3,2}, {2,2,5,3}, {3,2,-99,7} };
    std::vector<S::Query> q{ {0,3,0,3,3}, {0,3,0,3,6} };
    auto r=S::solve(p,q);
    assert(r[0] && r[0]->kth==5 && r[0]->sum==-1);
    assert(!r[1]); // x=3 の点は右端と同じなので含めない。
}
~~~

## 実測

`benchmarks/offline_rectangle_order_statistics.cpp` で、KD木で点を列挙し、レコードの中央値を使って個数つきの順位を得る独立実装と全結果を比較した。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、構築込み、交互5回の中央値。

| 入力 | KD木＋選択 | 本実装 |
| --- | ---: | ---: |
| 12,000点・広い長方形2,800件 | 127 ms | 20.7 ms |
| 20,000点・値8種類・広い長方形2,800件 | 192 ms | 15.9 ms |
| 20,000点・細い長方形1,800件 | 4.76 ms | 5.06 ms |
| 16,000点・広い長方形16件 | 3.25 ms | 2.85 ms |
| 20,000点・各軸の範囲は広いが、外れた対角線上に点がある1,800件 | 2.52 ms | 14.2 ms |

各軸の候補数だけでは長方形内の点数を決められない。点群と長方形がほとんど交わらない分布では、空間的に枝刈りする実装が有利になることがある。
