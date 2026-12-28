---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WalkingSubwayTransfers.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WalkingSubwayTransfers.hpp
  bundledCode: "#line 2 \"daily/algorithm/WalkingSubwayTransfers.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WalkingSubwayTransfers.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/WalkingSubwayTransfers.hpp\"\
    \n#include <cmath>\n#include <utility>\n\nnamespace eez::daily {\nstruct WalkingSubwayTransfers\
    \ {\n    using Point=std::pair<int,int>;\n    static long double time(Point start,Point\
    \ goal,const std::vector<std::vector<Point>>& lines,\n                       \
    \     long double walk,long double train){\n        using transport_detail::check;\n\
    \        check(walk>0 && train>0 && std::isfinite(walk) && std::isfinite(train));\n\
    \        std::vector<Point> p{start,goal};std::vector<std::vector<int>> express(2);\n\
    \        for(const auto& line:lines){int previous=-1;for(auto x:line){\n     \
    \       int v=transport_detail::size(p.size());p.push_back(x);express.emplace_back();\n\
    \            if(previous>=0){express[v].push_back(previous);express[previous].push_back(v);}previous=v;\n\
    \        }}\n        int n=transport_detail::size(p.size());\n        using F=long\
    \ double;std::vector<F> d(n,std::numeric_limits<F>::infinity());d[0]=0;\n    \
    \    std::vector<bool> done(n);\n        auto dist=[&](int u,int v){return std::hypot(static_cast<F>(p[u].first)-p[v].first,static_cast<F>(p[u].second)-p[v].second);};\n\
    \        for(int step=0;step<n;++step){\n            int v=-1;for(int j=0;j<n;++j)if(!done[j]&&(v<0||d[j]<d[v]))v=j;\n\
    \            if(v==1)break;\n            done[v]=true;\n            for(int j=0;j<n;++j)\
    \ if(!done[j])d[j]=std::min(d[j],d[v]+dist(v,j)/walk);\n            for(int j:express[v])d[j]=std::min(d[j],d[v]+dist(v,j)/train);\n\
    \        }\n        return d[1];\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WalkingSubwayTransfers.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WalkingSubwayTransfers.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <cmath>\n#include <utility>\n\n\
    namespace eez::daily {\nstruct WalkingSubwayTransfers {\n    using Point=std::pair<int,int>;\n\
    \    static long double time(Point start,Point goal,const std::vector<std::vector<Point>>&\
    \ lines,\n                            long double walk,long double train){\n \
    \       using transport_detail::check;\n        check(walk>0 && train>0 && std::isfinite(walk)\
    \ && std::isfinite(train));\n        std::vector<Point> p{start,goal};std::vector<std::vector<int>>\
    \ express(2);\n        for(const auto& line:lines){int previous=-1;for(auto x:line){\n\
    \            int v=transport_detail::size(p.size());p.push_back(x);express.emplace_back();\n\
    \            if(previous>=0){express[v].push_back(previous);express[previous].push_back(v);}previous=v;\n\
    \        }}\n        int n=transport_detail::size(p.size());\n        using F=long\
    \ double;std::vector<F> d(n,std::numeric_limits<F>::infinity());d[0]=0;\n    \
    \    std::vector<bool> done(n);\n        auto dist=[&](int u,int v){return std::hypot(static_cast<F>(p[u].first)-p[v].first,static_cast<F>(p[u].second)-p[v].second);};\n\
    \        for(int step=0;step<n;++step){\n            int v=-1;for(int j=0;j<n;++j)if(!done[j]&&(v<0||d[j]<d[v]))v=j;\n\
    \            if(v==1)break;\n            done[v]=true;\n            for(int j=0;j<n;++j)\
    \ if(!done[j])d[j]=std::min(d[j],d[v]+dist(v,j)/walk);\n            for(int j:express[v])d[j]=std::min(d[j],d[v]+dist(v,j)/train);\n\
    \        }\n        return d[1];\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/WalkingSubwayTransfers.hpp
  requiredBy:
  - tests/sequence_transport/batch2_40.cpp
  - tests/sequence_transport/official2_40.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WalkingSubwayTransfers.hpp
layout: document
title: "\u6B69\u884C\u3068\u9AD8\u901F\u306A\u5730\u4E0B\u9244\u3092\u4E57\u308A\u5408\
  \u308F\u305B\u305F\u6700\u5C11\u65C5\u884C\u6642\u9593"
---

## 問題

平面の出発点・目的地と、走行速度の異なる地下鉄の停車点列が与えられる。任意の二点間を歩けるとき、乗り換えを含む最短旅行時間を求める。

## API

`time(start, goal, lines, walk, train)`。点は整数座標、各速度は座標単位/時間単位の正の有限値。線ごとに隣り合う駅だけ `train`、歩行は全点間で `walk`。乗車・乗換時間なし。

## 計算量

駅の延べ数 $S$ として時間 $O((S+2)^2)$、空間 $O(S+1)$。

## なぜ正しいか

座標間を徒歩で直行でき、地下鉄に乗降できるのは停車点だけである。始終点と停車点を頂点とし、全徒歩辺をその場で評価するダイクストラ法で、乗り換え回数を制限せず最速時間を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WalkingSubwayTransfers.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using T=WalkingSubwayTransfers;
    assert(T::time({0,0},{12,0},{{{1,0},{11,0}}},1,2)==7);
}
~~~
{% endraw %}
