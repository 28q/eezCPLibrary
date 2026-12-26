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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenThreeStopRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenThreeStopRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/ForbiddenThreeStopRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenThreeStopRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ForbiddenThreeStopRoute.hpp\"\
    \n#include <array>\n#include <list>\n#include <optional>\n#include <queue>\n#include\
    \ <utility>\n\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\
    \ forbidden_three_stop_route(int n,const std::vector<std::pair<int,int>>& roads,\n\
    \    std::vector<std::array<int,3>> forbidden,int s,int t){\n    using namespace\
    \ transport_detail;check(s>=0&&s<n&&t>=0&&t<n);std::vector<std::vector<int>>neighbors(n);\n\
    \    for(auto[a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);neighbors[a].push_back(b);neighbors[b].push_back(a);}\n\
    \    for(auto tr:forbidden)for(int v:tr)check(v>=0&&v<n);\n    std::sort(forbidden.begin(),forbidden.end());std::vector<std::list<int>>unseen(n);\n\
    \    for(int i=0;i<n;++i){auto& a=neighbors[i];std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());unseen[i].assign(a.begin(),a.end());}\n\
    \    struct Rec{int prev,u;std::size_t parent;};constexpr auto none=std::numeric_limits<std::size_t>::max();std::vector<Rec>visit{{-1,s,none}};\n\
    \    for(std::size_t j=0;j<visit.size();++j){auto [p,u,parent]=visit[j];(void)parent;if(u==t){std::vector<int>route;\n\
    \            for(auto i=j;i!=none;i=visit[i].parent)route.push_back(visit[i].u);\n\
    \            std::reverse(route.begin(),route.end());return route;}\n        for(auto\
    \ it=unseen[u].begin();it!=unseen[u].end();){int v=*it;\n            if(std::binary_search(forbidden.begin(),forbidden.end(),std::array<int,3>{p,u,v})){++it;continue;}\n\
    \            it=unseen[u].erase(it);visit.push_back({u,v,j});}}\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenThreeStopRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenThreeStopRoute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <list>\n#include\
    \ <optional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily {\n\
    inline std::optional<std::vector<int>> forbidden_three_stop_route(int n,const\
    \ std::vector<std::pair<int,int>>& roads,\n    std::vector<std::array<int,3>>\
    \ forbidden,int s,int t){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);std::vector<std::vector<int>>neighbors(n);\n\
    \    for(auto[a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);neighbors[a].push_back(b);neighbors[b].push_back(a);}\n\
    \    for(auto tr:forbidden)for(int v:tr)check(v>=0&&v<n);\n    std::sort(forbidden.begin(),forbidden.end());std::vector<std::list<int>>unseen(n);\n\
    \    for(int i=0;i<n;++i){auto& a=neighbors[i];std::sort(a.begin(),a.end());a.erase(std::unique(a.begin(),a.end()),a.end());unseen[i].assign(a.begin(),a.end());}\n\
    \    struct Rec{int prev,u;std::size_t parent;};constexpr auto none=std::numeric_limits<std::size_t>::max();std::vector<Rec>visit{{-1,s,none}};\n\
    \    for(std::size_t j=0;j<visit.size();++j){auto [p,u,parent]=visit[j];(void)parent;if(u==t){std::vector<int>route;\n\
    \            for(auto i=j;i!=none;i=visit[i].parent)route.push_back(visit[i].u);\n\
    \            std::reverse(route.begin(),route.end());return route;}\n        for(auto\
    \ it=unseen[u].begin();it!=unseen[u].end();){int v=*it;\n            if(std::binary_search(forbidden.begin(),forbidden.end(),std::array<int,3>{p,u,v})){++it;continue;}\n\
    \            it=unseen[u].erase(it);visit.push_back({u,v,j});}}\n    return std::nullopt;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ForbiddenThreeStopRoute.hpp
  requiredBy:
  - tests/sequence_transport/batch2_11.cpp
  - tests/sequence_transport/official2_11.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ForbiddenThreeStopRoute.hpp
layout: document
title: "\u6307\u5B9A\u306E\u4E09\u90FD\u5E02\u9023\u7D9A\u8A2A\u554F\u3092\u907F\u3051\
  \u308B\u6700\u77ED\u306E\u65C5\u7A0B"
---

## 問題

無向道路と通行禁止の順序付き三都市列のリストに対し、そのどれも連続して現れない最短経路を構成する。

## API

`forbidden_three_stop_route(n, roads, forbidden, s, t)`。道路は無向で自己ループなし、禁則は順序付き `(a,b,c)`。重複入力を許す。返す都市列の長さから 1 を引くと手数。

## 計算量

$M$ 本の道路、$F$ 個の禁則で時間 $O(N+M\log(M+2)+(M+F)\log(F+2))$、空間 $O(N+M+F)$。

## なぜ正しいか

状態は直前の都市と現在の都市。BFS で現在都市ごとに未発見の次状態のリストを走査する。許される三つ組なら、その次状態を初めて最短で発見したのでリストから永久に除く。除けない一回には、異なる順序付き禁止三つ組が一つ対応する。こうして高次数の都市でも全二段経路を列挙しない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ForbiddenThreeStopRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=forbidden_three_stop_route(4,{{0,1},{1,3},{0,2},{2,3}},{{0,1,3}},0,3);
    assert(r && *r==std::vector<int>({0,2,3}));
}
~~~
{% endraw %}
