---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_05.cpp
    title: tests/sequence_transport/batch2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_05.cpp
    title: tests/sequence_transport/official2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/StationTrackModeSwitches.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationTrackModeSwitches.hpp
  bundledCode: "#line 2 \"daily/algorithm/StationTrackModeSwitches.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/StationTrackModeSwitches.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/StationTrackModeSwitches.hpp\"\
    \n#include <deque>\n#include <utility>\n\nnamespace eez::daily {\nstruct SwitchRail{int\
    \ u,v,mode;};\ninline std::vector<int> track_mode_rides(int n,std::span<const\
    \ SwitchRail>roads,std::span<const int> switches,int s,int mode){\n    using namespace\
    \ transport_detail;check(s>=0&&s<n&&n<=std::numeric_limits<int>::max()/2&&(mode==0||mode==1));\n\
    \    std::vector<std::vector<std::pair<int,int>>>g(2*n);\n    for(auto [a,b,m]:roads){check(a>=0&&a<n&&b>=0&&b<n&&(m==0||m==1));a+=m*n;b+=m*n;g[a].emplace_back(b,1);g[b].emplace_back(a,1);}\n\
    \    for(int v:switches){check(v>=0&&v<n);g[v].emplace_back(v+n,0);g[v+n].emplace_back(v,0);}\n\
    \    constexpr int inf=std::numeric_limits<int>::max();std::vector<int>d(2*n,inf);std::deque<std::pair<int,int>>q;q.emplace_back(s+mode*n,0);d[s+mode*n]=0;\n\
    \    while(!q.empty()){auto [u,x]=q.front();q.pop_front();if(d[u]!=x)continue;\n\
    \        for(auto [v,c]:g[u])if(x+c<d[v]){d[v]=x+c;if(c)q.emplace_back(v,x+c);else\
    \ q.emplace_front(v,x);}}\n    for(int v=0;v<n;++v){d[v]=std::min(d[v],d[n+v]);if(d[v]==inf)d[v]=-1;}d.resize(n);return\
    \ d;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationTrackModeSwitches.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/StationTrackModeSwitches.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <deque>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct SwitchRail{int u,v,mode;};\ninline std::vector<int>\
    \ track_mode_rides(int n,std::span<const SwitchRail>roads,std::span<const int>\
    \ switches,int s,int mode){\n    using namespace transport_detail;check(s>=0&&s<n&&n<=std::numeric_limits<int>::max()/2&&(mode==0||mode==1));\n\
    \    std::vector<std::vector<std::pair<int,int>>>g(2*n);\n    for(auto [a,b,m]:roads){check(a>=0&&a<n&&b>=0&&b<n&&(m==0||m==1));a+=m*n;b+=m*n;g[a].emplace_back(b,1);g[b].emplace_back(a,1);}\n\
    \    for(int v:switches){check(v>=0&&v<n);g[v].emplace_back(v+n,0);g[v+n].emplace_back(v,0);}\n\
    \    constexpr int inf=std::numeric_limits<int>::max();std::vector<int>d(2*n,inf);std::deque<std::pair<int,int>>q;q.emplace_back(s+mode*n,0);d[s+mode*n]=0;\n\
    \    while(!q.empty()){auto [u,x]=q.front();q.pop_front();if(d[u]!=x)continue;\n\
    \        for(auto [v,c]:g[u])if(x+c<d[v]){d[v]=x+c;if(c)q.emplace_back(v,x+c);else\
    \ q.emplace_front(v,x);}}\n    for(int v=0;v<n;++v){d[v]=std::min(d[v],d[n+v]);if(d[v]==inf)d[v]=-1;}d.resize(n);return\
    \ d;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/StationTrackModeSwitches.hpp
  requiredBy:
  - tests/sequence_transport/official2_05.cpp
  - tests/sequence_transport/batch2_05.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/StationTrackModeSwitches.hpp
layout: document
title: "\u8FBA\u8272\u4E8C\u7A2E\u985E\u30FB\u6307\u5B9A\u9802\u70B9\u3067\u306E\u5229\
  \u7528\u53EF\u80FD\u8272\u53CD\u8EE2\u4ED8\u304D\u30B0\u30E9\u30D5\u6700\u77ED\u8DEF"
---

## 問題

無向グラフの各辺には二種類のうち一つのラベルが付く。現在の状態ビットと同じラベルの辺だけを通過でき、指定頂点で無料で状態ビットを反転できる。 初期状態から各頂点への最少辺通過数を求める。

## API

`track_mode_rides(n,rails,switches,s,mode)` は全駅への乗車数。`SwitchRail{u,v,mode}` は無向、`mode` は 0/1。転換操作は乗車数に含まれない。到達不能は -1。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

各都市を 2 モードに複製し、同一モード上の線路を費用 1、指定駅でのモード転換を費用 0 の辺として追加する。0–1 BFS の距離は乗車数になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/StationTrackModeSwitches.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<SwitchRail>e{{0,1,0},{1,2,1}};std::vector<int>v{1};
    assert(track_mode_rides(3,e,v,0,0)[2]==2);
}
~~~
{% endraw %}
