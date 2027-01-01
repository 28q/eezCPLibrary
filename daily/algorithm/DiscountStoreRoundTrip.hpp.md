---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/graph/ShortestPath.hpp
    title: "\u975E\u8CA0\u8FBA\u306E\u6700\u77ED\u8DEF\uFF1ABFS\u30FB0\u20131 BFS\u30FB\
      Dijkstra"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_40.cpp
    title: tests/sequence_transport/batch2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_40.cpp
    title: tests/sequence_transport/official2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/DiscountStoreRoundTrip.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiscountStoreRoundTrip.hpp
  bundledCode: "#line 2 \"daily/algorithm/DiscountStoreRoundTrip.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/DiscountStoreRoundTrip.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 2 \"daily/graph/ShortestPath.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/ShortestPath.hpp.html\n#line\
    \ 4 \"daily/graph/ShortestPath.hpp\"\n#include <cstddef>\n#line 6 \"daily/graph/ShortestPath.hpp\"\
    \n#include <deque>\n#include <functional>\n#line 9 \"daily/graph/ShortestPath.hpp\"\
    \n#include <optional>\n#include <queue>\n#line 12 \"daily/graph/ShortestPath.hpp\"\
    \n#include <utility>\n#line 14 \"daily/graph/ShortestPath.hpp\"\n\nnamespace eez::daily\
    \ {\nstruct WeightedArc { int to; std::int64_t cost; };\nusing WeightedDigraph\
    \ = std::vector<std::vector<WeightedArc>>;\nstruct ShortestPaths {\n    std::vector<std::optional<std::int64_t>>\
    \ dist;\n    std::vector<int> parent; // -1 at sources and unreachable vertices\n\
    \    std::vector<int> path(int to) const {\n        if (!dist.at(to)) return {};\n\
    \        std::vector<int> vs;\n        for (int v = to; v != -1; v = parent[v])\
    \ vs.push_back(v);\n        std::reverse(vs.begin(), vs.end()); return vs;\n \
    \   }\n};\n\ninline ShortestPaths bfs(const std::vector<std::vector<int>>& g,\
    \ const std::vector<int>& sources) {\n    ShortestPaths r; r.dist.resize(g.size());\
    \ r.parent.assign(g.size(), -1);\n    std::queue<int> q;\n    for (int s : sources)\
    \ if (!r.dist.at(s)) { r.dist[s] = 0; q.push(s); }\n    while (!q.empty()) {\n\
    \        int v = q.front(); q.pop();\n        for (int u : g[v]) if (!r.dist.at(u))\
    \ {\n            r.dist[u] = *r.dist[v]+1; r.parent[u] = v; q.push(u);\n     \
    \   }\n    }\n    return r;\n}\ninline ShortestPaths bfs(const std::vector<std::vector<int>>&\
    \ g, int source) {\n    return bfs(g, std::vector<int>{source});\n}\n\nnamespace\
    \ shortest_path_detail {\nusing Item = std::pair<std::int64_t,int>;\ntemplate<class\
    \ Push, class Pop, class Empty>\nShortestPaths search(const WeightedDigraph& g,\
    \ const std::vector<int>& sources,\n                     bool binary, Push push,\
    \ Pop pop, Empty empty) {\n    ShortestPaths r; r.dist.resize(g.size()); r.parent.assign(g.size(),\
    \ -1);\n    for (int s : sources) if (!r.dist.at(s)) { r.dist[s] = 0; push(Item{0,s},\
    \ 0); }\n    while (!empty()) {\n        auto [d,v] = pop();\n        if (d !=\
    \ *r.dist[v]) continue;\n        for (auto [w,c] : g[v]) {\n            auto&\
    \ best = r.dist.at(w);\n            if (c < 0 || (binary && c > 1)) throw std::invalid_argument(\"\
    edge cost\");\n            if (c > std::numeric_limits<std::int64_t>::max() -\
    \ d) continue;\n            if (!best || d+c < *best) {\n                best\
    \ = d+c; r.parent[w] = v; push(Item{*best,w}, c);\n            }\n        }\n\
    \    }\n    return r;\n}\n} // namespace shortest_path_detail\n\ninline ShortestPaths\
    \ dijkstra(const WeightedDigraph& g, const std::vector<int>& sources) {\n    using\
    \ namespace shortest_path_detail;\n    std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n    return search(g, sources, false, [&](Item x, auto){q.push(x);},\n  \
    \                [&]{auto x = q.top(); q.pop(); return x;}, [&]{return q.empty();});\n\
    }\ninline ShortestPaths dijkstra(const WeightedDigraph& g, int source) {\n   \
    \ return dijkstra(g, std::vector<int>{source});\n}\ninline ShortestPaths zero_one_bfs(const\
    \ WeightedDigraph& g, const std::vector<int>& sources) {\n    using namespace\
    \ shortest_path_detail;\n    std::deque<Item> q;\n    return search(g, sources,\
    \ true, [&](Item x, auto c){if (c) q.push_back(x); else q.push_front(x);},\n \
    \                 [&]{auto x = q.front(); q.pop_front(); return x;}, [&]{return\
    \ q.empty();});\n}\ninline ShortestPaths zero_one_bfs(const WeightedDigraph& g,\
    \ int source) {\n    return zero_one_bfs(g, std::vector<int>{source});\n}\n} //\
    \ namespace eez::daily\n#line 5 \"daily/algorithm/DiscountStoreRoundTrip.hpp\"\
    \n#include <bit>\n#include <map>\n\nnamespace eez::daily {\nstruct DiscountStoreRoundTrip\
    \ {\n    struct Road {int u,v; std::uint32_t cost;};\n    struct Deal {int store;\
    \ std::uint32_t saving;};\n    static std::uint64_t maximum(int n,const std::vector<Road>&\
    \ roads,int home,const std::vector<Deal>& deals) {\n        using transport_detail::check;\
    \ using U=std::uint64_t;\n        check(home>=0 && home<n); WeightedDigraph g(n);\n\
    \        for(auto [u,v,c]:roads) {check(u>=0 && u<n && v>=0 && v<n); g[u].push_back({v,c});g[v].push_back({u,c});}\n\
    \        std::map<int,U> price; U total=0;\n        for(auto [v,a]:deals) {check(v>=0\
    \ && v<n);total=transport_detail::add(total,a);if(a)price[v]+=a;}\n        U fixed=price[home];price.erase(home);check(price.size()<=18);\n\
    \        int k=static_cast<int>(price.size()); if(!k)return fixed;\n        std::vector<int>\
    \ stops{home};std::vector<U> save;\n        for(auto [v,a]:price){stops.push_back(v);save.push_back(a);}\n\
    \        const U inf=std::numeric_limits<U>::max();check(total<inf);\n       \
    \ std::vector<std::vector<U>> d(k+1,std::vector<U>(k+1,inf));\n        for(int\
    \ i=0;i<=k;++i){auto p=dijkstra(g,stops[i]);for(int j=0;j<=k;++j) if(p.dist[stops[j]])\
    \ d[i][j]=*p.dist[stops[j]];}\n        int m=1<<k;std::vector<U> dp(std::size_t(m)*k,inf),discount(m);\n\
    \        auto at=[&](int mask,int j)->U&{return dp[std::size_t(mask)*k+j];};\n\
    \        for(int j=0;j<k;++j) at(1<<j,j)=d[0][j+1];\n        U best=fixed;\n \
    \       for(int mask=1;mask<m;++mask){\n            int b=std::countr_zero(static_cast<unsigned>(mask));discount[mask]=discount[mask^(1<<b)]+save[b];\n\
    \            for(int j=0;j<k;++j) if((mask>>j&1) && at(mask,j)<=total) {\n   \
    \             U c=at(mask,j),budget=fixed+discount[mask];\n                if(c<=budget\
    \ && d[j+1][0]<=budget-c)best=std::max(best,budget-c-d[j+1][0]);\n           \
    \     for(int l=0;l<k;++l) if(!(mask>>l&1) && d[j+1][l+1]<=total-c)\n        \
    \            at(mask|(1<<l),l)=std::min(at(mask|(1<<l),l),c+d[j+1][l+1]);\n  \
    \          }\n        }\n        return best;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiscountStoreRoundTrip.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/DiscountStoreRoundTrip.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include \"../graph/ShortestPath.hpp\"\n\
    #include <bit>\n#include <map>\n\nnamespace eez::daily {\nstruct DiscountStoreRoundTrip\
    \ {\n    struct Road {int u,v; std::uint32_t cost;};\n    struct Deal {int store;\
    \ std::uint32_t saving;};\n    static std::uint64_t maximum(int n,const std::vector<Road>&\
    \ roads,int home,const std::vector<Deal>& deals) {\n        using transport_detail::check;\
    \ using U=std::uint64_t;\n        check(home>=0 && home<n); WeightedDigraph g(n);\n\
    \        for(auto [u,v,c]:roads) {check(u>=0 && u<n && v>=0 && v<n); g[u].push_back({v,c});g[v].push_back({u,c});}\n\
    \        std::map<int,U> price; U total=0;\n        for(auto [v,a]:deals) {check(v>=0\
    \ && v<n);total=transport_detail::add(total,a);if(a)price[v]+=a;}\n        U fixed=price[home];price.erase(home);check(price.size()<=18);\n\
    \        int k=static_cast<int>(price.size()); if(!k)return fixed;\n        std::vector<int>\
    \ stops{home};std::vector<U> save;\n        for(auto [v,a]:price){stops.push_back(v);save.push_back(a);}\n\
    \        const U inf=std::numeric_limits<U>::max();check(total<inf);\n       \
    \ std::vector<std::vector<U>> d(k+1,std::vector<U>(k+1,inf));\n        for(int\
    \ i=0;i<=k;++i){auto p=dijkstra(g,stops[i]);for(int j=0;j<=k;++j) if(p.dist[stops[j]])\
    \ d[i][j]=*p.dist[stops[j]];}\n        int m=1<<k;std::vector<U> dp(std::size_t(m)*k,inf),discount(m);\n\
    \        auto at=[&](int mask,int j)->U&{return dp[std::size_t(mask)*k+j];};\n\
    \        for(int j=0;j<k;++j) at(1<<j,j)=d[0][j+1];\n        U best=fixed;\n \
    \       for(int mask=1;mask<m;++mask){\n            int b=std::countr_zero(static_cast<unsigned>(mask));discount[mask]=discount[mask^(1<<b)]+save[b];\n\
    \            for(int j=0;j<k;++j) if((mask>>j&1) && at(mask,j)<=total) {\n   \
    \             U c=at(mask,j),budget=fixed+discount[mask];\n                if(c<=budget\
    \ && d[j+1][0]<=budget-c)best=std::max(best,budget-c-d[j+1][0]);\n           \
    \     for(int l=0;l<k;++l) if(!(mask>>l&1) && d[j+1][l+1]<=total-c)\n        \
    \            at(mask|(1<<l),l)=std::min(at(mask|(1<<l),l),c+d[j+1][l+1]);\n  \
    \          }\n        }\n        return best;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  - daily/graph/ShortestPath.hpp
  isVerificationFile: false
  path: daily/algorithm/DiscountStoreRoundTrip.hpp
  requiredBy:
  - tests/sequence_transport/official2_40.cpp
  - tests/sequence_transport/batch2_40.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/DiscountStoreRoundTrip.hpp
layout: document
title: "\u521D\u56DE\u9802\u70B9\u5229\u5F97\u3068\u8FBA\u8CBB\u7528\u306E\u5DEE\u3092\
  \u6700\u5927\u5316\u3059\u308B\u9589\u6B69\u9053"
---

## 問題

道路費と各店の一度限りの割引額が与えられる。自宅発着の買い回りで、適用した割引合計と道路費の差を最大化する。

## API

`maximum(n, roads, home, deals)`。`Road{u,v,cost}` は双方向、`Deal{store,saving}` の同じ店舗の割引は合算する。金額は同一の整数単位で非負。自宅以外の割引店舗は 18 店以下。

## 計算量

割引店舗数 $K$、道路数 $M$ に対し時間 $O((K+1)(N+M)\log(N+M)+2^K K^2)$、空間 $O(N+M+2^K K)$。

## なぜ正しいか

自宅と各店の間を最短距離に置き換え、選んだ店舗集合と最後の店舗ごとの最少費用を求める。帰路を加えた費用を割引合計から引く。最短路が別の店を通った場合、その店を明示的に挿入しても移動費は増えない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/DiscountStoreRoundTrip.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using R = DiscountStoreRoundTrip;
    assert(R::maximum(2,{{0,1,8}},0,{{1,10},{1,9}}) == 3);
}
~~~
{% endraw %}
