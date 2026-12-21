---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_exact_length_walk.cpp
    title: tests/daily_exact_length_walk.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/ExactLengthWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ExactLengthWalk.hpp
  bundledCode: "#line 2 \"daily/graph/ExactLengthWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/ExactLengthWalk.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include\
    \ <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::daily {\nstruct ExactWalkArc { int from,to; std::int64_t\
    \ cost; };\nstruct ExactLengthWalk { std::int64_t cost;std::vector<int> vertices;std::vector<std::size_t>\
    \ edges; };\n\nclass ExactLengthWalkIndex {\n    using Id=std::size_t;\n    using\
    \ I=std::int64_t;\n    using U=std::uint64_t;\n    struct Cell { I cost=0;Id choice=0;bool\
    \ reached=false; };\n    struct Layer {unsigned bit;std::vector<int> predecessor;};\n\
    \    int n_;\n    U maximum_;\n    std::vector<std::vector<Cell>> powers_;\n\n\
    \    Id at(int u,int v) const {return static_cast<Id>(u)*n_+v;}\n    void check(int\
    \ v) const {\n        if(v<0 || v>=n_) throw std::out_of_range(\"exact walk vertex\"\
    );\n    }\n\n    std::optional<I> find(int source,int target,U steps,std::vector<Layer>*\
    \ history) const {\n        check(source);check(target);\n        if(steps>maximum_)\
    \ throw std::out_of_range(\"exact walk exceeds prepared length\");\n        std::vector<std::optional<I>>\
    \ dist(n_),next(n_);\n        dist[source]=0;\n        for(unsigned bit=0;steps;++bit,steps>>=1)\
    \ if(steps&1U) {\n            for(auto& d:next) d.reset();\n            if(history)\
    \ history->push_back({bit,std::vector<int>(n_,-1)});\n            for(int u=0;u<n_;++u)\
    \ if(dist[u]) for(int v=0;v<n_;++v) {\n                const auto& cell=powers_[bit][at(u,v)];\n\
    \                if(!cell.reached) continue;\n                const I cost=*dist[u]+cell.cost;\n\
    \                if(!next[v] || cost<*next[v]) {\n                    next[v]=cost;\n\
    \                    if(history) history->back().predecessor[v]=u;\n         \
    \       }\n            }\n            dist.swap(next);\n        }\n        return\
    \ dist[target];\n    }\n\npublic:\n    ExactLengthWalkIndex(int n,std::span<const\
    \ ExactWalkArc> arcs,U max_length,Id max_cells=2000000)\n        :n_(n),maximum_(max_length)\
    \ {\n        if(n<0) throw std::invalid_argument(\"negative exact walk size\"\
    );\n        const Id levels=std::bit_width(max_length),width=n;\n        if(levels\
    \ && width && width>max_cells/levels/width)\n            throw std::length_error(\"\
    exact walk matrix budget\");\n        powers_.reserve(levels);\n        if(levels)\
    \ powers_.emplace_back(width*width);\n        for(Id i=0;i<arcs.size();++i) {\n\
    \            auto [u,v,w]=arcs[i];check(u);check(v);\n            const U magnitude=w<0?U(-(w+1))+1:U(w);\n\
    \            if(maximum_ && magnitude>U(std::numeric_limits<I>::max())/maximum_)\n\
    \                throw std::overflow_error(\"exact walk numeric bound\");\n  \
    \          if(!levels) continue;\n            auto& cell=powers_[0][at(u,v)];\n\
    \            if(!cell.reached || w<cell.cost) cell={w,i,true};\n        }\n  \
    \      for(Id bit=1;bit<levels;++bit) {\n            const auto& half=powers_.back();\n\
    \            std::vector<Cell> full(width*width);\n            for(int u=0;u<n_;++u)\
    \ for(int mid=0;mid<n_;++mid) {\n                const auto& a=half[at(u,mid)];\n\
    \                if(!a.reached) continue;\n                for(int v=0;v<n_;++v)\
    \ {\n                    const auto& b=half[at(mid,v)];\n                    if(!b.reached)\
    \ continue;\n                    const I cost=a.cost+b.cost;\n               \
    \     auto& c=full[at(u,v)];\n                    if(!c.reached || cost<c.cost)\
    \ c={cost,static_cast<Id>(mid),true};\n                }\n            }\n    \
    \        powers_.push_back(std::move(full));\n        }\n    }\n\n    std::optional<I>\
    \ cost(int source,int target,U length) const {\n        return find(source,target,length,nullptr);\n\
    \    }\n\n    std::optional<ExactLengthWalk> walk(int source,int target,U length,Id\
    \ output_limit=1000000) const {\n        std::vector<Layer> history;\n       \
    \ const auto best=find(source,target,length,&history);\n        if(!best) return\
    \ std::nullopt;\n        ExactLengthWalk out{*best,{source},{}};\n        if(length>output_limit\
    \ || length>=out.vertices.max_size())\n            throw std::length_error(\"\
    exact walk output budget\");\n        out.vertices.reserve(static_cast<Id>(length)+1);\n\
    \        out.edges.reserve(static_cast<Id>(length));\n        struct Segment {int\
    \ from,to;unsigned bit;};\n        std::vector<Segment> stack;\n        for(auto\
    \ it=history.rbegin();it!=history.rend();++it) {\n            const int from=it->predecessor[target];\n\
    \            stack.push_back({from,target,it->bit});target=from;\n        }\n\
    \        while(!stack.empty()) {\n            const auto [from,to,bit]=stack.back();stack.pop_back();\n\
    \            const Id choice=powers_[bit][at(from,to)].choice;\n            if(!bit)\
    \ {out.edges.push_back(choice);out.vertices.push_back(to);}\n            else\
    \ {\n                const int mid=static_cast<int>(choice);\n               \
    \ stack.push_back({mid,to,bit-1});\n                stack.push_back({from,mid,bit-1});\n\
    \            }\n        }\n        return out;\n    }\n};\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/ExactLengthWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/ExactLengthWalk.hpp.html\n#include\
    \ <bit>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct ExactWalkArc { int from,to; std::int64_t cost;\
    \ };\nstruct ExactLengthWalk { std::int64_t cost;std::vector<int> vertices;std::vector<std::size_t>\
    \ edges; };\n\nclass ExactLengthWalkIndex {\n    using Id=std::size_t;\n    using\
    \ I=std::int64_t;\n    using U=std::uint64_t;\n    struct Cell { I cost=0;Id choice=0;bool\
    \ reached=false; };\n    struct Layer {unsigned bit;std::vector<int> predecessor;};\n\
    \    int n_;\n    U maximum_;\n    std::vector<std::vector<Cell>> powers_;\n\n\
    \    Id at(int u,int v) const {return static_cast<Id>(u)*n_+v;}\n    void check(int\
    \ v) const {\n        if(v<0 || v>=n_) throw std::out_of_range(\"exact walk vertex\"\
    );\n    }\n\n    std::optional<I> find(int source,int target,U steps,std::vector<Layer>*\
    \ history) const {\n        check(source);check(target);\n        if(steps>maximum_)\
    \ throw std::out_of_range(\"exact walk exceeds prepared length\");\n        std::vector<std::optional<I>>\
    \ dist(n_),next(n_);\n        dist[source]=0;\n        for(unsigned bit=0;steps;++bit,steps>>=1)\
    \ if(steps&1U) {\n            for(auto& d:next) d.reset();\n            if(history)\
    \ history->push_back({bit,std::vector<int>(n_,-1)});\n            for(int u=0;u<n_;++u)\
    \ if(dist[u]) for(int v=0;v<n_;++v) {\n                const auto& cell=powers_[bit][at(u,v)];\n\
    \                if(!cell.reached) continue;\n                const I cost=*dist[u]+cell.cost;\n\
    \                if(!next[v] || cost<*next[v]) {\n                    next[v]=cost;\n\
    \                    if(history) history->back().predecessor[v]=u;\n         \
    \       }\n            }\n            dist.swap(next);\n        }\n        return\
    \ dist[target];\n    }\n\npublic:\n    ExactLengthWalkIndex(int n,std::span<const\
    \ ExactWalkArc> arcs,U max_length,Id max_cells=2000000)\n        :n_(n),maximum_(max_length)\
    \ {\n        if(n<0) throw std::invalid_argument(\"negative exact walk size\"\
    );\n        const Id levels=std::bit_width(max_length),width=n;\n        if(levels\
    \ && width && width>max_cells/levels/width)\n            throw std::length_error(\"\
    exact walk matrix budget\");\n        powers_.reserve(levels);\n        if(levels)\
    \ powers_.emplace_back(width*width);\n        for(Id i=0;i<arcs.size();++i) {\n\
    \            auto [u,v,w]=arcs[i];check(u);check(v);\n            const U magnitude=w<0?U(-(w+1))+1:U(w);\n\
    \            if(maximum_ && magnitude>U(std::numeric_limits<I>::max())/maximum_)\n\
    \                throw std::overflow_error(\"exact walk numeric bound\");\n  \
    \          if(!levels) continue;\n            auto& cell=powers_[0][at(u,v)];\n\
    \            if(!cell.reached || w<cell.cost) cell={w,i,true};\n        }\n  \
    \      for(Id bit=1;bit<levels;++bit) {\n            const auto& half=powers_.back();\n\
    \            std::vector<Cell> full(width*width);\n            for(int u=0;u<n_;++u)\
    \ for(int mid=0;mid<n_;++mid) {\n                const auto& a=half[at(u,mid)];\n\
    \                if(!a.reached) continue;\n                for(int v=0;v<n_;++v)\
    \ {\n                    const auto& b=half[at(mid,v)];\n                    if(!b.reached)\
    \ continue;\n                    const I cost=a.cost+b.cost;\n               \
    \     auto& c=full[at(u,v)];\n                    if(!c.reached || cost<c.cost)\
    \ c={cost,static_cast<Id>(mid),true};\n                }\n            }\n    \
    \        powers_.push_back(std::move(full));\n        }\n    }\n\n    std::optional<I>\
    \ cost(int source,int target,U length) const {\n        return find(source,target,length,nullptr);\n\
    \    }\n\n    std::optional<ExactLengthWalk> walk(int source,int target,U length,Id\
    \ output_limit=1000000) const {\n        std::vector<Layer> history;\n       \
    \ const auto best=find(source,target,length,&history);\n        if(!best) return\
    \ std::nullopt;\n        ExactLengthWalk out{*best,{source},{}};\n        if(length>output_limit\
    \ || length>=out.vertices.max_size())\n            throw std::length_error(\"\
    exact walk output budget\");\n        out.vertices.reserve(static_cast<Id>(length)+1);\n\
    \        out.edges.reserve(static_cast<Id>(length));\n        struct Segment {int\
    \ from,to;unsigned bit;};\n        std::vector<Segment> stack;\n        for(auto\
    \ it=history.rbegin();it!=history.rend();++it) {\n            const int from=it->predecessor[target];\n\
    \            stack.push_back({from,target,it->bit});target=from;\n        }\n\
    \        while(!stack.empty()) {\n            const auto [from,to,bit]=stack.back();stack.pop_back();\n\
    \            const Id choice=powers_[bit][at(from,to)].choice;\n            if(!bit)\
    \ {out.edges.push_back(choice);out.vertices.push_back(to);}\n            else\
    \ {\n                const int mid=static_cast<int>(choice);\n               \
    \ stack.push_back({mid,to,bit-1});\n                stack.push_back({from,mid,bit-1});\n\
    \            }\n        }\n        return out;\n    }\n};\n}  // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/ExactLengthWalk.hpp
  requiredBy:
  - tests/daily_exact_length_walk.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/ExactLengthWalk.hpp
layout: document
title: "\u3061\u3087\u3046\u3069\u6307\u5B9A\u672C\u6570\u306E\u8FBA\u3092\u901A\u308B\
  \u6700\u5C0F\u8CBB\u7528\u306E\u6B69\u9053 (ExactLengthWalk)"
---

重み付き有向多重グラフが与えられる。指定した始点・終点に対し、ちょうど $K$ 本の辺を通る歩道の最小費用を求める。

## 問題例

道路の通過回数が指定されたとき、同じ道路を繰り返し通ることも許して、最安の移動列を求める。

## API

- `ExactLengthWalkIndex(n,arcs,max_length,max_cells=2000000)`: `ExactWalkArc{from,to,cost}` の列を前処理する。
- `cost(s,t,k)`: ちょうど $k$ 本の辺を通る最小費用。存在しなければ `nullopt`。
- `walk(s,t,k,output_limit=1000000)`: 同じ最小費用と、元の頂点 ID・辺 ID の列を返す。有限な結果なら頂点列は $k+1$ 要素、入力辺 ID 列は $k$ 要素で、いずれも通過順。解なしは `nullopt`。`output_limit` は辺数の上限で、解がある場合だけ適用する。$k=0$ は出力上限が $0$ でも始点一つを返せる。上限超過は `std::length_error`。
- 閉路・自己ループ・平行辺・負重みを許す。長さは辺数であり、同じ頂点や辺を繰り返してよい。長さ $0$ では始点と終点が同じ場合のみ費用 0。
- 問い合わせ長が max_length を超える場合や頂点 ID が範囲外の場合は std::out_of_range。
前処理では長さ予算 $L$ のビット長を $b$（$L=0$ なら $b=0$）として、$N^2b$ セルが max_cells 以下でなければならない。
$L>0$ では $L$ と全辺の費用絶対値の最大の積が INT64_MAX 以下であること。超過は std::overflow_error。$L=0$ では辺の端点は検査するが、費用表は作らない。

## 計算量

頂点数 $N\ge1$、辺数 $M$、前処理する最大辺数のビット長 $b$ とする。$b\ge2$ の構築は時間 $O(M+bN^3)$、領域 $O(bN^2)$。$b=1$ の構築は時間 $O(M+N^2)$・領域 $O(N^2)$。$b=0$ では辺の検査だけを $O(M)$ 時間・定数領域で行う（辺がなければ定数時間）。
照会の辺数を $K$、$K$ の立っているビット数を $p$ とすると、費用照会は $O(N+N^2p+\log(K+1))$、一時領域 $O(N)$。復元の追加時間は出力 $O(K+1)$、復元付き照会の一時領域は出力込みで $O(N+Np+K)$。解なしや出力上限超過でも、費用と復元用中継情報は先に求める。[CSES: Graph Paths II](https://cses.fi/problemset/task/1724) の最小費用問い合わせに対応します。 C++20、AVX2 不要です。

2 の冪本の辺を使う最小費用の表を min-plus 積で倍化し、問い合わせ本数の 2 進展開に従って連結する。復元では、各表の中継頂点をたどって入力辺 ID を得る。

```cpp
#include "daily/graph/ExactLengthWalk.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
    const std::vector<ExactWalkArc> arcs{ {0, 1, 4}, {1, 1, -2} };
    const ExactLengthWalkIndex index(2, arcs, 4);
    const auto route = index.walk(0, 1, 3);
    assert(route && route->cost == 0 && route->edges.size() == 3);
}
```
