---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_12.cpp
    title: tests/sequence_transport/batch2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_12.cpp
    title: tests/sequence_transport/official2_12.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AssignedRoadPricesThreeStop.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AssignedRoadPricesThreeStop.hpp
  bundledCode: "#line 2 \"daily/algorithm/AssignedRoadPricesThreeStop.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AssignedRoadPricesThreeStop.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AssignedRoadPricesThreeStop.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ assigned_road_prices_three_stop(int n,const std::vector<std::pair<int,int>>&road,\n\
    \    std::vector<std::uint32_t>price,int a,int b,int c){\n    using namespace\
    \ transport_detail;check(road.size()==price.size()&&a>=0&&a<n&&b>=0&&b<n&&c>=0&&c<n);size(road.size());std::vector<std::vector<int>>g(n);\n\
    \    for(auto[u,v]:road){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \    auto bfs=[&](int s){std::vector<int>d(n,-1),q{s};d[s]=0;for(std::size_t i=0;i<q.size();++i)for(int\
    \ w:g[q[i]])if(d[w]<0){d[w]=d[q[i]]+1;q.push_back(w);}return d;};\n    auto da=bfs(a),db=bfs(b),dc=bfs(c);std::sort(price.begin(),price.end());std::vector<U>pref(price.size()+1);\n\
    \    for(std::size_t i=0;i<price.size();++i)pref[i+1]=pref[i]+price[i];\n    std::optional<U>ans;for(int\
    \ v=0;v<n;++v)if(da[v]>=0&&db[v]>=0&&dc[v]>=0){U len=U(da[v])+db[v]+dc[v];if(len>price.size())continue;\n\
    \        U x=pref[db[v]]+pref[static_cast<std::size_t>(len)];if(!ans||x<*ans)ans=x;}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AssignedRoadPricesThreeStop.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AssignedRoadPricesThreeStop.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> assigned_road_prices_three_stop(int\
    \ n,const std::vector<std::pair<int,int>>&road,\n    std::vector<std::uint32_t>price,int\
    \ a,int b,int c){\n    using namespace transport_detail;check(road.size()==price.size()&&a>=0&&a<n&&b>=0&&b<n&&c>=0&&c<n);size(road.size());std::vector<std::vector<int>>g(n);\n\
    \    for(auto[u,v]:road){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \    auto bfs=[&](int s){std::vector<int>d(n,-1),q{s};d[s]=0;for(std::size_t i=0;i<q.size();++i)for(int\
    \ w:g[q[i]])if(d[w]<0){d[w]=d[q[i]]+1;q.push_back(w);}return d;};\n    auto da=bfs(a),db=bfs(b),dc=bfs(c);std::sort(price.begin(),price.end());std::vector<U>pref(price.size()+1);\n\
    \    for(std::size_t i=0;i<price.size();++i)pref[i+1]=pref[i]+price[i];\n    std::optional<U>ans;for(int\
    \ v=0;v<n;++v)if(da[v]>=0&&db[v]>=0&&dc[v]>=0){U len=U(da[v])+db[v]+dc[v];if(len>price.size())continue;\n\
    \        U x=pref[db[v]]+pref[static_cast<std::size_t>(len)];if(!ans||x<*ans)ans=x;}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AssignedRoadPricesThreeStop.hpp
  requiredBy:
  - tests/sequence_transport/batch2_12.cpp
  - tests/sequence_transport/official2_12.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AssignedRoadPricesThreeStop.hpp
layout: document
title: "\u9053\u8DEF\u306B\u6599\u91D1\u3092\u5272\u308A\u5F53\u3066\u3001\u6307\u5B9A\
  \u4E09\u90FD\u5E02\u3092\u9806\u756A\u306B\u901A\u308B\u5408\u8A08\u3092\u6700\u5B89\
  \u306B\u3059\u308B"
---

## 問題

無向道路の重みに与えられた料金の多重集合を任意に割当てる。三都市 A→B→C の移動料金を最小化する。

## API

`assigned_road_prices_three_stop(n, roads, prices, a, b, c)`。各道路は無向、料金の個数は道路と一致。道路を通る度に同じ費用を支払い、$a\to b\to c$ と進む。到達不能は `nullopt`。

## 計算量

$M$ 道路、$N$ 都市で時間 $O(N+M\log M)$、空間 $O(N+M)$。

## なぜ正しいか

固定した料金に対し、中央都市 $b$ を根に最短路木を一つ取る。$a,c$ への二枝の最後の共通頂点を $x$ とすると、$b$ から $x$ への道だけ二度使う。三方向の各枝長はそれぞれ BFS 距離以上なので、昇順料金の累積和を $P$ として $P[d_b]+P[d_a+d_b+d_c]$ が下界。逆に三つの BFS 最短路を選び、$b$ 側の辺から安い順に割り当てればこの額以下で通れる。枝が重なった場合は、すでに割り当てた安価な辺を再利用するだけ。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AssignedRoadPricesThreeStop.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(assigned_road_prices_three_stop(3,{{0,1},{1,2}},{1,5},0,2,1)==7);
}
~~~
{% endraw %}
