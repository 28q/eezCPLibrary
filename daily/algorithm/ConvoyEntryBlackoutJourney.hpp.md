---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_42.cpp
    title: tests/sequence_transport/batch2_42.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_42.cpp
    title: tests/sequence_transport/official2_42.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConvoyEntryBlackoutJourney.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConvoyEntryBlackoutJourney.hpp
  bundledCode: "#line 2 \"daily/algorithm/ConvoyEntryBlackoutJourney.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ConvoyEntryBlackoutJourney.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ConvoyEntryBlackoutJourney.hpp\"\
    \n#include <queue>\n#include <optional>\n#include <functional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct ConvoyEntryBlackoutJourney {\n    struct Road{int\
    \ u,v;std::uint32_t minutes;};\n    static std::optional<std::uint64_t> elapsed(int\
    \ n,const std::vector<Road>& roads,const std::vector<int>& convoy,\n         \
    \                                        int s,int t,std::uint32_t start){\n \
    \       using transport_detail::check;using U=std::uint64_t;auto legal=[n](int\
    \ u){return 0<=u&&u<n;};check(legal(s)&&legal(t));\n        int m=transport_detail::size(roads.size());std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n        for(int i=0;i<m;++i){auto [u,v,w]=roads[i];check(legal(u)&&legal(v)&&u!=v&&w);g[u].emplace_back(v,i);g[v].emplace_back(u,i);}\n\
    \        const U inf=std::numeric_limits<U>::max();std::vector<U> began(m,inf),d(n,inf);U\
    \ clock=0;\n        int a=-1,b=-1;\n        for(int id:convoy){check(id>=0&&id<m&&began[id]==inf);auto\
    \ [u,v,w]=roads[id];\n            if(a<0){a=u;b=v;}else{int nexta=-1,nextb=-1;\n\
    \                if(a==u||b==u)nexta=v;\n                if(a==v||b==v)nextb=u;\n\
    \                check(nexta>=0||nextb>=0);a=nexta>=0?nexta:nextb;b=nextb>=0?nextb:a;}\n\
    \            began[id]=clock;clock+=w;\n        }\n        using Item=std::pair<U,int>;std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n        d[s]=start;q.emplace(start,s);\n        while(!q.empty()){auto [time,u]=q.top();q.pop();if(time!=d[u])continue;if(u==t)return\
    \ time-start;\n            for(auto [v,id]:g[u]){U w=roads[id].minutes,x=time;\n\
    \                if(began[id]<=x && x-began[id]<w)x=began[id]+w;\n           \
    \     if(w<=inf-x&&x+w<d[v]){d[v]=x+w;q.emplace(d[v],v);}\n            }}\n  \
    \      return std::nullopt;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConvoyEntryBlackoutJourney.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConvoyEntryBlackoutJourney.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <optional>\n\
    #include <functional>\n#include <utility>\n\nnamespace eez::daily {\nstruct ConvoyEntryBlackoutJourney\
    \ {\n    struct Road{int u,v;std::uint32_t minutes;};\n    static std::optional<std::uint64_t>\
    \ elapsed(int n,const std::vector<Road>& roads,const std::vector<int>& convoy,\n\
    \                                                 int s,int t,std::uint32_t start){\n\
    \        using transport_detail::check;using U=std::uint64_t;auto legal=[n](int\
    \ u){return 0<=u&&u<n;};check(legal(s)&&legal(t));\n        int m=transport_detail::size(roads.size());std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n        for(int i=0;i<m;++i){auto [u,v,w]=roads[i];check(legal(u)&&legal(v)&&u!=v&&w);g[u].emplace_back(v,i);g[v].emplace_back(u,i);}\n\
    \        const U inf=std::numeric_limits<U>::max();std::vector<U> began(m,inf),d(n,inf);U\
    \ clock=0;\n        int a=-1,b=-1;\n        for(int id:convoy){check(id>=0&&id<m&&began[id]==inf);auto\
    \ [u,v,w]=roads[id];\n            if(a<0){a=u;b=v;}else{int nexta=-1,nextb=-1;\n\
    \                if(a==u||b==u)nexta=v;\n                if(a==v||b==v)nextb=u;\n\
    \                check(nexta>=0||nextb>=0);a=nexta>=0?nexta:nextb;b=nextb>=0?nextb:a;}\n\
    \            began[id]=clock;clock+=w;\n        }\n        using Item=std::pair<U,int>;std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n        d[s]=start;q.emplace(start,s);\n        while(!q.empty()){auto [time,u]=q.top();q.pop();if(time!=d[u])continue;if(u==t)return\
    \ time-start;\n            for(auto [v,id]:g[u]){U w=roads[id].minutes,x=time;\n\
    \                if(began[id]<=x && x-began[id]<w)x=began[id]+w;\n           \
    \     if(w<=inf-x&&x+w<d[v]){d[v]=x+w;q.emplace(d[v],v);}\n            }}\n  \
    \      return std::nullopt;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ConvoyEntryBlackoutJourney.hpp
  requiredBy:
  - tests/sequence_transport/official2_42.cpp
  - tests/sequence_transport/batch2_42.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConvoyEntryBlackoutJourney.hpp
layout: document
title: "\u4ED6\u7D4C\u8DEF\u306E\u8FBA\u901A\u904E\u6642\u9593\u5E2F\u306B\u9032\u5165\
  \u7981\u6B62\u3068\u306A\u308B\u6700\u65E9\u5230\u9054\u8DEF"
---

## 問題

先行車の通過順と道路の所要時間が与えられる。先行車が道路内にいる間だけ新規進入できず、既に入った車は進める。指定時刻発の最短所要時間を求める。

## API

`elapsed(n,roads,convoy,s,t,start)`。`Road{u,v,minutes}` は正の所要時間の双方向道路。`convoy` は 0 時発の先行便が通る辺番号列（同一辺は一回）。切れた行程は不可。`start` は非負 32 ビット整数。

## 計算量

時間 $O((N+M)\log(N+M)+L)$、空間 $O(N+M)$。

## なぜ正しいか

通行時間を $w$、先行便の区間を $[a,b)$ とする。入場時刻が区間内なら $b+w$、そうでなければ入場時刻に $w$ を足した時刻が最早到着である。この関数は非減少なので時刻をラベルとするダイクストラ法が使える。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ConvoyEntryBlackoutJourney.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using G=ConvoyEntryBlackoutJourney;
    assert(G::elapsed(3,{{0,1,4},{1,2,2}},{0,1},0,2,1)==9);
}
~~~
{% endraw %}
