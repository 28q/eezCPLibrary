---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_20.cpp
    title: tests/sequence_transport/batch2_20.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_20.cpp
    title: tests/sequence_transport/official2_20.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StationBeaconRemainingReach.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationBeaconRemainingReach.hpp
  bundledCode: "#line 2 \"daily/algorithm/StationBeaconRemainingReach.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StationBeaconRemainingReach.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/StationBeaconRemainingReach.hpp\"\
    \n#include <queue>\n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ station_beacon_remaining_reach(int n,const std::vector<std::pair<int,int>>&\
    \ edges,const std::vector<std::pair<int,int>>& sources){\n    using transport_detail::check;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [v,w]:edges){check(v>=0 && v<n && w>=0 && w<n);g[v].push_back(w);g[w].push_back(v);}\n\
    \    std::vector<int> best(n,-1);std::priority_queue<std::pair<int,int>> q;\n\
    \    for(auto [s,h]:sources){check(s>=0 && s<n && h>=0);if(h>best[s]){best[s]=h;q.emplace(h,s);}}\n\
    \    while(!q.empty()){auto [h,v]=q.top();q.pop();if(best[v]!=h || h==0)continue;\n\
    \        for(int u:g[v])if(best[u]<h-1){best[u]=h-1;q.emplace(h-1,u);}\n    }return\
    \ best;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationBeaconRemainingReach.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StationBeaconRemainingReach.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <utility>\n\n\
    namespace eez::daily {\ninline std::vector<int> station_beacon_remaining_reach(int\
    \ n,const std::vector<std::pair<int,int>>& edges,const std::vector<std::pair<int,int>>&\
    \ sources){\n    using transport_detail::check;check(n>=0);std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [v,w]:edges){check(v>=0 && v<n && w>=0 && w<n);g[v].push_back(w);g[w].push_back(v);}\n\
    \    std::vector<int> best(n,-1);std::priority_queue<std::pair<int,int>> q;\n\
    \    for(auto [s,h]:sources){check(s>=0 && s<n && h>=0);if(h>best[s]){best[s]=h;q.emplace(h,s);}}\n\
    \    while(!q.empty()){auto [h,v]=q.top();q.pop();if(best[v]!=h || h==0)continue;\n\
    \        for(int u:g[v])if(best[u]<h-1){best[u]=h-1;q.emplace(h-1,u);}\n    }return\
    \ best;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/StationBeaconRemainingReach.hpp
  requiredBy:
  - tests/sequence_transport/official2_20.cpp
  - tests/sequence_transport/batch2_20.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StationBeaconRemainingReach.hpp
layout: document
title: "\u5404\u9802\u70B9\u306E\u534A\u5F84\u4EE5\u5185\u306E\u5230\u9054\u53EF\u80FD\
  \u6027\u3068\u6700\u5927\u6B8B\u4F59\u8DDD\u96E2"
---

## 問題

無向道路網と駅ごとの発信半径に対し、いずれかの発信から到達できる駅、および各駅に到達した後に残る最大伝播距離を求める。

## API

`station_beacon_remaining_reach(n, edges, sources)` は駅番号を $0,\dots,N-1$ とし、`sources` の各要素を `(駅, 半径)` とする。半径は非負。空の発信元も扱う。

## 計算量

発信元数 $S$ に対し、時間 $O((N+M+S)\log(N+M+S))$、空間 $O(N+M+S)$。

## なぜ正しいか

大きい残余距離から確定する。未処理の通知は辺を通るたびに弱くなるので、先に確定した駅に後からより強い通知が届くことはない。同じ駅に弱い通知を伝え直す必要はない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StationBeaconRemainingReach.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto h = station_beacon_remaining_reach(4, {{0,1},{1,2}}, {{0,2},{1,0}});
    assert((h == std::vector<int>{2,1,0,-1}));
}
~~~
{% endraw %}
