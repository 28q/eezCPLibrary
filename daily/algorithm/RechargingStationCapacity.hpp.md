---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/data-structure/UnionFind.hpp
    title: "Union-Find\uFF08\u9023\u7D50\u6210\u5206\u30FB\u30B5\u30A4\u30BA\u30FB\
      \u6210\u5206\u4E00\u89A7\uFF09"
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineLCA.hpp
    title: "\u30AA\u30D5\u30E9\u30A4\u30F3 LCA\uFF08\u6700\u8FD1\u5171\u901A\u7956\
      \u5148\uFF09\u306E\u4E00\u62EC\u8A08\u7B97"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_13.cpp
    title: tests/sequence_transport/batch2_13.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_13.cpp
    title: tests/sequence_transport/official2_13.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/RechargingStationCapacity.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RechargingStationCapacity.hpp
  bundledCode: "#line 2 \"daily/algorithm/RechargingStationCapacity.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/RechargingStationCapacity.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily::transport_detail\
    \ {\nusing U = std::uint64_t;\ninline U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a)\
    \ throw std::overflow_error(\"transport total\");\n    return a+b;\n}\ninline\
    \ int size(std::size_t n) {\n    if (n>static_cast<std::size_t>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"transport size\");\n    return static_cast<int>(n);\n\
    }\ninline void check(bool ok) { if (!ok) throw std::invalid_argument(\"invalid\
    \ transport input\"); }\ninline void bits(std::span<const int> a) { for(int x:a)\
    \ check(x==0 || x==1); }\nstruct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>>\
    \ child;\n    std::vector<int> order,depth;\n    explicit Tree(std::span<const\
    \ int> p):n(size(p.size())),child(n),depth(n) {\n        for(int v=0;v<n;++v)\
    \ {\n            if(p[v]==-1) {check(root==-1);root=v;}\n            else {check(0<=p[v]\
    \ && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n        }\n        check(root>=0);\
    \ order.push_back(root);\n        for(std::size_t i=0;i<order.size();++i) for(int\
    \ u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1; order.push_back(u);\n\
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/data-structure/UnionFind.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/data-structure/UnionFind.hpp.html\n\
    #include <cstddef>\n#line 7 \"daily/data-structure/UnionFind.hpp\"\n#include <utility>\n\
    #line 9 \"daily/data-structure/UnionFind.hpp\"\n\nstruct UnionFind {\n    explicit\
    \ UnionFind(std::uint32_t n) : parent_(checked(n), -1), components_(n) {}\n\n\
    \    std::int32_t leader(std::int32_t x) noexcept {\n        while (parent_[x]\
    \ >= 0) {\n            const auto p = parent_[x];\n            if (parent_[p]\
    \ >= 0) parent_[x] = parent_[p];\n            x = p;\n        }\n        return\
    \ x;\n    }\n    bool same(std::int32_t x, std::int32_t y) noexcept { return leader(x)\
    \ == leader(y); }\n    bool merge(std::int32_t x, std::int32_t y) noexcept {\n\
    \        x = leader(x); y = leader(y);\n        if (x == y) return false;\n  \
    \      if (parent_[x] > parent_[y]) std::swap(x, y);\n        parent_[x] += parent_[y];\n\
    \        parent_[y] = x;\n        --components_;\n        return true;\n    }\n\
    \    std::int32_t size(std::int32_t x) noexcept { return -parent_[leader(x)];\
    \ }\n    std::uint32_t component_count() const noexcept { return components_;\
    \ }\n\n    std::vector<std::vector<std::int32_t>> groups() {\n        std::vector<std::vector<std::int32_t>>\
    \ result;\n        result.reserve(components_);\n        std::vector<std::int32_t>\
    \ id(parent_.size(), -1);\n        for (std::int32_t v = 0; std::size_t(v) < parent_.size();\
    \ ++v) {\n            const auto r = leader(v);\n            if (id[r] < 0) {\n\
    \                id[r] = static_cast<std::int32_t>(result.size());\n         \
    \       result.emplace_back().reserve(-parent_[r]);\n            }\n         \
    \   result[id[r]].push_back(v);\n        }\n        return result;\n    }\n\n\
    private:\n    static std::size_t checked(std::uint32_t n) {\n        if (n > std::uint32_t(std::numeric_limits<std::int32_t>::max()))\n\
    \            throw std::length_error(\"UnionFind size\");\n        return n;\n\
    \    }\n    std::vector<std::int32_t> parent_;\n    std::uint32_t components_;\n\
    };\n\nnamespace eez::daily { using ::UnionFind; }\n#line 2 \"daily/tree/OfflineLCA.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n#line\
    \ 9 \"daily/tree/OfflineLCA.hpp\"\n\nnamespace eez::daily {\n\n// Parent -1 denotes\
    \ a root. Answers are in input query order.\ninline std::vector<int> offline_lca(std::span<const\
    \ int> parent,\n                                    std::span<const std::pair<int,int>>\
    \ queries) {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"too many vertices\");\n    const int n = static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    for (int v=0; v<n; ++v) {\n\
    \        const int p=parent[v];\n        if (p < -1 || p >= n) throw std::out_of_range(\"\
    parent vertex\");\n        if (p >= 0) children[p].push_back(v);\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0; i<queries.size(); ++i) {\n        const auto [u,v]=queries[i];\n\
    \        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"LCA query vertex\"\
    );\n        at[u].emplace_back(v,i);\n        at[v].emplace_back(u,i);\n    }\n\
    \    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n),\
    \ root(n,-1);\n    std::vector<bool> done(n);\n    auto find=[&](int u) {\n  \
    \      while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }\n        return u;\n\
    \    };\n    struct Frame { int vertex; Id next; };\n    std::vector<Frame> stack;\n\
    \    int seen=0;\n    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r;\
    \ ++seen; stack.push_back({v,0}); };\n    for (int r=0; r<n; ++r) if (parent[r]==-1)\
    \ {\n        enter(r,r);\n        while (!stack.empty()) {\n            auto&\
    \ [v,i]=stack.back();\n            if (i<children[v].size()) { enter(children[v][i++],r);\
    \ continue; }\n            done[v]=true;\n            for (auto [w,id]:at[v])\
    \ if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];\n            const int\
    \ u=v;\n            stack.pop_back();\n            if (!stack.empty()) {\n   \
    \             const int p=stack.back().vertex;\n                int a=find(p),b=find(u);\n\
    \                if (size[a]<size[b]) std::swap(a,b);\n                dsu[b]=a;\
    \ size[a]+=size[b]; ancestor[a]=p;\n            }\n        }\n    }\n    if (seen!=n)\
    \ throw std::invalid_argument(\"parent array contains a cycle\");\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 6 \"daily/algorithm/RechargingStationCapacity.hpp\"\
    \n#include <functional>\n#include <optional>\n#include <queue>\n#include <tuple>\n\
    #line 11 \"daily/algorithm/RechargingStationCapacity.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct RechargeRoad{int a,b;std::uint32_t length;};\ninline std::vector<std::optional<std::uint64_t>>\
    \ recharging_station_capacity(int n,const std::vector<RechargeRoad>&roads,const\
    \ std::vector<int>&stations,const std::vector<std::pair<int,int>>&missions){\n\
    \    using namespace transport_detail;check(n>=0);int k=size(stations.size());if(k>std::numeric_limits<int>::max()/2)throw\
    \ std::length_error(\"station merge tree\");\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto\
    \ e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.length);g[e.b].emplace_back(e.a,e.length);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>d(n,hi);std::vector<int>owner(n,-1),id(n,-1);using\
    \ P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>pq;\n\
    \    for(int i=0;i<k;++i){int v=stations[i];check(v>=0&&v<n&&id[v]<0);id[v]=owner[v]=i;d[v]=0;pq.emplace(0,v);}\n\
    \    while(!pq.empty()){auto[x,v]=pq.top();pq.pop();if(x!=d[v])continue;for(auto[w,len]:g[v])if(x+len<d[w]){\n\
    \            d[w]=x+len;owner[w]=owner[v];pq.emplace(d[w],w);}}\n    std::vector<std::tuple<U,int,int>>cut;for(auto[a,b,w]:roads)if(owner[a]>=0&&owner[a]!=owner[b])cut.emplace_back(d[a]+w+d[b],owner[a],owner[b]);\n\
    \    std::sort(cut.begin(),cut.end());UnionFind uf(k);std::vector<int>head(k),parent(k,-1);std::vector<U>level(k,0);for(int\
    \ i=0;i<k;++i)head[i]=i;\n    for(auto[w,a,b]:cut){a=uf.leader(a);b=uf.leader(b);if(a==b)continue;int\
    \ key=size(parent.size());parent[head[a]]=parent[head[b]]=key;parent.push_back(-1);level.push_back(w);uf.merge(a,b);head[uf.leader(a)]=key;}\n\
    \    std::vector<std::pair<int,int>>queries;for(auto[a,b]:missions){check(a>=0&&a<n&&b>=0&&b<n&&id[a]>=0&&id[b]>=0);queries.emplace_back(id[a],id[b]);}\n\
    \    auto lca=offline_lca(parent,queries);std::vector<std::optional<U>>ans;ans.reserve(lca.size());for(int\
    \ v:lca)ans.push_back(v<0?std::nullopt:std::optional<U>(level[v]));\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RechargingStationCapacity.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/RechargingStationCapacity.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../data-structure/UnionFind.hpp\"\
    \n#include \"../tree/OfflineLCA.hpp\"\n#include <functional>\n#include <optional>\n\
    #include <queue>\n#include <tuple>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct RechargeRoad{int a,b;std::uint32_t length;};\ninline std::vector<std::optional<std::uint64_t>>\
    \ recharging_station_capacity(int n,const std::vector<RechargeRoad>&roads,const\
    \ std::vector<int>&stations,const std::vector<std::pair<int,int>>&missions){\n\
    \    using namespace transport_detail;check(n>=0);int k=size(stations.size());if(k>std::numeric_limits<int>::max()/2)throw\
    \ std::length_error(\"station merge tree\");\n    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto\
    \ e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.length);g[e.b].emplace_back(e.a,e.length);}\n\
    \    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>d(n,hi);std::vector<int>owner(n,-1),id(n,-1);using\
    \ P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>pq;\n\
    \    for(int i=0;i<k;++i){int v=stations[i];check(v>=0&&v<n&&id[v]<0);id[v]=owner[v]=i;d[v]=0;pq.emplace(0,v);}\n\
    \    while(!pq.empty()){auto[x,v]=pq.top();pq.pop();if(x!=d[v])continue;for(auto[w,len]:g[v])if(x+len<d[w]){\n\
    \            d[w]=x+len;owner[w]=owner[v];pq.emplace(d[w],w);}}\n    std::vector<std::tuple<U,int,int>>cut;for(auto[a,b,w]:roads)if(owner[a]>=0&&owner[a]!=owner[b])cut.emplace_back(d[a]+w+d[b],owner[a],owner[b]);\n\
    \    std::sort(cut.begin(),cut.end());UnionFind uf(k);std::vector<int>head(k),parent(k,-1);std::vector<U>level(k,0);for(int\
    \ i=0;i<k;++i)head[i]=i;\n    for(auto[w,a,b]:cut){a=uf.leader(a);b=uf.leader(b);if(a==b)continue;int\
    \ key=size(parent.size());parent[head[a]]=parent[head[b]]=key;parent.push_back(-1);level.push_back(w);uf.merge(a,b);head[uf.leader(a)]=key;}\n\
    \    std::vector<std::pair<int,int>>queries;for(auto[a,b]:missions){check(a>=0&&a<n&&b>=0&&b<n&&id[a]>=0&&id[b]>=0);queries.emplace_back(id[a],id[b]);}\n\
    \    auto lca=offline_lca(parent,queries);std::vector<std::optional<U>>ans;ans.reserve(lca.size());for(int\
    \ v:lca)ans.push_back(v<0?std::nullopt:std::optional<U>(level[v]));\n    return\
    \ ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/data-structure/UnionFind.hpp
  - daily/tree/OfflineLCA.hpp
  isVerificationFile: false
  path: daily/algorithm/RechargingStationCapacity.hpp
  requiredBy:
  - tests/sequence_transport/batch2_13.cpp
  - tests/sequence_transport/official2_13.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/RechargingStationCapacity.hpp
layout: document
title: "\u88DC\u7D66\u70B9\u9593\u306E\u8DDD\u96E2\u4E0A\u9650\u306E\u6700\u5C0F\u5024\
  \uFF08\u88DC\u7D66\u70B9\u5BFE\u30DC\u30C8\u30EB\u30CD\u30C3\u30AF\u8DDD\u96E2\uFF09"
---

## 問題

道路距離と補給駅集合から、指定した各補給駅対の間を移動できる最小タンク容量を問い合わせる。

## API

`recharging_station_capacity(n, roads, stations, missions)`。`RechargeRoad{a,b,length}` の長さは非負。駅は都市番号、重複なし。各照会の両端は指定駅で、同じ駅の答えは 0。駅のない成分を含んでもよい。

## 計算量

駅数 $K$、照会数 $Q$ で時間 $O((N+M)\log(N+M)+(K+Q)\alpha(K))$、空間 $O(N+M+K+Q)$。

## なぜ正しいか

全駅から同時に Dijkstra を行い、各頂点に最寄り駅を割り当てる。所有駅の違う道路 $(u,v)$ は、その二駅を $d_u+w+d_v$ 以下の容量で直接つなげる。逆に容量 $C$ で駅間を一充電で結ぶ経路上のどの境界でも、両端の最寄り駅までの距離を使えば境界料金は $C$ 以下。従って閾値ごとの駅の連結はこの境界グラフだけで完全に表現できる。費用順の併合木を作り、二駅の LCA の値を答える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/RechargingStationCapacity.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=recharging_station_capacity(4,{{0,1,4},{1,2,2},{2,3,4}},{0,2,3},{{0,3},{2,3}});
    assert(r[0]==6 && r[1]==4);
}
~~~
{% endraw %}
