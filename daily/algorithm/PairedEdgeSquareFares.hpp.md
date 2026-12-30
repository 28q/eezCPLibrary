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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PairedEdgeSquareFares.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedEdgeSquareFares.hpp
  bundledCode: "#line 2 \"daily/algorithm/PairedEdgeSquareFares.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedEdgeSquareFares.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/PairedEdgeSquareFares.hpp\"\
    \n#include <functional>\n#include <optional>\n#include <queue>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct SquaredPairRoad{int a,b;std::uint8_t weight;};\n\
    inline std::vector<std::optional<std::uint64_t>> paired_edge_square_fares(int\
    \ n,const std::vector<SquaredPairRoad>&roads,int s,std::size_t max_states=8000000){\n\
    \    using namespace transport_detail;check(s>=0&&s<n);std::vector<std::vector<std::pair<int,unsigned>>>g(n);unsigned\
    \ w=0;\n    for(auto e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.weight);g[e.b].emplace_back(e.a,e.weight);w=std::max(w,unsigned(e.weight));}\n\
    \    std::size_t width=w+2;if(std::size_t(n)>max_states/width)throw std::length_error(\"\
    paired fare states\");\n    constexpr U inf=std::numeric_limits<U>::max();using\
    \ P=std::pair<U,std::size_t>;std::vector<U>d(std::size_t(n)*width,inf);\n    std::priority_queue<P,std::vector<P>,std::greater<P>>q;auto\
    \ push=[&](int v,unsigned hold,U x){auto key=std::size_t(v)*width+hold;if(x<d[key]){d[key]=x;q.emplace(x,key);}};\n\
    \    push(s,0,0);while(!q.empty()){auto[x,key]=q.top();q.pop();if(x!=d[key])continue;auto\
    \ v=key/width;auto hold=unsigned(key%width);\n        for(auto[to,c]:g[v]){if(!hold)push(to,c+1,x);else{U\
    \ sum=hold-1+c;push(to,0,x+sum*sum);}}}\n    std::vector<std::optional<U>>a(n);for(int\
    \ v=0;v<n;++v)if(d[std::size_t(v)*width]!=inf)a[v]=d[std::size_t(v)*width];return\
    \ a;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedEdgeSquareFares.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PairedEdgeSquareFares.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <optional>\n\
    #include <queue>\n#include <utility>\n\nnamespace eez::daily {\nstruct SquaredPairRoad{int\
    \ a,b;std::uint8_t weight;};\ninline std::vector<std::optional<std::uint64_t>>\
    \ paired_edge_square_fares(int n,const std::vector<SquaredPairRoad>&roads,int\
    \ s,std::size_t max_states=8000000){\n    using namespace transport_detail;check(s>=0&&s<n);std::vector<std::vector<std::pair<int,unsigned>>>g(n);unsigned\
    \ w=0;\n    for(auto e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.weight);g[e.b].emplace_back(e.a,e.weight);w=std::max(w,unsigned(e.weight));}\n\
    \    std::size_t width=w+2;if(std::size_t(n)>max_states/width)throw std::length_error(\"\
    paired fare states\");\n    constexpr U inf=std::numeric_limits<U>::max();using\
    \ P=std::pair<U,std::size_t>;std::vector<U>d(std::size_t(n)*width,inf);\n    std::priority_queue<P,std::vector<P>,std::greater<P>>q;auto\
    \ push=[&](int v,unsigned hold,U x){auto key=std::size_t(v)*width+hold;if(x<d[key]){d[key]=x;q.emplace(x,key);}};\n\
    \    push(s,0,0);while(!q.empty()){auto[x,key]=q.top();q.pop();if(x!=d[key])continue;auto\
    \ v=key/width;auto hold=unsigned(key%width);\n        for(auto[to,c]:g[v]){if(!hold)push(to,c+1,x);else{U\
    \ sum=hold-1+c;push(to,0,x+sum*sum);}}}\n    std::vector<std::optional<U>>a(n);for(int\
    \ v=0;v<n;++v)if(d[std::size_t(v)*width]!=inf)a[v]=d[std::size_t(v)*width];return\
    \ a;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PairedEdgeSquareFares.hpp
  requiredBy:
  - tests/sequence_transport/batch2_11.cpp
  - tests/sequence_transport/official2_11.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PairedEdgeSquareFares.hpp
layout: document
title: "\u9023\u7D9A\u4E8C\u8FBA\u306E\u91CD\u307F\u548C\u306E\u4E8C\u4E57\u3092\u8CBB\
  \u7528\u3068\u3059\u308B\u5076\u6570\u9577\u6B69\u9053\u6700\u77ED\u8DEF"
---

## 問題

無向グラフで辺を二本ずつ使い、各組の重みの和の二乗を加算する。始点から各地点への条件付き最小費用。

## API

`paired_edge_square_fares(n, roads, s, max_states=8000000)`。`SquaredPairRoad{a,b,weight}` の重みは `uint8_t`。`vector<optional<uint64_t>>` を返し、奇数辺でしか行けない都市は空。始点の空旅程は 0。状態予算超過は `length_error`。

## 計算量

最大辺重みを $W$ として、時間 $O((N+M)(W+2)\log((N+M)(W+2)))$。距離表は $O(N(W+2))$、優先度付きキューを含む空間は $O((N+M)(W+2))$。

## なぜ正しいか

料金を払い切った状態と、一本目だけを歩いて一件の辺重みを保留中の状態を分ける。前者からは費用 0 で保留へ、後者からは重み和の二乗を払って精算済みへ戻る。元の偶数辺の歩道と、精算済みで始まり終わる状態経路が同額で対応するため、非負辺 Dijkstra 法で最少運賃になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PairedEdgeSquareFares.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=paired_edge_square_fares(3,{{0,1,2},{1,2,3}},0);
    assert(!r[1] && r[2]==25);
}
~~~
{% endraw %}
