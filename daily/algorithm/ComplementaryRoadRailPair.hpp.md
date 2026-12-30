---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_11.cpp
    title: tests/sequence_transport/batch2_11.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_11.cpp
    title: tests/sequence_transport/official2_11.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementaryRoadRailPair.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComplementaryRoadRailPair.hpp
  bundledCode: "#line 2 \"daily/algorithm/ComplementaryRoadRailPair.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementaryRoadRailPair.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ComplementaryRoadRailPair.hpp\"\
    \n#include <list>\n#include <optional>\n#include <queue>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct RoadRailJourney{int hours;std::vector<int>rail,road;};\n\
    inline std::optional<RoadRailJourney> complementary_road_rail_pair(int n,const\
    \ std::vector<std::pair<int,int>>&rail,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);std::vector<std::vector<int>>g(n);bool\
    \ direct=false;\n    for(auto[a,b]:rail){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);direct|=(a==s&&b==t)||(b==s&&a==t);}\n\
    \    if(s==t)return RoadRailJourney{0,{s},{s}};\n    std::queue<int>q;std::vector<int>prev(n,-1),tag(n,-1);prev[s]=s;q.push(s);std::list<int>remaining;\n\
    \    if(direct)for(int i=0;i<n;++i)if(i!=s)remaining.push_back(i);\n    while(!q.empty()&&prev[t]<0){int\
    \ u=q.front();q.pop();if(!direct){for(int v:g[u])if(prev[v]<0){prev[v]=u;q.push(v);}}\n\
    \        else{for(int v:g[u])tag[v]=u;\n            for(auto i=remaining.begin();i!=remaining.end();){int\
    \ v=*i;if(tag[v]==u){++i;continue;}i=remaining.erase(i);prev[v]=u;q.push(v);}}}\n\
    \    if(prev[t]<0)return std::nullopt;\n    std::vector<int>p{t};while(p.back()!=s)p.push_back(prev[p.back()]);std::reverse(p.begin(),p.end());int\
    \ h=size(p.size())-1;\n    if(direct)return RoadRailJourney{h,{s,t},std::move(p)};\n\
    \    return RoadRailJourney{h,std::move(p),{s,t}};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComplementaryRoadRailPair.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementaryRoadRailPair.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <list>\n#include <optional>\n\
    #include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct RoadRailJourney{int\
    \ hours;std::vector<int>rail,road;};\ninline std::optional<RoadRailJourney> complementary_road_rail_pair(int\
    \ n,const std::vector<std::pair<int,int>>&rail,int s,int t){\n    using namespace\
    \ transport_detail;check(s>=0&&s<n&&t>=0&&t<n);std::vector<std::vector<int>>g(n);bool\
    \ direct=false;\n    for(auto[a,b]:rail){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);direct|=(a==s&&b==t)||(b==s&&a==t);}\n\
    \    if(s==t)return RoadRailJourney{0,{s},{s}};\n    std::queue<int>q;std::vector<int>prev(n,-1),tag(n,-1);prev[s]=s;q.push(s);std::list<int>remaining;\n\
    \    if(direct)for(int i=0;i<n;++i)if(i!=s)remaining.push_back(i);\n    while(!q.empty()&&prev[t]<0){int\
    \ u=q.front();q.pop();if(!direct){for(int v:g[u])if(prev[v]<0){prev[v]=u;q.push(v);}}\n\
    \        else{for(int v:g[u])tag[v]=u;\n            for(auto i=remaining.begin();i!=remaining.end();){int\
    \ v=*i;if(tag[v]==u){++i;continue;}i=remaining.erase(i);prev[v]=u;q.push(v);}}}\n\
    \    if(prev[t]<0)return std::nullopt;\n    std::vector<int>p{t};while(p.back()!=s)p.push_back(prev[p.back()]);std::reverse(p.begin(),p.end());int\
    \ h=size(p.size())-1;\n    if(direct)return RoadRailJourney{h,{s,t},std::move(p)};\n\
    \    return RoadRailJourney{h,std::move(p),{s,t}};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ComplementaryRoadRailPair.hpp
  requiredBy:
  - tests/sequence_transport/batch2_11.cpp
  - tests/sequence_transport/official2_11.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ComplementaryRoadRailPair.hpp
layout: document
title: "\u30B0\u30E9\u30D5\u3068\u88DC\u30B0\u30E9\u30D5\u3067\u7D42\u70B9\u4EE5\u5916\
  \u3067\u975E\u885D\u7A81\u306A\u4E8C\u6B69\u9053\u306E\u6700\u65E9\u5230\u9054"
---

## 問題

全都市間の各組が鉄道か道路の一方でつながる。二人は別々の交通種別で始点から終点へ進み、終点以外の同時滞在を避ける最早完了時間。

## API

`complementary_road_rail_pair(n, rail, s, t)`。自己ループを除く異なる都市の組はすべて鉄道か道路の一方。`optional<RoadRailJourney>` の `.rail`, `.road` に復元した順を格納。終点では待機できる。

## 計算量

$N$ 都市、$M$ 本の鉄道で時間・空間 $O(N+M)$。道路の補集合全体は列挙しない。

## なぜ正しいか

始点と終点の間には必ず片方の直通路がある。その乗り物を一手で終点に着かせれば、もう一方の最短路と途中で衝突しない。よって他方の最短路が答え。補グラフ BFS は未訪問都市のリストを持ち、現在の鉄道隣接を印付けしてそれ以外をまとめて取り除く。走査が失敗した一回は対応する鉄道辺に課金できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ComplementaryRoadRailPair.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=complementary_road_rail_pair(4,{{0,3},{0,2}},0,3);
    assert(r && r->hours==2 && r->rail==std::vector<int>({0,3}));
}
~~~
{% endraw %}
