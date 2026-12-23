---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/banded_distance_index.cpp
    title: benchmarks/banded_distance_index.cpp
  - icon: ':warning:'
    path: tests/banded_distance_index.cpp
    title: tests/banded_distance_index.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/BandedDistanceIndex.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/BandedDistanceIndex.hpp
  bundledCode: "#line 2 \"fast/graph/BandedDistanceIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/BandedDistanceIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Static exact distance oracle on a directed graph\
    \ whose supplied vertex order\n// puts arc endpoints at most B positions apart.\
    \ No bandwidth-order search.\nclass BandedDistanceIndex {\npublic:\n    struct\
    \ Arc { int from,to; std::int64_t weight; };\nprivate:\n    using Cost=std::uint64_t;\n\
    \    static constexpr Cost none=std::numeric_limits<Cost>::max();\n    static\
    \ constexpr Cost too_far=Cost{1}<<63; // reachable but not representable as int64\n\
    \    static Cost add(Cost a,Cost b) noexcept {\n        if(a==none || b==none)\
    \ return none;\n        if(a==too_far || b==too_far) return too_far;\n       \
    \ return std::min(a+b,too_far); // both operands <= INT64_MAX\n    }\n    struct\
    \ Node { int lo,hi,mid,pivots,left=-1,right=-1; std::size_t offset; };\n    struct\
    \ Hop { int v;Cost w; };\n    struct Graph {\n        std::vector<std::size_t>\
    \ first;\n        std::vector<Hop> to;\n        Graph(int n,std::span<const Arc>\
    \ arcs,bool reverse)\n            :first(static_cast<std::size_t>(n)+1),to(arcs.size())\
    \ {\n            for(auto a:arcs) ++first[static_cast<std::size_t>(reverse?a.to:a.from)+1];\n\
    \            for(int i=0;i<n;++i) first[static_cast<std::size_t>(i)+1]+=first[i];\n\
    \            auto next=first;\n            for(auto a:arcs) to[next[reverse?a.to:a.from]++]={reverse?a.from:a.to,static_cast<Cost>(a.weight)};\n\
    \        }\n    };\n    struct Heap {\n        std::vector<int> q,pos;\n     \
    \   Cost* dist=nullptr;\n        void reset(Cost* d,int n) {dist=d;q.clear();pos.assign(n,-1);}\n\
    \        // Every vertex has at most one live heap entry, even with parallel arcs.\n\
    \        void decrease(int v,Cost w) {\n            dist[v]=w;\n            int\
    \ old=pos[v];\n            std::size_t i=old<0?q.size():static_cast<std::size_t>(old);\n\
    \            if(old<0) q.push_back(v);\n            while(i) {\n             \
    \   std::size_t p=(i-1)/2;\n                if(dist[q[p]]<=w) break;\n       \
    \         pos[q[i]=q[p]]=static_cast<int>(i); i=p;\n            }\n          \
    \  pos[q[i]=v]=static_cast<int>(i);\n        }\n        int pop() {\n        \
    \    int u=q.front(),v=q.back();q.pop_back();pos[u]=-1;\n            if(q.empty())\
    \ return u;\n            std::size_t i=0;\n            // Test i < size/2 before\
    \ doubling (also safe on 32-bit targets).\n            while(i<q.size()/2) {\n\
    \                std::size_t j=2*i+1;\n                if(j+1<q.size() && dist[q[j+1]]<dist[q[j]])\
    \ ++j;\n                if(dist[v]<=dist[q[j]]) break;\n                pos[q[i]=q[j]]=static_cast<int>(i);i=j;\n\
    \            }\n            pos[q[i]=v]=static_cast<int>(i);return u;\n      \
    \  }\n    };\n    int n_,band_=0;\n    std::vector<Node> nodes_;\n    std::vector<Cost>\
    \ table_;\n    void vertex(int i) const {\n        if(i<0 || i>=n_) throw std::out_of_range(\"\
    band distance vertex\");\n    }\n    static void dijkstra(const Graph& g,int lo,int\
    \ hi,int s,Cost* dist,Heap& heap) {\n        std::fill_n(dist,hi-lo,none);\n \
    \       heap.reset(dist,hi-lo);heap.decrease(s-lo,0);\n        while(!heap.q.empty())\
    \ {\n            const int x=heap.pop(),u=lo+x;\n            const Cost d=dist[x];\n\
    \            for(std::size_t j=g.first[u];j<g.first[static_cast<std::size_t>(u)+1];++j)\
    \ {\n                const auto [v,w]=g.to[j];\n                if(v<lo || hi<=v)\
    \ continue;\n                const Cost sum=add(d,w);\n                if(sum<dist[v-lo])\
    \ heap.decrease(v-lo,sum);\n            }\n        }\n    }\npublic:\n    BandedDistanceIndex(int\
    \ n,std::span<const Arc> arcs,int max_bandwidth,\n                        std::size_t\
    \ max_table_bytes=std::numeric_limits<std::size_t>::max()):n_(n) {\n        if(n<0\
    \ || max_bandwidth<0) throw std::invalid_argument(\"negative size or bandwidth\"\
    );\n        for(auto [u,v,w]:arcs) {\n            vertex(u);vertex(v);\n     \
    \       if(w<0) throw std::invalid_argument(\"negative arc weight\");\n      \
    \      band_=std::max(band_,u<v?v-u:u-v);\n        }\n        if(band_>max_bandwidth)\
    \ throw std::invalid_argument(\"arc exceeds bandwidth limit\");\n        if(!band_)\
    \ return;\n        const auto limit=std::min(table_.max_size(),max_table_bytes/sizeof(Cost));\n\
    \        std::size_t cells=0;\n        auto plan=[&](auto&& self,int lo,int hi)->int\
    \ {\n            const int len=hi-lo,k=std::min(len,band_),mid=lo+(len-k)/2;\n\
    \            const auto twice_len=std::size_t{2}*static_cast<std::size_t>(len);\n\
    \            if(static_cast<std::size_t>(k)>(limit-cells)/twice_len)\n       \
    \         throw std::length_error(\"band distance table exceeds budget\");\n \
    \           int i=static_cast<int>(nodes_.size());\n            nodes_.push_back({lo,hi,mid,k,-1,-1,cells});\n\
    \            cells+=twice_len*static_cast<std::size_t>(k);\n            if(lo<mid)\
    \ { const int child=self(self,lo,mid); nodes_[i].left=child; }\n            if(mid+k<hi)\
    \ { const int child=self(self,mid+k,hi); nodes_[i].right=child; }\n          \
    \  return i;\n        };\n        plan(plan,0,n);table_.resize(cells);\n     \
    \   const Graph out(n,arcs,false),in(n,arcs,true);\n        Heap heap;\n     \
    \   for(const Node& v:nodes_) {\n            const int len=v.hi-v.lo;\n      \
    \      Cost* row=table_.data()+v.offset;\n            for(int p=0;p<v.pivots;++p)\
    \ {\n                dijkstra(in,v.lo,v.hi,v.mid+p,row,heap);\n              \
    \  dijkstra(out,v.lo,v.hi,v.mid+p,row+len,heap);\n                row+=std::size_t{2}*static_cast<std::size_t>(len);\n\
    \            }\n        }\n    }\n    int bandwidth() const noexcept { return\
    \ band_; }\n    std::size_t table_bytes() const noexcept { return table_.size()*sizeof(Cost);\
    \ }\n    // nullopt = unreachable; overflow_error = reachable but shortest distance\
    \ > INT64_MAX.\n    std::optional<std::int64_t> distance(int s,int t) const {\n\
    \        vertex(s);vertex(t);\n        if(s==t) return 0;\n        Cost best=none;\n\
    \        for(int i=nodes_.empty()?-1:0;i!=-1;) {\n            const auto& v=nodes_[i];\n\
    \            const auto len=static_cast<std::size_t>(v.hi-v.lo);\n           \
    \ const Cost* row=table_.data()+v.offset;\n            for(int p=0;p<v.pivots;++p,row+=2*len)\n\
    \                best=std::min(best,add(row[s-v.lo],row[len+static_cast<std::size_t>(t-v.lo)]));\n\
    \            if(!best) return 0;\n            if(s<v.mid && t<v.mid) i=v.left;\n\
    \            else if(s>=v.mid+v.pivots && t>=v.mid+v.pivots) i=v.right;\n    \
    \        else break;\n        }\n        if(best==none) return std::nullopt;\n\
    \        if(best==too_far) throw std::overflow_error(\"band shortest distance\
    \ exceeds INT64_MAX\");\n        return static_cast<std::int64_t>(best);\n   \
    \ }\n};\n\n} // namespace eez::fast\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/BandedDistanceIndex.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/graph/BandedDistanceIndex.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <vector>\n\
    \nnamespace eez::fast {\n\n// Static exact distance oracle on a directed graph\
    \ whose supplied vertex order\n// puts arc endpoints at most B positions apart.\
    \ No bandwidth-order search.\nclass BandedDistanceIndex {\npublic:\n    struct\
    \ Arc { int from,to; std::int64_t weight; };\nprivate:\n    using Cost=std::uint64_t;\n\
    \    static constexpr Cost none=std::numeric_limits<Cost>::max();\n    static\
    \ constexpr Cost too_far=Cost{1}<<63; // reachable but not representable as int64\n\
    \    static Cost add(Cost a,Cost b) noexcept {\n        if(a==none || b==none)\
    \ return none;\n        if(a==too_far || b==too_far) return too_far;\n       \
    \ return std::min(a+b,too_far); // both operands <= INT64_MAX\n    }\n    struct\
    \ Node { int lo,hi,mid,pivots,left=-1,right=-1; std::size_t offset; };\n    struct\
    \ Hop { int v;Cost w; };\n    struct Graph {\n        std::vector<std::size_t>\
    \ first;\n        std::vector<Hop> to;\n        Graph(int n,std::span<const Arc>\
    \ arcs,bool reverse)\n            :first(static_cast<std::size_t>(n)+1),to(arcs.size())\
    \ {\n            for(auto a:arcs) ++first[static_cast<std::size_t>(reverse?a.to:a.from)+1];\n\
    \            for(int i=0;i<n;++i) first[static_cast<std::size_t>(i)+1]+=first[i];\n\
    \            auto next=first;\n            for(auto a:arcs) to[next[reverse?a.to:a.from]++]={reverse?a.from:a.to,static_cast<Cost>(a.weight)};\n\
    \        }\n    };\n    struct Heap {\n        std::vector<int> q,pos;\n     \
    \   Cost* dist=nullptr;\n        void reset(Cost* d,int n) {dist=d;q.clear();pos.assign(n,-1);}\n\
    \        // Every vertex has at most one live heap entry, even with parallel arcs.\n\
    \        void decrease(int v,Cost w) {\n            dist[v]=w;\n            int\
    \ old=pos[v];\n            std::size_t i=old<0?q.size():static_cast<std::size_t>(old);\n\
    \            if(old<0) q.push_back(v);\n            while(i) {\n             \
    \   std::size_t p=(i-1)/2;\n                if(dist[q[p]]<=w) break;\n       \
    \         pos[q[i]=q[p]]=static_cast<int>(i); i=p;\n            }\n          \
    \  pos[q[i]=v]=static_cast<int>(i);\n        }\n        int pop() {\n        \
    \    int u=q.front(),v=q.back();q.pop_back();pos[u]=-1;\n            if(q.empty())\
    \ return u;\n            std::size_t i=0;\n            // Test i < size/2 before\
    \ doubling (also safe on 32-bit targets).\n            while(i<q.size()/2) {\n\
    \                std::size_t j=2*i+1;\n                if(j+1<q.size() && dist[q[j+1]]<dist[q[j]])\
    \ ++j;\n                if(dist[v]<=dist[q[j]]) break;\n                pos[q[i]=q[j]]=static_cast<int>(i);i=j;\n\
    \            }\n            pos[q[i]=v]=static_cast<int>(i);return u;\n      \
    \  }\n    };\n    int n_,band_=0;\n    std::vector<Node> nodes_;\n    std::vector<Cost>\
    \ table_;\n    void vertex(int i) const {\n        if(i<0 || i>=n_) throw std::out_of_range(\"\
    band distance vertex\");\n    }\n    static void dijkstra(const Graph& g,int lo,int\
    \ hi,int s,Cost* dist,Heap& heap) {\n        std::fill_n(dist,hi-lo,none);\n \
    \       heap.reset(dist,hi-lo);heap.decrease(s-lo,0);\n        while(!heap.q.empty())\
    \ {\n            const int x=heap.pop(),u=lo+x;\n            const Cost d=dist[x];\n\
    \            for(std::size_t j=g.first[u];j<g.first[static_cast<std::size_t>(u)+1];++j)\
    \ {\n                const auto [v,w]=g.to[j];\n                if(v<lo || hi<=v)\
    \ continue;\n                const Cost sum=add(d,w);\n                if(sum<dist[v-lo])\
    \ heap.decrease(v-lo,sum);\n            }\n        }\n    }\npublic:\n    BandedDistanceIndex(int\
    \ n,std::span<const Arc> arcs,int max_bandwidth,\n                        std::size_t\
    \ max_table_bytes=std::numeric_limits<std::size_t>::max()):n_(n) {\n        if(n<0\
    \ || max_bandwidth<0) throw std::invalid_argument(\"negative size or bandwidth\"\
    );\n        for(auto [u,v,w]:arcs) {\n            vertex(u);vertex(v);\n     \
    \       if(w<0) throw std::invalid_argument(\"negative arc weight\");\n      \
    \      band_=std::max(band_,u<v?v-u:u-v);\n        }\n        if(band_>max_bandwidth)\
    \ throw std::invalid_argument(\"arc exceeds bandwidth limit\");\n        if(!band_)\
    \ return;\n        const auto limit=std::min(table_.max_size(),max_table_bytes/sizeof(Cost));\n\
    \        std::size_t cells=0;\n        auto plan=[&](auto&& self,int lo,int hi)->int\
    \ {\n            const int len=hi-lo,k=std::min(len,band_),mid=lo+(len-k)/2;\n\
    \            const auto twice_len=std::size_t{2}*static_cast<std::size_t>(len);\n\
    \            if(static_cast<std::size_t>(k)>(limit-cells)/twice_len)\n       \
    \         throw std::length_error(\"band distance table exceeds budget\");\n \
    \           int i=static_cast<int>(nodes_.size());\n            nodes_.push_back({lo,hi,mid,k,-1,-1,cells});\n\
    \            cells+=twice_len*static_cast<std::size_t>(k);\n            if(lo<mid)\
    \ { const int child=self(self,lo,mid); nodes_[i].left=child; }\n            if(mid+k<hi)\
    \ { const int child=self(self,mid+k,hi); nodes_[i].right=child; }\n          \
    \  return i;\n        };\n        plan(plan,0,n);table_.resize(cells);\n     \
    \   const Graph out(n,arcs,false),in(n,arcs,true);\n        Heap heap;\n     \
    \   for(const Node& v:nodes_) {\n            const int len=v.hi-v.lo;\n      \
    \      Cost* row=table_.data()+v.offset;\n            for(int p=0;p<v.pivots;++p)\
    \ {\n                dijkstra(in,v.lo,v.hi,v.mid+p,row,heap);\n              \
    \  dijkstra(out,v.lo,v.hi,v.mid+p,row+len,heap);\n                row+=std::size_t{2}*static_cast<std::size_t>(len);\n\
    \            }\n        }\n    }\n    int bandwidth() const noexcept { return\
    \ band_; }\n    std::size_t table_bytes() const noexcept { return table_.size()*sizeof(Cost);\
    \ }\n    // nullopt = unreachable; overflow_error = reachable but shortest distance\
    \ > INT64_MAX.\n    std::optional<std::int64_t> distance(int s,int t) const {\n\
    \        vertex(s);vertex(t);\n        if(s==t) return 0;\n        Cost best=none;\n\
    \        for(int i=nodes_.empty()?-1:0;i!=-1;) {\n            const auto& v=nodes_[i];\n\
    \            const auto len=static_cast<std::size_t>(v.hi-v.lo);\n           \
    \ const Cost* row=table_.data()+v.offset;\n            for(int p=0;p<v.pivots;++p,row+=2*len)\n\
    \                best=std::min(best,add(row[s-v.lo],row[len+static_cast<std::size_t>(t-v.lo)]));\n\
    \            if(!best) return 0;\n            if(s<v.mid && t<v.mid) i=v.left;\n\
    \            else if(s>=v.mid+v.pivots && t>=v.mid+v.pivots) i=v.right;\n    \
    \        else break;\n        }\n        if(best==none) return std::nullopt;\n\
    \        if(best==too_far) throw std::overflow_error(\"band shortest distance\
    \ exceeds INT64_MAX\");\n        return static_cast<std::int64_t>(best);\n   \
    \ }\n};\n\n} // namespace eez::fast\n"
  dependsOn: []
  isVerificationFile: false
  path: fast/graph/BandedDistanceIndex.hpp
  requiredBy:
  - tests/banded_distance_index.cpp
  - benchmarks/banded_distance_index.cpp
  timestamp: '2026-12-22 12:26:59+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/graph/BandedDistanceIndex.hpp
layout: document
title: "\u5E2F\u5E45\u306E\u5C0F\u3055\u3044\u6709\u5411\u30B0\u30E9\u30D5\u306E\u591A\
  \u70B9\u9593\u6700\u77ED\u8DDD\u96E2"
---

## 問題

頂点が一列に並んだ非負重み付き有向グラフが与えられる。各辺は高々 $B$ 個先または手前の頂点までしか結ばない。始点・終点の組が何度も与えられるとき、各組の最短距離を求める。

たとえば幅 $W$ の細長い格子を行ごとに番号付けすると、上下左右への移動だけなら $B\le W$。進行方向によって辺の重みが異なってもよい。頂点番号を並べ替えて最適な幅を探す機能ではない。

## API

- `eez::fast::BandedDistanceIndex g(n, arcs, max_bandwidth[, max_table_bytes])`：各 `Arc{from,to,weight}` の端点は 0 始まり、重みは非負の `int64_t`。多重辺、自己ループ、重み 0 を許す。無向辺は両方向に追加する。
- `g.distance(s,t)`：`optional<int64_t>`。同じ頂点なら 0、到達不能なら `nullopt`。最短距離がちょうど `INT64_MAX` ならその値を返し、**到達できるがそれを超える**場合だけ `overflow_error`。経路の復元には対応しない。
- `bandwidth()`：実際の辺の最大番号差（辺なしなら 0）。指定上限より小さければこの実幅で構築する。`table_bytes()`：保存した距離表のバイト数。
- 負のサイズ・上限・重みや、帯幅の上限を超える辺は `invalid_argument`。番号範囲外は `out_of_range`。任意の `max_table_bytes` を超える場合は距離表を確保する前に `length_error`。これは**距離表だけ**の上限で、作業領域は別に必要。

~~~cpp
#include "fast/graph/BandedDistanceIndex.hpp"
#include <cassert>
int main() {
    using Index=eez::fast::BandedDistanceIndex;
    const Index::Arc arcs[]{ {0,1,4}, {1,3,2}, {0,2,5}, {2,3,8}, {3,4,0} };
    const Index g(5,arcs,2);
    assert(g.bandwidth()==2);
    assert(g.distance(0,4)==6);  // 0→1→3→4
    assert(!g.distance(4,0));    // 有向なので逆向きは到達不能
}
~~~

## 計算量

頂点数 $N$、辺数 $M$、実際の帯幅 $B$。$B>0$ なら以下の通り。

| 操作 | 計算量 |
|---|---|
| 構築 | $O(B(N+M)\log^2 N)$ 時間、$O(N+M+BN\log N)$ 空間 |
| 構築後の保存領域 | $O(BN\log N)$ |
| 距離問い合わせ | $O(B\log N)$ 時間、$O(1)$ 追加空間 |

$B=0$ なら自己ループ以外の辺はなく、入力辺を 1 度検査するだけで距離表は不要。問い合わせはいずれも $O(1)$。たとえば帯幅が定数、辺数と問い合わせ数が頂点数に比例するなら、構築から全回答まで $O(N\log^2 N)$。同じ始点ばかり、問い合わせが少ない、帯幅が大きい場合は [通常の Dijkstra](https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html) も比較するとよい。

保存する表は小さくない。たとえば 10 万頂点、実帯幅 5 では、距離表だけで 105,796,192 バイト（約 101 MiB）になる。

## 仕組み

連続する頂点番号を 1 区間とし、中央の $B$ 頂点を取り除く。区間が短ければ全頂点を取る。残った左右の間は番号差が $B$ を超えるので、**区間内**で左から右に進む道は必ず中央を通る。中央の各頂点 $p$ に対して、区間外を使わない $p$ までの距離と $p$ からの距離を、逆向き・正向きの Dijkstra でそれぞれ保存する。次に左右を独立に処理する。

問い合わせでは根の区間から始める。すべての中央頂点 $p$ について $d(s,p)+d(p,t)$ の最小を調べ、$s,t$ が同じ側ならその子でも続ける。両端を初めて分ける区間**だけ**を見るのは誤りで、その区間の外への迂回が安い場合がある。全祖先を調べれば、各最短経路は最初に通る中央頂点のところで候補に入る。一方、各有限候補は実際の移動をつなげた長さなので、過小評価もない。

分割の深さは $O(\log N)$。同じ深さにある区間は互いに素で、その深さで各辺を走査する回数は $O(B)$。各頂点がヒープ中に高々 1 個の要素を持つため、多重辺が多くても更新は $O(\log N)$。

関連研究：[Chaudhuri–Zaroliagis, Shortest Paths in Digraphs of Small Treewidth, Part I](https://doi.org/10.1007/s004530010016)。この実装は渡された番号順の連続区間を分ける特殊版で、論文の一般の木幅グラフに対する結果や負辺への対応は主張しない。

## 実測例

16,000 頂点の帯状有向グラフ。GCC 14.2、`-O3 -DNDEBUG -mno-avx -mno-avx2`、1 コア固定、5 回交互の中央値。入力生成を除きグラフ構築から集計した。比較は、(1) 終点で打ち切る Dijkstra、(2) 同じ始点の問い合わせをまとめ、最後の終点で打ち切る Dijkstra。全距離の一致を確認した。

| 帯幅 / 組数 / 条件 | 終点打ち切り | 始点別一括 | 本実装 |
|---|---:|---:|---:|
| 3 / 1,800 / 始点・終点ともランダム | 2,034 ms | 1,830 ms | 115 ms |
| 3 / 1,800 / 終点は始点から番号差 20 以内 | 7.15 ms | 6.71 ms | 104 ms |
| 3 / 1,800 / 始点は 4 種類 | 1,717 ms | 8.41 ms | 109 ms |
| 3 / 16 / 始点・終点ともランダム | 41.8 ms | 21.6 ms | 145 ms |
| 12 / 1,000 / 始点・終点ともランダム | 1,394 ms | 1,293 ms | 468 ms |

帯幅 3 の距離表は 8,687,488 バイト、帯幅 12 では 28,606,528 バイト。番号が近い問い合わせや、少数の始点に集中する問い合わせでは Dijkstra が勝っている。[再現用コード](https://github.com/28q/eezCPLibrary/blob/main/benchmarks/banded_distance_index.cpp)。
