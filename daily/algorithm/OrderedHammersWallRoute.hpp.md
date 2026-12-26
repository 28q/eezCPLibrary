---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_10.cpp
    title: tests/sequence_transport/batch2_10.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_10.cpp
    title: tests/sequence_transport/official2_10.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedHammersWallRoute.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedHammersWallRoute.hpp
  bundledCode: "#line 2 \"daily/algorithm/OrderedHammersWallRoute.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedHammersWallRoute.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OrderedHammersWallRoute.hpp\"\
    \n#include <array>\n#include <optional>\n\nnamespace eez::daily {\ninline std::optional<std::uint64_t>\
    \ ordered_hammers_wall_route(std::int32_t goal,const std::vector<std::int32_t>&wall,const\
    \ std::vector<std::int32_t>&hammer){\n    using namespace transport_detail;check(wall.size()==hammer.size()&&goal!=0);int\
    \ k=size(wall.size());\n    if(k>(std::numeric_limits<int>::max()-2)/2)throw std::length_error(\"\
    wall count\");\n    std::vector<std::int32_t>x{0,goal};x.insert(x.end(),wall.begin(),wall.end());x.insert(x.end(),hammer.begin(),hammer.end());std::sort(x.begin(),x.end());\n\
    \    check(std::adjacent_find(x.begin(),x.end())==x.end());int n=size(x.size());\n\
    \    auto index=[&](std::int32_t p){return static_cast<int>(std::lower_bound(x.begin(),x.end(),p)-x.begin());};\n\
    \    std::vector<int>key(n,-1);for(int i=0;i<k;++i)key[index(wall[i])]=index(hammer[i]);int\
    \ start=index(0),dest=index(goal);\n    constexpr U hi=std::numeric_limits<U>::max();std::vector<std::array<U,2>>now(n,{hi,hi}),later(n,{hi,hi});now[start]={0,0};U\
    \ ans=hi;\n    auto gap=[&](int a,int b){return U(std::int64_t(x[b])-x[a]);};\n\
    \    for(int length=1;length<=n;++length){std::fill(later.begin(),later.end(),std::array<U,2>{hi,hi});\n\
    \        for(int l=std::max(0,start-length+1);l<=std::min(start,n-length);++l){int\
    \ r=l+length-1;auto cur=now[l];\n            if(l==dest)ans=std::min(ans,cur[0]);\n\
    \            if(r==dest)ans=std::min(ans,cur[1]);\n            auto open=[&](int\
    \ v){return key[v]<0||(key[v]>=l&&key[v]<=r);};\n            for(int side:{0,1})if(cur[side]!=hi){int\
    \ p=side?r:l;\n                if(l&&open(l-1))later[l-1][0]=std::min(later[l-1][0],cur[side]+gap(l-1,p));\n\
    \                if(r+1<n&&open(r+1))later[l][1]=std::min(later[l][1],cur[side]+gap(p,r+1));}}\n\
    \        now.swap(later);}\n    if(ans==hi)return std::nullopt;\n    return ans;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedHammersWallRoute.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedHammersWallRoute.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <optional>\n\
    \nnamespace eez::daily {\ninline std::optional<std::uint64_t> ordered_hammers_wall_route(std::int32_t\
    \ goal,const std::vector<std::int32_t>&wall,const std::vector<std::int32_t>&hammer){\n\
    \    using namespace transport_detail;check(wall.size()==hammer.size()&&goal!=0);int\
    \ k=size(wall.size());\n    if(k>(std::numeric_limits<int>::max()-2)/2)throw std::length_error(\"\
    wall count\");\n    std::vector<std::int32_t>x{0,goal};x.insert(x.end(),wall.begin(),wall.end());x.insert(x.end(),hammer.begin(),hammer.end());std::sort(x.begin(),x.end());\n\
    \    check(std::adjacent_find(x.begin(),x.end())==x.end());int n=size(x.size());\n\
    \    auto index=[&](std::int32_t p){return static_cast<int>(std::lower_bound(x.begin(),x.end(),p)-x.begin());};\n\
    \    std::vector<int>key(n,-1);for(int i=0;i<k;++i)key[index(wall[i])]=index(hammer[i]);int\
    \ start=index(0),dest=index(goal);\n    constexpr U hi=std::numeric_limits<U>::max();std::vector<std::array<U,2>>now(n,{hi,hi}),later(n,{hi,hi});now[start]={0,0};U\
    \ ans=hi;\n    auto gap=[&](int a,int b){return U(std::int64_t(x[b])-x[a]);};\n\
    \    for(int length=1;length<=n;++length){std::fill(later.begin(),later.end(),std::array<U,2>{hi,hi});\n\
    \        for(int l=std::max(0,start-length+1);l<=std::min(start,n-length);++l){int\
    \ r=l+length-1;auto cur=now[l];\n            if(l==dest)ans=std::min(ans,cur[0]);\n\
    \            if(r==dest)ans=std::min(ans,cur[1]);\n            auto open=[&](int\
    \ v){return key[v]<0||(key[v]>=l&&key[v]<=r);};\n            for(int side:{0,1})if(cur[side]!=hi){int\
    \ p=side?r:l;\n                if(l&&open(l-1))later[l-1][0]=std::min(later[l-1][0],cur[side]+gap(l-1,p));\n\
    \                if(r+1<n&&open(r+1))later[l][1]=std::min(later[l][1],cur[side]+gap(p,r+1));}}\n\
    \        now.swap(later);}\n    if(ans==hi)return std::nullopt;\n    return ans;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OrderedHammersWallRoute.hpp
  requiredBy:
  - tests/sequence_transport/batch2_10.cpp
  - tests/sequence_transport/official2_10.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OrderedHammersWallRoute.hpp
layout: document
title: "\u5BFE\u5FDC\u3059\u308B\u30CF\u30F3\u30DE\u30FC\u3092\u62FE\u3044\u306A\u304C\
  \u3089\u6570\u76F4\u7DDA\u306E\u58C1\u3092\u8D8A\u3048\u3066\u30B4\u30FC\u30EB\u3078\
  \u5411\u304B\u3046"
---

## 問題

通過には専用ハンマーを要する壁と道具の座標から、始点0から目的地への最短歩行距離を求める。

## API

`ordered_hammers_wall_route(goal, wall, hammer)`。すべての座標は `int32_t`、0・目標・全道具・全壁は相異なる。壁と道具の同じ添字は対応する。

## 計算量

$N$ 組に対して時間 $O(N^2)$、空間 $O(N)$。

## なぜ正しいか

一度でも通った座標の集合は原点を含む区間である。新しい壁へ進めるのは、対応する道具の位置が現在の区間に入っている場合だけ。区間のどちらの端にいるかを分け、未訪問の隣の位置へ区間を広げる。端を往復する費用は座標差で完全に決まる。長さごとに隣の層だけを持てばよい。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OrderedHammersWallRoute.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(ordered_hammers_wall_route(6,{3},{-2})==10);
    assert(!ordered_hammers_wall_route(6,{3},{5}));
}
~~~
{% endraw %}
