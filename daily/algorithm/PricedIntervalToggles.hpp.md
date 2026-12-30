---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/SmallTerminalTJoin.hpp
    title: "\u5C11\u6570\u7AEF\u70B9\u306E\u6700\u5C0F\u91CD\u307F T-join (SmallTerminalTJoin)"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transforms/range_05.cpp
    title: tests/sequence_transforms/range_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PricedIntervalToggles.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedIntervalToggles.hpp
  bundledCode: "#line 2 \"daily/algorithm/PricedIntervalToggles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PricedIntervalToggles.hpp.html\n\
    #line 2 \"daily/graph/SmallTerminalTJoin.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalTJoin.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct TJoinEdge { int u,v; std::int64_t weight; };\nstruct TJoinResult { std::int64_t\
    \ weight; std::vector<std::size_t> edges; };\n\n// The odd-degree vertices of\
    \ the returned edge subset are exactly terminals.\ninline std::optional<TJoinResult>\
    \ minimum_small_terminal_t_join(\n    int n,std::span<const TJoinEdge> edges,std::span<const\
    \ int> terminals) {\n    using U=std::uint64_t;\n    using Id=std::size_t;\n \
    \   using Mask=std::uint32_t;\n    constexpr U inf=std::numeric_limits<U>::max();\n\
    \    constexpr U max_cost=std::numeric_limits<std::int64_t>::max();\n    if(n<0)\
    \ throw std::invalid_argument(\"negative T-join vertex count\");\n    if(terminals.size()>22)\
    \ throw std::length_error(\"at most 22 T-join terminals\");\n    auto check=[&](int\
    \ v) {\n        if(v<0 || v>=n) throw std::out_of_range(\"T-join vertex\");\n\
    \    };\n    std::vector<bool> marked(n);\n    for(int v:terminals) {\n      \
    \  check(v);\n        if(marked[v]) throw std::invalid_argument(\"duplicate T-join\
    \ terminal\");\n        marked[v]=true;\n    }\n    U total=0;\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for(Id i=0;i<edges.size();++i) {\n        auto [u,v,w]=edges[i];check(u);check(v);\n\
    \        if(w<0) throw std::invalid_argument(\"negative T-join weight\");\n  \
    \      if(U(w)>max_cost-total) throw std::overflow_error(\"T-join input weight\
    \ sum\");\n        total+=U(w);\n        if(u!=v) {adj[u].push_back(i);adj[v].push_back(i);}\n\
    \    }\n    const auto k=static_cast<unsigned>(terminals.size());\n    if(k&1U)\
    \ return std::nullopt;\n    if(!k) return TJoinResult{0,{}};\n    auto other=[&](Id\
    \ e,int v) {return edges[e].u==v?edges[e].v:edges[e].u;};\n    auto shortest=[&](int\
    \ source,std::vector<Id>* pred) {\n        using Item=std::pair<U,int>;\n    \
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> queue;\n \
    \       std::vector<U> d(n,inf);\n        if(pred) pred->assign(n,edges.size());\n\
    \        d[source]=0;queue.emplace(0,source);\n        while(!queue.empty()) {\n\
    \            auto [dist,u]=queue.top();queue.pop();\n            if(d[u]!=dist)\
    \ continue;\n            for(Id e:adj[u]) {\n                int v=other(e,u);\n\
    \                const U cost=dist+U(edges[e].weight); // at most 2 * INT64_MAX.\n\
    \                if(cost<=total && cost<d[v]) {\n                    d[v]=cost;\n\
    \                    if(pred) (*pred)[v]=e;\n                    queue.emplace(cost,v);\n\
    \                }\n            }\n        }\n        return d;\n    };\n    std::vector<std::vector<U>>\
    \ distance(k,std::vector<U>(k));\n    for(unsigned i=0;i+1<k;++i) {\n        const\
    \ auto d=shortest(terminals[i],nullptr);\n        for(unsigned j=i+1;j<k;++j)\
    \ distance[i][j]=d[terminals[j]];\n    }\n\n    const Mask count=Mask{1}<<k;\n\
    \    std::vector<U> dp(count,inf);\n    std::vector<unsigned char> matched(count);\n\
    \    dp[0]=0;\n    for(Mask mask=1;mask<count;++mask) if(!(std::popcount(mask)&1))\
    \ {\n        const auto i=std::countr_zero(mask);\n        const Mask rest=mask^(Mask{1}<<i);\n\
    \        for(Mask choices=rest;choices;choices&=choices-1) {\n            const\
    \ auto j=std::countr_zero(choices);\n            const U tail=dp[rest^(Mask{1}<<j)],d=distance[i][j];\n\
    \            if(tail!=inf && d<=total-tail && tail+d<dp[mask]) {\n           \
    \     dp[mask]=tail+d;matched[mask]=static_cast<unsigned char>(j);\n         \
    \   }\n        }\n    }\n    if(dp.back()==inf) return std::nullopt;\n    std::vector<bool>\
    \ selected(edges.size());\n    std::vector<Id> predecessor;\n    for(Mask mask=count-1;mask;)\
    \ {\n        const auto i=std::countr_zero(mask);\n        const auto j=matched[mask];\n\
    \        const int s=terminals[i];\n        (void)shortest(s,&predecessor);\n\
    \        for(int v=terminals[j];v!=s;) {\n            const Id e=predecessor[v];\n\
    \            selected[e]=!selected[e];v=other(e,v);\n        }\n        mask^=(Mask{1}<<i)|(Mask{1}<<j);\n\
    \    }\n    TJoinResult ans{static_cast<std::int64_t>(dp.back()),{}};\n    for(Id\
    \ i=0;i<edges.size();++i) if(selected[i]) ans.edges.push_back(i);\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 4 \"daily/algorithm/PricedIntervalToggles.hpp\"\
    \n#include <algorithm>\n#line 8 \"daily/algorithm/PricedIntervalToggles.hpp\"\n\
    #include <numeric>\n#line 13 \"daily/algorithm/PricedIntervalToggles.hpp\"\n\n\
    namespace eez::daily {\nstruct PricedToggleWindow{int left,right,price;};\nstruct\
    \ PricedToggleSet{std::int64_t cost;std::vector<std::size_t> ids;};\n// Choose\
    \ priced binary interval toggles. The 22-odd-boundary limit applies\n// SEPARATELY\
    \ to each connected component of available interval endpoints.\ninline std::optional<PricedToggleSet>\
    \ priced_interval_toggles(\n        std::span<const int> p,std::span<const int>\
    \ q,std::span<const PricedToggleWindow> windows){\n    if(p.size()!=q.size())return\
    \ std::nullopt;\n    if(p.size()>=std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    const int n=int(p.size());\n\
    \    std::vector<int> uf(n+1,-1);\n    auto root=[&](int v){int u=v;while(uf[u]>=0)u=uf[u];while(v!=u){const\
    \ int w=uf[v];uf[v]=u;v=w;}return u;};\n    for(auto [l,r,c]:windows){\n     \
    \   if(l<0 || l>r || r>n || c<0)return std::nullopt;\n        auto a=root(l),b=root(r);if(a==b)continue;if(uf[a]>uf[b])std::swap(a,b);\n\
    \        uf[a]+=uf[b];uf[b]=a;\n    }\n    std::vector<int> local(n+1),sizes(n+1);\n\
    \    std::vector<std::vector<int>> terminals(n+1);\n    int previous=0;\n    for(int\
    \ i=0;i<=n;++i){\n        int d=0;if(i<n){if((p[i]!=0 && p[i]!=1)||(q[i]!=0 &&\
    \ q[i]!=1))return std::nullopt;d=p[i]^q[i];}\n        auto a=root(i);local[i]=sizes[a]++;\n\
    \        if(d!=previous){terminals[a].push_back(local[i]);}previous=d;\n    }\n\
    \    std::vector<std::vector<TJoinEdge>> edges(n+1);std::vector<std::vector<std::size_t>>\
    \ ids(n+1);\n    for(std::size_t j=0;j<windows.size();++j){\n        const auto\
    \ [l,r,c]=windows[j];const auto a=root(l);if(terminals[a].empty() || l==r)continue;\n\
    \        edges[a].push_back({local[l],local[r],c});ids[a].push_back(j);\n    }\n\
    \    for(const auto& ts:terminals)if(ts.size()%2)return std::nullopt;\n    PricedToggleSet\
    \ out{0,{}};\n    for(int i=0;i<=n;++i)if(!terminals[i].empty()){\n        auto\
    \ s=minimum_small_terminal_t_join(sizes[i],edges[i],terminals[i]);if(!s)return\
    \ std::nullopt;\n        if(out.cost>std::numeric_limits<std::int64_t>::max()-s->weight)throw\
    \ std::overflow_error(\"toggle price overflow\");\n        out.cost+=s->weight;for(auto\
    \ id:s->edges)out.ids.push_back(ids[i][id]);\n    }\n    return out;\n}\n}  //\
    \ namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedIntervalToggles.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PricedIntervalToggles.hpp.html\n\
    #include \"../graph/SmallTerminalTJoin.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\nstruct PricedToggleWindow{int left,right,price;};\nstruct PricedToggleSet{std::int64_t\
    \ cost;std::vector<std::size_t> ids;};\n// Choose priced binary interval toggles.\
    \ The 22-odd-boundary limit applies\n// SEPARATELY to each connected component\
    \ of available interval endpoints.\ninline std::optional<PricedToggleSet> priced_interval_toggles(\n\
    \        std::span<const int> p,std::span<const int> q,std::span<const PricedToggleWindow>\
    \ windows){\n    if(p.size()!=q.size())return std::nullopt;\n    if(p.size()>=std::size_t(std::numeric_limits<int>::max()))throw\
    \ std::length_error(\"sequence too long\");\n    const int n=int(p.size());\n\
    \    std::vector<int> uf(n+1,-1);\n    auto root=[&](int v){int u=v;while(uf[u]>=0)u=uf[u];while(v!=u){const\
    \ int w=uf[v];uf[v]=u;v=w;}return u;};\n    for(auto [l,r,c]:windows){\n     \
    \   if(l<0 || l>r || r>n || c<0)return std::nullopt;\n        auto a=root(l),b=root(r);if(a==b)continue;if(uf[a]>uf[b])std::swap(a,b);\n\
    \        uf[a]+=uf[b];uf[b]=a;\n    }\n    std::vector<int> local(n+1),sizes(n+1);\n\
    \    std::vector<std::vector<int>> terminals(n+1);\n    int previous=0;\n    for(int\
    \ i=0;i<=n;++i){\n        int d=0;if(i<n){if((p[i]!=0 && p[i]!=1)||(q[i]!=0 &&\
    \ q[i]!=1))return std::nullopt;d=p[i]^q[i];}\n        auto a=root(i);local[i]=sizes[a]++;\n\
    \        if(d!=previous){terminals[a].push_back(local[i]);}previous=d;\n    }\n\
    \    std::vector<std::vector<TJoinEdge>> edges(n+1);std::vector<std::vector<std::size_t>>\
    \ ids(n+1);\n    for(std::size_t j=0;j<windows.size();++j){\n        const auto\
    \ [l,r,c]=windows[j];const auto a=root(l);if(terminals[a].empty() || l==r)continue;\n\
    \        edges[a].push_back({local[l],local[r],c});ids[a].push_back(j);\n    }\n\
    \    for(const auto& ts:terminals)if(ts.size()%2)return std::nullopt;\n    PricedToggleSet\
    \ out{0,{}};\n    for(int i=0;i<=n;++i)if(!terminals[i].empty()){\n        auto\
    \ s=minimum_small_terminal_t_join(sizes[i],edges[i],terminals[i]);if(!s)return\
    \ std::nullopt;\n        if(out.cost>std::numeric_limits<std::int64_t>::max()-s->weight)throw\
    \ std::overflow_error(\"toggle price overflow\");\n        out.cost+=s->weight;for(auto\
    \ id:s->edges)out.ids.push_back(ids[i][id]);\n    }\n    return out;\n}\n}  //\
    \ namespace eez::daily\n"
  dependsOn:
  - daily/graph/SmallTerminalTJoin.hpp
  isVerificationFile: false
  path: daily/algorithm/PricedIntervalToggles.hpp
  requiredBy:
  - tests/sequence_transforms/range_05.cpp
  timestamp: '2026-12-25 02:14:10+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PricedIntervalToggles.hpp
layout: document
title: "\u8CBB\u7528\u4ED8\u304D\u6307\u5B9A\u533A\u9593\u306E\u30D3\u30C3\u30C8\u53CD\
  \u8EE2\u306B\u3088\u308B\u6700\u5C0F\u5909\u63DB\u8CBB\u7528"
---

指定された価格付き区間を選んで二値列を反転し、目標へ合わせる。 最小費用と、実際に反転する元の区間 ID。

## API

`eez::daily::priced_interval_toggles(p,q,windows)`

区間は [left,right)、価格は非負。端点の連結成分ごとに奇境界 22 点まで。全体で 22 を超えても成分が分かれれば処理できる。不正・不能は `std::nullopt`、容量や費用上限は例外。N<INT_MAX。

**計算量：** 各成分を頂点 $V_c$、辺 $E_c$、奇境界 $T_c$ として、前処理のほかに $O(\sum_c[T_c(E_c+V_c)\log(E_c+2)+T_c2^{T_c}])$ 時間。空間はグラフと最大成分の $O(2^{T_c}+T_c^2)$ 表。

## 使用例

~~~cpp
#include "daily/algorithm/PricedIntervalToggles.hpp"
#include <cassert>
#include <vector>
int main() {
    using namespace eez::daily;
    std::vector<int> p(3),q{1,0,1};
    std::vector<PricedToggleWindow> w{ {0,3,2},{1,2,1},{0,1,4},{2,3,4} };
    assert(priced_interval_toggles(p,q,w)->cost==3);
}
~~~

## 成立する理由

各区間の反転は左右端の差分ビットだけを切り替える。よって [l,r) を端点 l,r の辺とみなすと、不一致ビット列が変化する境界だけを奇次数とする辺集合を選べばよい。どの連結成分も奇次数点は偶数個必要で、成分間の選択は独立。同成分内だけで端点を詰めて SmallTerminalTJoin で最短の端点対経路を組み、元の区間 ID へ戻す。
