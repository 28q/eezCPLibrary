---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BlockCutForest.hpp
    title: "\u4E8C\u91CD\u9023\u7D50\u6210\u5206\u30FB\u95A2\u7BC0\u70B9\u30FB1\u9802\
      \u70B9\u524A\u9664\u5F8C\u306E\u9023\u7D50\u6027"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: benchmarks/cactus_distance_extrema.cpp
    title: benchmarks/cactus_distance_extrema.cpp
  - icon: ':warning:'
    path: tests/cactus_distance_extrema.cpp
    title: tests/cactus_distance_extrema.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/graph/CactusDistanceExtrema.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CactusDistanceExtrema.hpp
  bundledCode: "Traceback (most recent call last):\n  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/documentation/build.py\"\
    , line 71, in _render_source_code_stat\n    bundled_code = language.bundle(stat.path,\
    \ basedir=basedir, options={'include_paths': [basedir]}).decode()\n          \
    \         ~~~~~~~~~~~~~~~^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n\
    \  File \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus.py\"\
    , line 187, in bundle\n    bundler.update(path)\n    ~~~~~~~~~~~~~~^^^^^^\n  File\
    \ \"/home/runner/.local/lib/python3.14/site-packages/onlinejudge_verify/languages/cplusplus_bundle.py\"\
    , line 312, in update\n    raise BundleErrorAt(path, i + 1, \"#pragma once found\
    \ in a non-first line\")\nonlinejudge_verify.languages.cplusplus_bundle.BundleErrorAt:\
    \ fast/graph/CactusDistanceExtrema.hpp: line 3: #pragma once found in a non-first\
    \ line\n"
  code: "// https://28q.github.io/eezCPLibrary/fast/graph/CactusDistanceExtrema.hpp.html\n\
    // https://github.com/28q/eezCPLibrary/blob/main/fast/graph/CactusDistanceExtrema.hpp\n\
    #pragma once\n#include \"../../daily/graph/BlockCutForest.hpp\"\n#include <algorithm>\n\
    #include <cstdint>\n#include <limits>\n#include <optional>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Min/max of shortest-path distance plus a signed destination prize,\n\
    // independently at every vertex of a nonnegatively weighted cactus forest.\n\
    class CactusDistanceExtrema {\npublic:\n    using Wide=__int128_t;\n    using\
    \ Prize=std::optional<std::int64_t>;\n    struct Edge { int u,v; std::uint64_t\
    \ length; };\n    enum class Objective { minimum, maximum };\n    struct Result\
    \ {\n        Wide score=0;\n        int vertex=-1;\n        explicit operator\
    \ bool() const {return vertex>=0;}\n        bool operator==(const Result&) const\
    \ = default;\n    };\n\nprivate:\n    struct Block { Wide circumference; int first,count;\
    \ };\n    struct Incidence { Wide pos; int vertex,block; };\n    struct Message\
    \ { Result from_vertex,from_block; };\n    int n_;\n    std::vector<Block> blocks_;\n\
    \    std::vector<Incidence> incidence_;\n    std::vector<int> neighbor_,offset_,parent_,order_;\n\
    \n    [[noreturn]] static void bad(){throw std::invalid_argument(\"graph is not\
    \ a cactus forest\");}\n    static bool better(Result a,Result b,bool maximum){\n\
    \        if(!a)return false;\n        if(!b)return true;\n        if(a.score!=b.score)return\
    \ maximum?a.score>b.score:a.score<b.score;\n        return a.vertex<b.vertex;\n\
    \    }\n    static Result best(Result a,Result b,bool maximum){return better(b,a,maximum)?b:a;}\n\
    \    static Result shift(Result a,Wide d){if(a)a.score+=d;return a;}\n    static\
    \ Wide distance(const Block& b,Wide x,Wide y) {\n        Wide d=x<y?y-x:x-y;\n\
    \        return b.count==2?b.circumference:std::min(d,b.circumference-d);\n  \
    \  }\n\n    std::vector<Result> run(std::span<const Prize> prizes,bool all,Objective\
    \ objective,bool exclude_self) const {\n        if(objective!=Objective::minimum\
    \ && objective!=Objective::maximum)\n            throw std::invalid_argument(\"\
    invalid cactus distance objective\");\n        const bool maximum=objective==Objective::maximum;\n\
    \        auto seed=[&](int v)->Result{\n            if(all)return {0,v};\n   \
    \         if(prizes[v])return {*prizes[v],v};\n            return {};\n      \
    \  };\n        std::vector<Message> msg(incidence_.size());\n        std::vector<Result>\
    \ out(n_);\n        for(auto it=order_.rbegin();it!=order_.rend();++it){\n   \
    \         const int u=*it,e=parent_[u];\n            if(e<0)continue;\n      \
    \      if(u<n_){\n                Result winner=seed(u);\n                for(int\
    \ j=offset_[u];j<offset_[u+1];++j){\n                    int a=neighbor_[j];if(a!=e)winner=best(winner,msg[a].from_block,maximum);\n\
    \                }\n                msg[e].from_vertex=winner;\n            }\
    \ else {\n                const Block& b=blocks_[u-n_];\n                Result\
    \ winner;\n                for(int a=b.first;a<b.first+b.count;++a)if(a!=e)\n\
    \                    winner=best(winner,shift(msg[a].from_vertex,distance(b,incidence_[a].pos,incidence_[e].pos)),maximum);\n\
    \                msg[e].from_block=winner;\n            }\n        }\n       \
    \ std::vector<Wide> x;\n        std::vector<Result> shifted;\n        std::vector<int>\
    \ queue;\n        for(int u:order_){\n            if(u<n_){\n                Result\
    \ winner=seed(u),runner,other;\n                int owner=-1;\n              \
    \  for(int j=offset_[u];j<offset_[u+1];++j){\n                    int a=neighbor_[j];Result\
    \ v=msg[a].from_block;\n                    other=best(other,v,maximum);\n   \
    \                 if(better(v,winner,maximum)){runner=winner;winner=v;owner=a;}\n\
    \                    else runner=best(runner,v,maximum);\n                }\n\
    \                out[u]=exclude_self?other:winner;\n                for(int j=offset_[u];j<offset_[u+1];++j){\n\
    \                    int a=neighbor_[j];msg[a].from_vertex=a==owner?runner:winner;\n\
    \                }\n                continue;\n            }\n            const\
    \ Block& b=blocks_[u-n_];\n            const int first=b.first,s=b.count;\n  \
    \          if(s==2){\n                msg[first].from_block=shift(msg[first+1].from_vertex,b.circumference);\n\
    \                msg[first+1].from_block=shift(msg[first].from_vertex,b.circumference);\n\
    \                continue;\n            }\n            for(int j=first;j<first+s;++j)msg[j].from_block={};\n\
    \            if(s<=6){\n                for(int i=first;i<first+s;++i)for(int\
    \ j=i+1;j<first+s;++j){\n                    Wide d=distance(b,incidence_[i].pos,incidence_[j].pos);\n\
    \                    msg[i].from_block=best(msg[i].from_block,shift(msg[j].from_vertex,d),maximum);\n\
    \                    msg[j].from_block=best(msg[j].from_block,shift(msg[i].from_vertex,d),maximum);\n\
    \                }\n                continue;\n            }\n            x.resize(s);shifted.resize(s);queue.reserve(2*std::size_t(s));\n\
    \            for(bool reverse:{false,true}){\n                const auto index=[&](int\
    \ i){return first+(reverse && i?s-i:i);};\n                for(int i=0;i<s;++i){\n\
    \                    int k=index(i);\n                    x[i]=reverse && i?b.circumference-incidence_[k].pos:incidence_[k].pos;\n\
    \                    shifted[i]=shift(msg[k].from_vertex,x[i]);\n            \
    \    }\n                const auto position=[&](int j)->Wide{return j<s?x[j]:x[j-s]+b.circumference;};\n\
    \                const auto score=[&](int j)->Result{return j<s?shifted[j]:shift(shifted[j-s],b.circumference);};\n\
    \                queue.clear();std::size_t head=0;\n                int j=1;\n\
    \                for(int i=0;i<s;++i){\n                    while(head<queue.size()\
    \ && queue[head]<=i)++head;\n                    j=std::max(j,i+1);\n        \
    \            while(j<i+s && 2*(position(j)-x[i])<=b.circumference){\n        \
    \                const Result rank=score(j);\n                        if(rank){\n\
    \                            while(head<queue.size() && better(rank,score(queue.back()),maximum))\n\
    \                                queue.pop_back();\n                         \
    \   queue.push_back(j);\n                        }\n                        ++j;\n\
    \                    }\n                    if(head<queue.size()){\n         \
    \               auto& answer=msg[index(i)].from_block;\n                     \
    \   answer=best(answer,shift(score(queue[head]),-x[i]),maximum);\n           \
    \         }\n                }\n            }\n        }\n        return out;\n\
    \    }\n\npublic:\n    CactusDistanceExtrema(int n,std::span<const Edge> edges):n_(n)\
    \ {\n        if(n<0)throw std::invalid_argument(\"negative cactus size\");\n \
    \       constexpr int max=std::numeric_limits<int>::max();\n        if(n==max\
    \ || edges.size()>std::size_t((max-n)/2))\n            throw std::length_error(\"\
    cactus incidence index count too large\");\n        {\n            std::vector<std::pair<int,int>>\
    \ endpoints;\n            endpoints.reserve(edges.size());\n            for(const\
    \ auto& e:edges)endpoints.emplace_back(e.u,e.v);\n            const eez::daily::BlockCutForest\
    \ cut(n,endpoints);\n            const auto& raw=cut.blocks();\n            const\
    \ auto& label=cut.edge_blocks();\n            std::vector<int> begin(raw.size()+1);\n\
    \            for(std::size_t b:label)++begin[b+1];\n            for(std::size_t\
    \ b=1;b<begin.size();++b)begin[b]+=begin[b-1];\n            std::vector<int> which(edges.size()),write=begin;\n\
    \            for(int i=0;i<int(edges.size());++i)which[write[label[i]]++]=i;\n\
    \            std::vector<std::pair<int,int>> degree(n);\n            incidence_.reserve(2*edges.size());\n\
    \            for(std::size_t b=0;b<raw.size();++b){\n                const int\
    \ l=begin[b],r=begin[b+1],len=r-l;\n                if(!len)continue;\n      \
    \          const int first=int(incidence_.size()),id=int(blocks_.size());\n  \
    \              if(len<=2 && raw[b].size()==2){\n                    auto e=edges[which[l]];\n\
    \                    if(len==2)e.length=std::min(e.length,edges[which[l+1]].length);\n\
    \                    incidence_.push_back({0,e.u,id});incidence_.push_back({Wide(e.length),e.v,id});\n\
    \                    blocks_.push_back({Wide(e.length),first,2});\n          \
    \          continue;\n                }\n                if(std::size_t(len)!=raw[b].size())bad();\n\
    \                for(int v:raw[b])degree[v]={-1,-1};\n                auto place=[&](int\
    \ v,int e){\n                    auto& [a,z]=degree[v];\n                    if(a<0)a=e;else\
    \ if(z<0)z=e;else bad();\n                };\n                for(int j=l;j<r;++j){\n\
    \                    int k=which[j];place(edges[k].u,k);place(edges[k].v,k);\n\
    \                }\n                const int start=raw[b][0];int v=start,prev=-1,used=0;Wide\
    \ pos=0;\n                do{\n                    auto [a,z]=degree[v];\n   \
    \                 if(a<0 || z<0 || used==len)bad();\n                    int k=a!=prev?a:z;const\
    \ auto& e=edges[k];\n                    incidence_.push_back({pos,v,id});\n \
    \                   pos+=e.length;++used;prev=k;v=e.u==v?e.v:e.u;\n          \
    \      }while(v!=start);\n                if(used!=len)bad();\n              \
    \  blocks_.push_back({pos,first,len});\n            }\n        }\n        offset_.resize(std::size_t(n)+1);\n\
    \        for(auto e:incidence_)++offset_[e.vertex+1];\n        for(int i=1;i<=n;++i)offset_[i]+=offset_[i-1];\n\
    \        auto cursor=offset_;neighbor_.resize(incidence_.size());\n        for(int\
    \ e=0;e<int(incidence_.size());++e)neighbor_[cursor[incidence_[e].vertex]++]=e;\n\
    \        parent_.assign(std::size_t(n)+blocks_.size(),-2);\n        order_.reserve(parent_.size());\n\
    \        for(int v=0;v<n;++v)if(parent_[v]==-2){\n            std::size_t start=order_.size();order_.push_back(v);parent_[v]=-1;\n\
    \            for(std::size_t j=start;j<order_.size();++j){\n                int\
    \ u=order_[j];\n                auto link=[&](int edge,int to){\n            \
    \        if(edge==parent_[u])return;\n                    if(parent_[to]!=-2)bad();\n\
    \                    parent_[to]=edge;order_.push_back(to);\n                };\n\
    \                if(u<n){for(int i=offset_[u];i<offset_[u+1];++i){\n         \
    \           int e=neighbor_[i];link(e,n+incidence_[e].block);\n              \
    \  }}\n                else{auto b=blocks_[u-n];for(int e=b.first;e<b.first+b.count;++e)link(e,incidence_[e].vertex);}\n\
    \            }\n        }\n    }\n    int size() const {return n_;}\n    std::vector<Result>\
    \ solve(std::span<const Prize> prizes,Objective objective,bool exclude_self=false)\
    \ const {\n        if(prizes.size()!=std::size_t(n_))throw std::invalid_argument(\"\
    cactus prize length mismatch\");\n        return run(prizes,false,objective,exclude_self);\n\
    \    }\n    std::vector<Result> solve(Objective objective,bool exclude_self=false)\
    \ const {\n        return run({},true,objective,exclude_self);\n    }\n};\n} //\
    \ namespace eez::fast\n"
  dependsOn:
  - daily/graph/BlockCutForest.hpp
  isVerificationFile: false
  path: fast/graph/CactusDistanceExtrema.hpp
  requiredBy:
  - benchmarks/cactus_distance_extrema.cpp
  - tests/cactus_distance_extrema.cpp
  timestamp: '2026-12-22 13:18:02+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: fast/graph/CactusDistanceExtrema.hpp
layout: document
title: "\u30AB\u30AF\u30BF\u30B9\u68EE\u306E\u5168\u9802\u70B9\u304B\u3089\u306E\u8DDD\
  \u96E2\uFF0B\u9802\u70B9\u91CD\u307F\u306E\u6700\u5C0F\u5024\u30FB\u6700\u5927\u5024"
---

## 問題

非負の辺長を持つ無向カクタス森が与えられる。行き先にできる頂点 $v$ には符号付きの追加費用 $p_v$ がある。各頂点 $u$ について、到達可能で行き先にできる頂点 $v$ の中から、**最短路距離に追加費用を足した値**

$$
\operatorname{dist}(u,v)+p_v
$$

を最小または最大にする値と行き先を求める。最大化する場合も $\operatorname{dist}$ は最短路距離であり、最長路ではない。自分自身を行き先に許すかは指定できる。

ここで扱うカクタス森は、各二重連結成分が橋または単純な閉路となるグラフ。異なる閉路は1頂点で接してもよい。2本の平行辺は長さ2の閉路として扱い、自己ループは不可。

## API

`S = eez::fast::CactusDistanceExtrema` とする。

| 呼び出し・型 | 意味 |
| --- | --- |
| `S cactus(n, edges)` | `Edge{u,v,length}` の無向グラフを前処理。頂点は0始まり。辺長は `uint64_t` で0可。 |
| `cactus.solve(prizes, objective, exclude_self=false)` | 頂点ごとの最適値と行き先を返す。`prizes[v]` は `optional<int64_t>`。指定なしの頂点は行き先にしない。 |
| `cactus.solve(objective, exclude_self=false)` | 全頂点を費用0の行き先として集計する。 |
| `Objective::minimum / maximum` | 最小と最大。 |
| `Result{score,vertex}` | 得点は符号付き128ビット、行き先は頂点番号。同点なら頂点番号が小さい方。行き先がなければ `vertex=-1`（`if (result)` で判定可）。 |

`prizes` を渡す場合は頂点数と同じ長さが必要。負の頂点数、カクタスの条件を満たさないグラフ、不正な費用列は `std::invalid_argument`。範囲外の辺端点は `std::out_of_range`。頂点数は `INT_MAX` 未満で、頂点数と辺数の2倍の和は `INT_MAX` 以下。C++20 と128ビット整数に対応した GCC/Clang が必要。

## 計算量と仕組み

頂点数を $N$、辺数を $M$ とし、前処理・1回の集計はそれぞれ $O(N+M)$ 時間・領域。同じトポロジーで、追加費用や行き先の集合を変えて集計できる。

1. 頂点と二重連結成分の間に辺を張った森を作る。互いに接する成分をまたぐ最短路は、その共有頂点を通る。
2. 頂点では、各隣接成分から届く候補と自分の候補の上位2つを保持する。渡し先の側から来た候補を除外して、その成分に送り返す。最後の答えでのみ自分を除外する。
3. 閉路では、時計回り・反時計回りのそれぞれで、周長の半分以下の距離で入る候補を走査する。単調キューで最良の候補を保ち、始点と同じ入口を除外する。短い閉路では全ての組を直接比較する。

木だけで全行き先の追加費用が0のとき、通常の離心率を出す専用実装 [TreeDiameter](https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html) の方が速い場合がある。

## 使用例

~~~cpp
#include "fast/graph/CactusDistanceExtrema.hpp"
#include <cassert>
int main() {
    using S=eez::fast::CactusDistanceExtrema;
    std::vector<S::Edge> edges{ {0,1,5}, {1,2,4}, {2,0,100} };
    S g(4,edges);
    std::vector<S::Prize> p{3,std::nullopt,-8,std::nullopt};
    auto a=g.solve(p,S::Objective::minimum);
    assert(a[0] && a[0].score==1 && a[0].vertex==2);
    assert(!a[3]); // 孤立していて、自分も行き先として無効。
}
~~~

## 実測

`benchmarks/cactus_distance_extrema.cpp` で、同じ木上の処理のうち閉路を区間最大木で処理する独立実装と全ての得点・行き先を照合した。7万頂点、符号付き費用、GCC 14 `-O3 -mno-avx -mno-avx2`、固定シード、前処理込み、交互5回の中央値。

| 構成 | 比較実装 | 本実装 |
| --- | ---: | ---: |
| 1本の長い閉路 | 103 ms（区間最大木） | 49.5 ms |
| 三角形の列 | 90.3 ms（各閉路で全組を比較） | 69.2 ms |
| 19頂点程度の閉路の列 | 50.5 ms（区間最大木） | 43.3 ms |
| 木だけ・全て費用0の離心率 | 14.4 ms（TreeDiameter） | 64.9 ms |

最後の行では専用実装が速い。長い閉路の行では、前処理を除いた集計も68.6 msから17.1 msになった。
