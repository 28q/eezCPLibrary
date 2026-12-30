---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTreeHops.hpp
    title: daily/algorithm/detail/TransportTreeHops.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_22.cpp
    title: tests/sequence_transport/batch2_22.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_22.cpp
    title: tests/sequence_transport/official2_22.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeTerminalLongestRoadUnion.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeTerminalLongestRoadUnion.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeTerminalLongestRoadUnion.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeTerminalLongestRoadUnion.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportTreeHops.hpp\"\
    \n\nnamespace eez::daily::transport_detail {\nstruct TreeHops {std::vector<int>\
    \ distance,order;};\ninline TreeHops tree_hops(const Tree& t,const std::vector<int>&\
    \ parent,int start) {\n    check(start>=0 && start<t.n);\n    TreeHops result{std::vector<int>(t.n,-1),{start}};result.distance[start]=0;\n\
    \    for(std::size_t i=0;i<result.order.size();++i){int v=result.order[i];\n \
    \       auto visit=[&](int u){if(u>=0 && result.distance[u]<0){result.distance[u]=result.distance[v]+1;result.order.push_back(u);}};\n\
    \        visit(parent[v]);for(int u:t.child[v])visit(u);\n    }\n    return result;\n\
    }\n}\n#line 4 \"daily/algorithm/ThreeTerminalLongestRoadUnion.hpp\"\n#include\
    \ <array>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\n\
    inline std::optional<std::pair<int,std::array<int,3>>> three_terminal_longest_road_union(const\
    \ std::vector<int>& p){\n    using namespace transport_detail;Tree t(p);if(t.n<3)return\
    \ std::nullopt;int a=tree_hops(t,p,t.root).order.back();\n    auto da=tree_hops(t,p,a);int\
    \ b=da.order.back();auto db=tree_hops(t,p,b);int c=-1;std::int64_t longest=-1;\n\
    \    for(int v=0;v<t.n;++v)if(v!=a && v!=b){auto union_length=(std::int64_t(da.distance[v])+db.distance[v]+da.distance[b])/2;\n\
    \        if(union_length>longest){longest=union_length;c=v;}}\n    return std::pair{static_cast<int>(longest),std::array<int,3>{a,b,c}};\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeTerminalLongestRoadUnion.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeTerminalLongestRoadUnion.hpp.html\n\
    #include \"detail/TransportTreeHops.hpp\"\n#include <array>\n#include <optional>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::pair<int,std::array<int,3>>>\
    \ three_terminal_longest_road_union(const std::vector<int>& p){\n    using namespace\
    \ transport_detail;Tree t(p);if(t.n<3)return std::nullopt;int a=tree_hops(t,p,t.root).order.back();\n\
    \    auto da=tree_hops(t,p,a);int b=da.order.back();auto db=tree_hops(t,p,b);int\
    \ c=-1;std::int64_t longest=-1;\n    for(int v=0;v<t.n;++v)if(v!=a && v!=b){auto\
    \ union_length=(std::int64_t(da.distance[v])+db.distance[v]+da.distance[b])/2;\n\
    \        if(union_length>longest){longest=union_length;c=v;}}\n    return std::pair{static_cast<int>(longest),std::array<int,3>{a,b,c}};\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTreeHops.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ThreeTerminalLongestRoadUnion.hpp
  requiredBy:
  - tests/sequence_transport/official2_22.cpp
  - tests/sequence_transport/batch2_22.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeTerminalLongestRoadUnion.hpp
layout: document
title: "\u6728\u306E\u4E09\u9802\u70B9\u3092\u7D50\u3076\u6700\u5C0F\u90E8\u5206\u6728\
  \u306E\u8FBA\u9577\u6700\u5927\u5316"
---

## 問題

木から異なる三駅を選ぶ。それらを結ぶ単純路の和集合に含まれる道路本数を最大化し、その三駅を返す。

## API

`three_terminal_longest_road_union(parent)`。駅が 3 未満なら `nullopt`。道路長はすべて 1。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

直径の両端 $a,b$ を固定し、直径路からの距離が最大の第三駅を選ぶ。任意の三駅の骨格は分岐点からの三本の腕である。三腕の分岐点を除く三方向のうち少なくとも一方向には固定した直径が入らない。この腕は、その先端から直径までの距離以下。残る二腕の和は二駅間距離なので直径以下である。三駅が一直線上なら総長は直径以下。直径路と最遠駅の組がこの上界を達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeTerminalLongestRoadUnion.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=three_terminal_longest_road_union({-1,0,0,0});
    assert(q && q->first==3);
}
~~~
{% endraw %}
