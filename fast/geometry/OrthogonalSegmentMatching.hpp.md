---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/orthogonal_rectangle_partition.cpp
    title: benchmarks/orthogonal_rectangle_partition.cpp
  - icon: ':warning:'
    path: benchmarks/orthogonal_segment_matching.cpp
    title: benchmarks/orthogonal_segment_matching.cpp
  - icon: ':warning:'
    path: fast/geometry/OrthogonalRectanglePartition.hpp
    title: "\u7A74\u306E\u306A\u3044\u76F4\u4EA4\u591A\u89D2\u5F62\u306E\u6700\u5C0F\
      \u9577\u65B9\u5F62\u5206\u5272"
  - icon: ':warning:'
    path: tests/orthogonal_rectangle_partition.cpp
    title: tests/orthogonal_rectangle_partition.cpp
  - icon: ':warning:'
    path: tests/orthogonal_segment_matching.cpp
    title: tests/orthogonal_segment_matching.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalSegmentMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/OrthogonalSegmentMatching.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/geometry/OrthogonalSegmentMatching.hpp: line 3: #pragma once found in a\
    \ non-first line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/geometry/OrthogonalSegmentMatching.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/geometry/OrthogonalSegmentMatching.hpp\n\
    #pragma once\n#include \"../../daily/graph/BipartiteMatching.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n#include\
    \ <optional>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <tuple>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast {\n\n\
    // Bipartite graph with one edge for each closed H/V intersection.\nstruct OrthogonalSegmentMatching\
    \ {\n    using I64=std::int64_t;\n    struct Horizontal { I64 l,r,y; };\n    struct\
    \ Vertical { I64 x,b,t; };\n    struct Result {\n        std::vector<int> horizontal_mate,vertical_mate;\n\
    \        std::vector<int> horizontal_cover,vertical_cover;\n        int size=0;\n\
    \    };\n    struct Options {\n        std::uint64_t max_explicit_edges=131'072;\n\
    \        std::uint64_t max_oracle_cells=12'000'000;\n    };\n\nprivate:\n    struct\
    \ Oracle {\n        std::span<const Vertical> vertical;\n        std::vector<I64>\
    \ y;\n        std::size_t base=1;\n        std::vector<int> start,key,parent,high;\n\
    \n        template<class F> void nodes(I64 bottom,I64 top,F f) const {\n     \
    \       std::size_t l=base+(std::lower_bound(y.begin(),y.end(),bottom)-y.begin());\n\
    \            std::size_t r=base+(std::upper_bound(y.begin(),y.end(),top)-y.begin());\n\
    \            for(;l<r;l>>=1,r>>=1){if(l&1)f(l++);if(r&1)f(--r);}\n        }\n\
    \        std::pair<I64,int> order(int j) const {return {vertical[j].x,j};}\n \
    \       Oracle(std::span<const Horizontal> h,std::span<const Vertical> v,\n  \
    \                   const std::vector<int>& hi,std::vector<int> vi,std::uint64_t&\
    \ remaining):vertical(v) {\n            if(hi.empty() || vi.empty())return;\n\
    \            y.reserve(hi.size());\n            for(int i:hi)y.push_back(h[i].y);\n\
    \            std::sort(y.begin(),y.end());y.erase(std::unique(y.begin(),y.end()),y.end());\n\
    \            base=std::bit_ceil(y.size());\n            if(base>(start.max_size()-1)/2)\n\
    \                throw std::length_error(\"orthogonal matching oracle row index\
    \ too large\");\n            std::size_t rows=2*base+1;\n            if(rows>remaining)throw\
    \ std::length_error(\"orthogonal matching oracle budget exceeded\");\n       \
    \     remaining-=rows;\n            start.resize(rows);\n            std::sort(vi.begin(),vi.end(),[&](int\
    \ a,int b){return order(a)<order(b);});\n            for(int j:vi)nodes(v[j].b,v[j].t,[&](std::size_t\
    \ i){++start[i+1];});\n            std::size_t slots=0;\n            constexpr\
    \ auto max=std::size_t(std::numeric_limits<int>::max());\n            for(std::size_t\
    \ i=1;i<start.size();++i){\n                const std::size_t d=std::size_t(start[i]);\n\
    \                if(d){\n                    slots+=d+1;\n                   \
    \ if(slots>=max || slots>remaining)\n                        throw std::length_error(\"\
    orthogonal matching oracle budget exceeded\");\n                }\n          \
    \      start[i]=int(slots);\n            }\n            remaining-=slots;\n  \
    \          key.resize(slots,-1);\n            parent.resize(slots,-1);high.resize(slots);\n\
    \            std::iota(high.begin(),high.end(),0);\n            auto write=start;\n\
    \            for(int j:vi)nodes(v[j].b,v[j].t,[&](std::size_t i){key[write[i]++]=j;});\n\
    \        }\n        int root(int i) {\n            int j=i;while(parent[j]>=0)j=parent[j];\n\
    \            while(i!=j){int p=parent[i];parent[i]=j;i=p;}\n            return\
    \ j;\n        }\n        void discard(int j) {\n            const auto& v=vertical[j];\n\
    \            nodes(v.b,v.t,[&](std::size_t i){\n                auto l=key.begin()+start[i],r=key.begin()+start[i+1]-1;\n\
    \                auto p=std::lower_bound(l,r,j,[&](int a,int b){return order(a)<order(b);});\n\
    \                int index=int(p-key.begin());\n                int a=root(index),b=root(index+1);\n\
    \                if(a==b)return;\n                if(parent[a]>parent[b])std::swap(a,b);\n\
    \                parent[a]+=parent[b];parent[b]=a;high[a]=std::max(high[a],high[b]);\n\
    \            });\n        }\n        int find(const Horizontal& h) {\n       \
    \     auto p=std::lower_bound(y.begin(),y.end(),h.y);\n            if(p==y.end()\
    \ || *p!=h.y)return -1;\n            for(std::size_t i=base+std::size_t(p-y.begin());i;i>>=1){\n\
    \                int a=start[i],b=start[i+1];\n                if(a==b)continue;\n\
    \                auto it=std::lower_bound(key.begin()+a,key.begin()+b-1,h.l,\n\
    \                       [&](int j,I64 l){return vertical[j].x<l;});\n        \
    \        int k=key[high[root(int(it-key.begin()))]];\n                if(k>=0\
    \ && vertical[k].x<=h.r)return k;\n            }\n            return -1;\n   \
    \     }\n    };\n\n    static std::optional<Result> sparse(std::span<const Horizontal>\
    \ h,std::span<const Vertical> v,\n                                        std::uint64_t\
    \ limit) {\n        if(!limit)return std::nullopt;\n        limit=std::min(limit,std::uint64_t(std::numeric_limits<int>::max())-1);\n\
    \        using Event=std::tuple<I64,int,int>;\n        std::vector<Event> events;events.reserve(2*h.size()+v.size());\n\
    \        for(int i=0;i<int(h.size());++i){\n            events.emplace_back(h[i].l,0,i);events.emplace_back(h[i].r,2,i);\n\
    \        }\n        for(int j=0;j<int(v.size());++j)events.emplace_back(v[j].x,1,j);\n\
    \        std::sort(events.begin(),events.end());\n        std::set<std::pair<I64,int>>\
    \ active;\n        std::vector<std::pair<int,int>> edges;\n        for(auto [x,kind,i]:events){\n\
    \            if(kind==0)active.emplace(h[i].y,i);\n            else if(kind==2)active.erase({h[i].y,i});\n\
    \            else for(auto it=active.lower_bound({v[i].b,-1});it!=active.end()\
    \ && it->first<=v[i].t;++it){\n                if(edges.size()>=limit)return std::nullopt;\n\
    \                edges.emplace_back(it->second,i);\n            }\n        }\n\
    \        auto got=eez::daily::bipartite_matching(int(h.size()),int(v.size()),edges);\n\
    \        for(auto& x:got.left_edge)if(x>=0)x=edges[x].second;\n        for(auto&\
    \ x:got.right_edge)if(x>=0)x=edges[x].first;\n        return Result{std::move(got.left_edge),std::move(got.right_edge),\n\
    \            std::move(got.left_cover),std::move(got.right_cover),int(got.edge_ids.size())};\n\
    \    }\n\n    static Result implicit(std::span<const Horizontal> h,std::span<const\
    \ Vertical> v,std::uint64_t budget) {\n        const int l=int(h.size()),r=int(v.size());\n\
    \        Result out{std::vector<int>(l,-1),std::vector<int>(r,-1),{},{},0};\n\
    \        if(!l || !r)return out;\n        std::vector<int> du(l),dv(r),stack,path,queue,all_h(l),all_v(r);\n\
    \        std::iota(all_h.begin(),all_h.end(),0);std::iota(all_v.begin(),all_v.end(),0);\n\
    \        for(;;){\n            std::fill(du.begin(),du.end(),-1);std::fill(dv.begin(),dv.end(),-1);queue.clear();\n\
    \            for(int u=0;u<l;++u)if(out.horizontal_mate[u]<0){du[u]=0;queue.push_back(u);}\n\
    \            int sink=-1;\n            if(!queue.empty()){\n                std::uint64_t\
    \ remain=budget;\n                Oracle search(h,v,all_h,all_v,remain);\n   \
    \             for(std::size_t i=0;i<queue.size();++i){\n                    int\
    \ u=queue[i],d=du[u];\n                    if(sink>=0 && d>sink)break;\n     \
    \               for(int j=search.find(h[u]);j>=0;j=search.find(h[u])){\n     \
    \                   search.discard(j);dv[j]=d;\n                        int next=out.vertical_mate[j];\n\
    \                        if(next<0)sink=d;\n                        else if(du[next]<0){du[next]=d+1;queue.push_back(next);}\n\
    \                    }\n                }\n            }\n            if(sink<0){\n\
    \                for(int i=0;i<l;++i)if(du[i]<0)out.horizontal_cover.push_back(i);\n\
    \                for(int i=0;i<r;++i)if(dv[i]>=0)out.vertical_cover.push_back(i);\n\
    \                return out;\n            }\n            std::vector<std::vector<int>>\
    \ layer_h(sink+1),layer_v(sink+1);\n            const auto old_right=out.vertical_mate;\n\
    \            for(int i=0;i<l;++i)if(du[i]>=0 && du[i]<=sink)layer_h[du[i]].push_back(i);\n\
    \            for(int j=0;j<r;++j)if(dv[j]>=0 && dv[j]<=sink){\n              \
    \  int u=old_right[j],d=dv[j];\n                if((u<0 && d==sink) || (u>=0 &&\
    \ d<sink && du[u]==d+1))layer_v[d].push_back(j);\n            }\n            std::vector<Oracle>\
    \ layer;layer.reserve(std::size_t(sink)+1);\n            std::uint64_t remain=budget;\n\
    \            for(int d=0;d<=sink;++d)layer.emplace_back(h,v,layer_h[d],std::move(layer_v[d]),remain);\n\
    \            for(int start:layer_h[0])if(out.horizontal_mate[start]<0){\n    \
    \            stack.assign(1,start);path.clear();\n                while(!stack.empty()){\n\
    \                    int u=stack.back(),d=du[u];Oracle& search=layer[d];\n   \
    \                 int j=search.find(h[u]);\n                    if(j<0){\n   \
    \                     stack.pop_back();\n                        if(!path.empty())path.pop_back();\n\
    \                        continue;\n                    }\n                  \
    \  search.discard(j);path.push_back(j);\n                    int next=old_right[j];\n\
    \                    if(next<0){\n                        for(std::size_t i=0;i<path.size();++i){\n\
    \                            out.horizontal_mate[stack[i]]=path[i];\n        \
    \                    out.vertical_mate[path[i]]=stack[i];\n                  \
    \      }\n                        ++out.size;break;\n                    }\n \
    \                   stack.push_back(next);\n                }\n            }\n\
    \        }\n    }\n\npublic:\n    static Result solve(std::span<const Horizontal>\
    \ h,std::span<const Vertical> v,Options opt){\n        constexpr auto max=std::size_t(std::numeric_limits<int>::max());\n\
    \        if(h.size()>=max || v.size()>=max || h.size()+v.size()>=max)\n      \
    \      throw std::length_error(\"too many orthogonal matching segments\");\n \
    \       for(auto x:h)if(x.l>x.r)throw std::invalid_argument(\"reversed horizontal\
    \ segment\");\n        for(auto y:v)if(y.b>y.t)throw std::invalid_argument(\"\
    reversed vertical segment\");\n        if(h.empty() || v.empty())return implicit(h,v,opt.max_oracle_cells);\n\
    \        if(auto z=sparse(h,v,opt.max_explicit_edges))return std::move(*z);\n\
    \        return implicit(h,v,opt.max_oracle_cells);\n    }\n    static Result\
    \ solve(std::span<const Horizontal> h,std::span<const Vertical> v){\n        return\
    \ solve(h,v,Options{});\n    }\n};\n} // namespace eez::fast\n"
  dependsOn:
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: fast/geometry/OrthogonalSegmentMatching.hpp
  requiredBy:
  - tests/orthogonal_segment_matching.cpp
  - tests/orthogonal_rectangle_partition.cpp
  - fast/geometry/OrthogonalRectanglePartition.hpp
  - benchmarks/orthogonal_segment_matching.cpp
  - benchmarks/orthogonal_rectangle_partition.cpp
  timestamp: '2026-12-22 13:29:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/geometry/OrthogonalSegmentMatching.hpp
layout: document
title: "\u6C34\u5E73\u30FB\u5782\u76F4\u7DDA\u5206\u306E\u4EA4\u5DEE\u30B0\u30E9\u30D5\
  \u306E\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0"
---

## 問題

水平線分の列と垂直線分の列が与えられる。互いに交わる水平線分と垂直線分を対にし、各線分を高々1回使って作れる対の最大数を求める。合わせて、すべての交差対の少なくとも片方を含む、最小個数の線分集合（最小頂点被覆）を返す。

交差には端点での接触も含む。点に退化した線分や、同じ座標の複数の線分も入力できる。同じ向き同士の重なりは辺にならない。

## API

`S = eez::fast::OrthogonalSegmentMatching` とする。

| 項目 | 意味 |
| --- | --- |
| `Horizontal{l,r,y}` | 横座標の閉区間 $[l,r]$ と縦座標 $y$。 |
| `Vertical{x,b,t}` | 横座標 $x$ と縦座標の閉区間 $[b,t]$。 |
| `S::solve(horizontals,verticals)` | 最大マッチングと最小頂点被覆を求める。 |
| `result.size` | マッチングの大きさ。 |
| `result.horizontal_mate / vertical_mate` | 相手側の0始まり番号。組にならなければ `-1`。 |
| `result.horizontal_cover / vertical_cover` | 最小頂点被覆に含まれる各側の線分番号。 |

座標は符号付き64ビット。逆順の線分端点は `std::invalid_argument`。2列を合わせた線分数は `INT_MAX` 未満。番号は元の入力順と対応し、同じ座標でもレコードをまとめない。最小頂点被覆の補集合は、交差辺を持たない最大個数の線分集合になる。

第3引数に `Options{max_explicit_edges,max_oracle_cells}` を指定できる。既定では交差辺を131,072本まで列挙する。超えた場合は途中の辺列を捨てて、辺を列挙しない方式に切り替える。`max_explicit_edges=0` は最初からその方式を使う。内部の探索表には既定で1,200万要素の上限があり、超過時は `std::length_error`。探索表では節点表の欄と登録欄（番兵を含む）を数える。1登録欄は複数の整数を使い、どちらの上限もバイト単位ではない。

## 計算量と仕組み

線分総数を $N$、実際の交差辺数を $X$、列挙の上限を $B$ とする。

以下は線分が $N\ge2$ 本の場合。線分が高々1本なら定数時間・領域。

- **交差が少ない場合**：掃引で交差辺を集め、通常の Hopcroft–Karp 法を使う。時間 $O(N\log N+(N+X)\sqrt N)$、追加領域 $O(N+X)$。
- **交差が多い場合**：辺の列挙を $B$ 本でやめ、交差検索を使う。切り替え後は時間 $O(N^{3/2}\log^2 N)$、追加領域 $O(N\log N)$。列挙の試行は別に $O(N\log N+B)$ 時間・$O(N+B)$ 領域。

列挙しない方法では、水平線分の縦座標を葉にしたセグメント木を使う。垂直線分を縦範囲の分解先に登録し、各表では横座標順に並べる。訪問済みの垂直線分を削除し、削除区間の右端を管理する DSU で未訪問の点まで進む。これにより、水平線分と交わる未訪問の垂直線分が1本あるかを求められる。

この探索を Hopcroft–Karp 法の幅優先探索と、層ごとの増加路検索に使う。最後に増加路が見つからなかったとき、未到達の水平線分と到達した垂直線分が最小頂点被覆になる。交差**の数だけ**が必要な場合は [OrthogonalCrossings](https://28q.github.io/eezCPLibrary/daily/geometry/OrthogonalCrossings.hpp.html) を使える。

## 使用例

~~~cpp
#include "fast/geometry/OrthogonalSegmentMatching.hpp"
#include <cassert>
int main() {
    using S=eez::fast::OrthogonalSegmentMatching;
    std::vector<S::Horizontal> h{ {0,3,1}, {3,3,1} };
    std::vector<S::Vertical> v{ {3,1,1}, {1,0,3} };
    auto r=S::solve(h,v);
    assert(r.size==2 && r.horizontal_mate[1]==0); // 点と端点の接触も対象。
    assert(r.horizontal_cover.size()+r.vertical_cover.size()==2);
}
~~~

## 実測

`benchmarks/orthogonal_segment_matching.cpp` では、掃引で全交差辺を列挙して既存の Hopcroft–Karp 法を使う方法と比較した。GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、前処理込み、全マッチング数を照合した交互5回の中央値。

| 各向きの線分数・交差辺数 | 全列挙 | 自動選択 | 列挙なしに固定 |
| --- | ---: | ---: | ---: |
| 2,500・約147万 | 38.3 ms | 8.66 ms | 6.93 ms |
| 3,600・約185万 | 58.2 ms | 34.7 ms | 21.3 ms |
| 12,000・102 | 10.1 ms | 9.41 ms | 21.9 ms |
| 5,000・約1.5万 | 5.91 ms | 6.02 ms | 80.9 ms |
| 8,000・約1.6万（長い交互路） | 2.44 ms | 2.71 ms | 9.47 ms |

疎な入力では列挙の方が有利。密だと分かっている場合は、上限を0にして列挙の試行を省ける。
