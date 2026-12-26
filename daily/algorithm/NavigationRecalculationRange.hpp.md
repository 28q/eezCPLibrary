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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NavigationRecalculationRange.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NavigationRecalculationRange.hpp
  bundledCode: "#line 2 \"daily/algorithm/NavigationRecalculationRange.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/NavigationRecalculationRange.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NavigationRecalculationRange.hpp\"\
    \n#include <queue>\n#include <utility>\n\nnamespace eez::daily {\ninline std::pair<int,int>\
    \ navigation_recalculation_range(int n,const std::vector<std::pair<int,int>>&arc,const\
    \ std::vector<int>&path){\n    using namespace transport_detail;check(n>0&&!path.empty());std::vector<std::vector<int>>out(n),rev(n);for(auto[a,b]:arc){\n\
    \        check(a>=0&&a<n&&b>=0&&b<n);out[a].push_back(b);rev[b].push_back(a);}\n\
    \    std::vector<bool>used(n);for(int v:path){check(v>=0&&v<n&&!used[v]);used[v]=true;}\n\
    \    std::vector<int>d(n,-1);std::queue<int>q;d[path.back()]=0;q.push(path.back());while(!q.empty()){int\
    \ v=q.front();q.pop();\n        for(int u:rev[v])if(d[u]<0){d[u]=d[v]+1;q.push(u);}}\n\
    \    int lo=0,hi=0;for(std::size_t i=1;i<path.size();++i){int a=path[i-1],b=path[i];bool\
    \ actual=false,alternative=false;\n        for(int v:out[a]){actual|=v==b;alternative|=v!=b&&d[v]>=0&&d[a]-1==d[v];}check(actual);\n\
    \        if(d[a]-1!=d[b]){++lo;++hi;}else if(alternative)++hi;}\n    return {lo,hi};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NavigationRecalculationRange.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NavigationRecalculationRange.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <utility>\n\n\
    namespace eez::daily {\ninline std::pair<int,int> navigation_recalculation_range(int\
    \ n,const std::vector<std::pair<int,int>>&arc,const std::vector<int>&path){\n\
    \    using namespace transport_detail;check(n>0&&!path.empty());std::vector<std::vector<int>>out(n),rev(n);for(auto[a,b]:arc){\n\
    \        check(a>=0&&a<n&&b>=0&&b<n);out[a].push_back(b);rev[b].push_back(a);}\n\
    \    std::vector<bool>used(n);for(int v:path){check(v>=0&&v<n&&!used[v]);used[v]=true;}\n\
    \    std::vector<int>d(n,-1);std::queue<int>q;d[path.back()]=0;q.push(path.back());while(!q.empty()){int\
    \ v=q.front();q.pop();\n        for(int u:rev[v])if(d[u]<0){d[u]=d[v]+1;q.push(u);}}\n\
    \    int lo=0,hi=0;for(std::size_t i=1;i<path.size();++i){int a=path[i-1],b=path[i];bool\
    \ actual=false,alternative=false;\n        for(int v:out[a]){actual|=v==b;alternative|=v!=b&&d[v]>=0&&d[a]-1==d[v];}check(actual);\n\
    \        if(d[a]-1!=d[b]){++lo;++hi;}else if(alternative)++hi;}\n    return {lo,hi};\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NavigationRecalculationRange.hpp
  requiredBy:
  - tests/sequence_transport/batch2_11.cpp
  - tests/sequence_transport/official2_11.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NavigationRecalculationRange.hpp
layout: document
title: "\u8A18\u9332\u3057\u305F\u65C5\u7A0B\u3067\u6848\u5185\u304C\u518D\u8A08\u7B97\
  \u3055\u308C\u305F\u56DE\u6570\u306E\u6700\u5C0F\u30FB\u6700\u5927\u3092\u6C42\u3081\
  \u308B"
---

## 問題

無向でなく有向の道路上の実際の移動列に対し、案内が常に目的地への最短路を選んだとき再計算が起きた回数の範囲を求める。

## API

`navigation_recalculation_range(n, arcs, path)`。都市列は非空で全て異なり、連続する二都市間に向きの合う辺が必要。道路本数での最短を案内し、次に指示した都市と実際の次都市が違うときだけ再計算する。戻り値は `(minimum,maximum)`。

## 計算量

$N$ 都市・$M$ 道路に対し時間・空間 $O(N+M)$。

## なぜ正しいか

逆 BFS で終点までの距離を求める。記録した一歩で距離がちょうど 1 減らなければ、どの最短案内もその一歩を指示できず必ず再計算する。距離が 1 減っても、そうなる別の隣接都市があれば異なる案内が可能。再計算のたびに以後の最短経路は選び直せ、再計算しない部分では記録の最短辺を続けて選べるので、下界も上界も同時に達成できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NavigationRecalculationRange.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((navigation_recalculation_range(4,{{0,1},{0,2},{1,3},{2,3}},{0,1,3})==std::pair<int,int>{0,1}));
}
~~~
{% endraw %}
