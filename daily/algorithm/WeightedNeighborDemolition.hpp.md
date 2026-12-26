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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedNeighborDemolition.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedNeighborDemolition.hpp
  bundledCode: "#line 2 \"daily/algorithm/WeightedNeighborDemolition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedNeighborDemolition.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/WeightedNeighborDemolition.hpp\"\
    \n#include <functional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct NeighborDemolitionResult{std::uint64_t peak;std::vector<int>order;};\n\
    inline NeighborDemolitionResult weighted_neighbor_demolition(const std::vector<std::uint32_t>&weight,const\
    \ std::vector<std::pair<int,int>>&edges){\n    using namespace transport_detail;int\
    \ n=size(weight.size());size(edges.size());std::vector<std::vector<int>>g(n);std::vector<U>d(n);\n\
    \    for(auto[a,b]:edges){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);d[a]+=weight[b];d[b]+=weight[a];}\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;for(int\
    \ v=0;v<n;++v)q.emplace(d[v],v);\n    std::vector<bool>removed(n);NeighborDemolitionResult\
    \ r{0,{}};while(!q.empty()){auto[x,v]=q.top();q.pop();if(removed[v]||d[v]!=x)continue;\n\
    \        removed[v]=true;r.peak=std::max(r.peak,x);r.order.push_back(v);for(int\
    \ w:g[v])if(!removed[w]){d[w]-=weight[v];q.emplace(d[w],w);}}\n    return r;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedNeighborDemolition.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedNeighborDemolition.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <functional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct NeighborDemolitionResult{std::uint64_t\
    \ peak;std::vector<int>order;};\ninline NeighborDemolitionResult weighted_neighbor_demolition(const\
    \ std::vector<std::uint32_t>&weight,const std::vector<std::pair<int,int>>&edges){\n\
    \    using namespace transport_detail;int n=size(weight.size());size(edges.size());std::vector<std::vector<int>>g(n);std::vector<U>d(n);\n\
    \    for(auto[a,b]:edges){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);d[a]+=weight[b];d[b]+=weight[a];}\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;for(int\
    \ v=0;v<n;++v)q.emplace(d[v],v);\n    std::vector<bool>removed(n);NeighborDemolitionResult\
    \ r{0,{}};while(!q.empty()){auto[x,v]=q.top();q.pop();if(removed[v]||d[v]!=x)continue;\n\
    \        removed[v]=true;r.peak=std::max(r.peak,x);r.order.push_back(v);for(int\
    \ w:g[v])if(!removed[w]){d[w]-=weight[v];q.emplace(d[w],w);}}\n    return r;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/WeightedNeighborDemolition.hpp
  requiredBy:
  - tests/sequence_transport/batch2_10.cpp
  - tests/sequence_transport/official2_10.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/WeightedNeighborDemolition.hpp
layout: document
title: "\u6B8B\u3063\u3066\u3044\u308B\u96A3\u63A5\u9802\u70B9\u306E\u91CD\u307F\u548C\
  \u306E\u6700\u5927\u5024\u3092\u6700\u5C0F\u306B\u3057\u3066\u5168\u9802\u70B9\u3092\
  \u64A4\u53BB\u3059\u308B"
---

## 問題

各頂点を一度ずつ消す。消す瞬間に残る隣の重み和の、全手順における最大値が最小の順を求める。

## API

`weighted_neighbor_demolition(weight, edges)`。非負の `uint32_t` 頂点重み、自己ループなし。多重辺は本数分の費用とする。`{peak,order}` は 0 始まりの頂点順。空の最大料金は 0。

## 計算量

$N$ 頂点、$M$ 辺に対し時間 $O((N+M)\log(N+M))$、空間 $O(N+M)$。

## なぜ正しいか

残った頂点の中で、今消す費用が最小のものを選ぶ。どの順序でも最初の一手はこの金額以上であり、この頂点を早く消しても以降の費用は増えない。後の任意の最適順序からこの一手を先頭に移せば最大値を悪化させないので、貪欲の反復は最適である。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/WeightedNeighborDemolition.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto r=weighted_neighbor_demolition({3,1,4},{{0,1},{1,2}});
    assert(r.peak==1 && r.order.size()==3);
}
~~~
{% endraw %}
