---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_30.cpp
    title: tests/sequence_transport/batch2_30.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_30.cpp
    title: tests/sequence_transport/official2_30.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/CircularOneTimePrizeWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularOneTimePrizeWalk.hpp
  bundledCode: "#line 2 \"daily/algorithm/CircularOneTimePrizeWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularOneTimePrizeWalk.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/CircularOneTimePrizeWalk.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct CircularOneTimePrizeWalk\
    \ {\n    using I=std::int64_t; using Stop=std::pair<I,std::uint32_t>;\n    static\
    \ I solve(I circumference,std::span<const Stop> stops){\n        using namespace\
    \ transport_detail;const int n=size(stops.size());check(circumference>0&&circumference<=std::numeric_limits<I>::max()/2);\n\
    \        I prev=0;for(auto[x,v]:stops){(void)v;check(prev<x&&x<circumference);prev=x;}\n\
    \        I best=0;for(bool rev:{false,true}){auto at=[&](int i){auto[x,v]=stops[rev?n-1-i:i];return\
    \ Stop{rev?circumference-x:x,v};};\n            std::vector<I> other(stops.size()+1);I\
    \ total=0;\n            for(int i=n;i-->0;){auto[x,v]=at(i);total+=v;other[i]=std::max(other[i+1],total-(circumference-x));}\n\
    \            best=std::max(best,other[0]);total=0;\n            for(int i=0;i<n;++i){auto[x,v]=at(i);total+=v;best=std::max(best,total-2*x+other[i+1]);}\n\
    \        }\n        return best;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularOneTimePrizeWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/CircularOneTimePrizeWalk.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct CircularOneTimePrizeWalk {\n    using I=std::int64_t; using Stop=std::pair<I,std::uint32_t>;\n\
    \    static I solve(I circumference,std::span<const Stop> stops){\n        using\
    \ namespace transport_detail;const int n=size(stops.size());check(circumference>0&&circumference<=std::numeric_limits<I>::max()/2);\n\
    \        I prev=0;for(auto[x,v]:stops){(void)v;check(prev<x&&x<circumference);prev=x;}\n\
    \        I best=0;for(bool rev:{false,true}){auto at=[&](int i){auto[x,v]=stops[rev?n-1-i:i];return\
    \ Stop{rev?circumference-x:x,v};};\n            std::vector<I> other(stops.size()+1);I\
    \ total=0;\n            for(int i=n;i-->0;){auto[x,v]=at(i);total+=v;other[i]=std::max(other[i+1],total-(circumference-x));}\n\
    \            best=std::max(best,other[0]);total=0;\n            for(int i=0;i<n;++i){auto[x,v]=at(i);total+=v;best=std::max(best,total-2*x+other[i+1]);}\n\
    \        }\n        return best;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/CircularOneTimePrizeWalk.hpp
  requiredBy:
  - tests/sequence_transport/batch2_30.cpp
  - tests/sequence_transport/official2_30.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/CircularOneTimePrizeWalk.hpp
layout: document
title: "\u5186\u5468\u4E0A\u306E\u4E00\u5EA6\u9650\u308A\u306E\u9802\u70B9\u5831\u916C\
  \u2212\u79FB\u52D5\u8DDD\u96E2\u306E\u6700\u5927\u5316"
---

## 問題

周長 $C$、原点以外の地点と非負の報酬が与えられる。原点から両向きに歩いて任意の場所で終了するとき、初めて訪れた地点の報酬和から歩行距離を引いた最大値を求める。

## API

`solve(C, stops)` に周長と、座標昇順の `(位置, 非負整数報酬)` を渡す。原点で直ちに終了してもよい。$0<C\le 2^{62}-1$、地点数は `int` の範囲。

## 計算量

時間 $O(N)$、空間 $O(N)$。

## なぜ正しいか

原点から訪問済みの部分は一つの弧である。両側を探索した軌跡は、終了しない側を往復してから、終了する側を片道で歩く形に短縮できる。一方を何地点まで往復するか決め、重ならない他方の片道利益の最大値を前計算して合成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/CircularOneTimePrizeWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<CircularOneTimePrizeWalk::Stop> a{{2,7},{8,8}};
    assert(CircularOneTimePrizeWalk::solve(10,a)==9);
}
~~~
{% endraw %}
