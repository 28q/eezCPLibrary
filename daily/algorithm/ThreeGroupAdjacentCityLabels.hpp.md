---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_12.cpp
    title: tests/sequence_transport/batch2_12.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_12.cpp
    title: tests/sequence_transport/official2_12.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeGroupAdjacentCityLabels.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeGroupAdjacentCityLabels.hpp
  bundledCode: "#line 2 \"daily/algorithm/ThreeGroupAdjacentCityLabels.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeGroupAdjacentCityLabels.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ThreeGroupAdjacentCityLabels.hpp\"\
    \n#include <array>\n#include <optional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::vector<int>> three_group_adjacent_city_labels(int\
    \ n,const std::vector<std::pair<int,int>>&roads,std::array<int,3>counts){\n  \
    \  using namespace transport_detail;check(n>=0&&counts[0]>=0&&counts[1]>=0&&counts[2]>=0&&std::int64_t(counts[0])+counts[1]+counts[2]==n);\n\
    \    std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    std::vector<int>side(n,-1);std::vector<std::array<std::vector<int>,2>>parts;std::vector<int>small,diff;int\
    \ base=0;\n    for(int s=0;s<n;++s)if(side[s]<0){std::array<std::vector<int>,2>part;std::vector<int>q{s};side[s]=0;\n\
    \        for(std::size_t i=0;i<q.size();++i){int u=q[i];part[side[u]].push_back(u);for(int\
    \ v:g[u]){if(side[v]<0){side[v]=1-side[u];q.push_back(v);}\n                else\
    \ if(side[v]==side[u])return std::nullopt;}}\n        int sm=part[1].size()<part[0].size();int\
    \ d=size(part[1-sm].size())-size(part[sm].size());base+=size(part[sm].size());\n\
    \        small.push_back(sm);diff.push_back(d);parts.push_back(std::move(part));}\n\
    \    int target=counts[1]-base;if(target<0)return std::nullopt;\n    std::vector<int>take(std::size_t(target)+1,-1);take[0]=-2;for(int\
    \ i=0;i<size(parts.size());++i)if(diff[i]>0){\n        for(int v=target;v>=diff[i];--v)if(take[v]==-1&&take[v-diff[i]]!=-1)take[v]=i;}\n\
    \    if(take[target]==-1)return std::nullopt;\n    while(target){int i=take[target];small[i]^=1;target-=diff[i];}\n\
    \    std::vector<int>labels(n,3);int ones=counts[0];for(std::size_t i=0;i<parts.size();++i){for(int\
    \ u:parts[i][small[i]])labels[u]=2;\n        for(int u:parts[i][1-small[i]])if(ones){labels[u]=1;--ones;}}\n\
    \    return labels;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeGroupAdjacentCityLabels.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeGroupAdjacentCityLabels.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <optional>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::vector<int>>\
    \ three_group_adjacent_city_labels(int n,const std::vector<std::pair<int,int>>&roads,std::array<int,3>counts){\n\
    \    using namespace transport_detail;check(n>=0&&counts[0]>=0&&counts[1]>=0&&counts[2]>=0&&std::int64_t(counts[0])+counts[1]+counts[2]==n);\n\
    \    std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}\n\
    \    std::vector<int>side(n,-1);std::vector<std::array<std::vector<int>,2>>parts;std::vector<int>small,diff;int\
    \ base=0;\n    for(int s=0;s<n;++s)if(side[s]<0){std::array<std::vector<int>,2>part;std::vector<int>q{s};side[s]=0;\n\
    \        for(std::size_t i=0;i<q.size();++i){int u=q[i];part[side[u]].push_back(u);for(int\
    \ v:g[u]){if(side[v]<0){side[v]=1-side[u];q.push_back(v);}\n                else\
    \ if(side[v]==side[u])return std::nullopt;}}\n        int sm=part[1].size()<part[0].size();int\
    \ d=size(part[1-sm].size())-size(part[sm].size());base+=size(part[sm].size());\n\
    \        small.push_back(sm);diff.push_back(d);parts.push_back(std::move(part));}\n\
    \    int target=counts[1]-base;if(target<0)return std::nullopt;\n    std::vector<int>take(std::size_t(target)+1,-1);take[0]=-2;for(int\
    \ i=0;i<size(parts.size());++i)if(diff[i]>0){\n        for(int v=target;v>=diff[i];--v)if(take[v]==-1&&take[v-diff[i]]!=-1)take[v]=i;}\n\
    \    if(take[target]==-1)return std::nullopt;\n    while(target){int i=take[target];small[i]^=1;target-=diff[i];}\n\
    \    std::vector<int>labels(n,3);int ones=counts[0];for(std::size_t i=0;i<parts.size();++i){for(int\
    \ u:parts[i][small[i]])labels[u]=2;\n        for(int u:parts[i][1-small[i]])if(ones){labels[u]=1;--ones;}}\n\
    \    return labels;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ThreeGroupAdjacentCityLabels.hpp
  requiredBy:
  - tests/sequence_transport/batch2_12.cpp
  - tests/sequence_transport/official2_12.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ThreeGroupAdjacentCityLabels.hpp
layout: document
title: "\u96A3\u63A5\u9802\u70B9\u306E\u8272\u5DEE\u304C1\u3068\u306A\u308B\u4E09\u6574\
  \u6570\u30E9\u30D9\u30EB\u306E\u6307\u5B9A\u500B\u6570\u5F69\u8272"
---

## 問題

無向グラフの頂点へ1,2,3を指定個数だけ配り、すべての道路で端点のラベル差がちょうど1になる塗り分けを返す。

## API

`three_group_adjacent_city_labels(n, roads, counts)`。`counts` は 1,2,3 の個数で合計 $N$。実現不可能は `nullopt`。孤立頂点を含むグラフに対応。

## 計算量

連結成分数を $C$、ラベル 2 の指定個数を $K$ として時間 $O(N+M+CK)$、空間 $O(N+M)$。

## なぜ正しいか

隣接する二都市では片方だけが 2 になるから、各成分は二部グラフで、その片側すべてが 2 である。各成分の小さい側を基準にし、大きい側へ切り替えた時の増分で個数をちょうど合わせる 0/1 部分和を解く。各和へ初めて到達した成分を記録すれば全段の表なしで復元できる。残る頂点は互いに隣接しないので 1 と 3 を指定数ずつ割り当てられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ThreeGroupAdjacentCityLabels.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=three_group_adjacent_city_labels(3,{{0,1},{1,2}},{1,1,1});
    assert(r && (*r)[1]==2 && (*r)[0]+(*r)[2]==4);
}
~~~
{% endraw %}
