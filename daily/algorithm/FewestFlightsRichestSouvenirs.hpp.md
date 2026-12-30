---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_17.cpp
    title: tests/sequence_transport/batch2_17.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_17.cpp
    title: tests/sequence_transport/official2_17.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FewestFlightsRichestSouvenirs.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FewestFlightsRichestSouvenirs.hpp
  bundledCode: "#line 2 \"daily/algorithm/FewestFlightsRichestSouvenirs.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/FewestFlightsRichestSouvenirs.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FewestFlightsRichestSouvenirs.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct ShortestSouvenirTrip{int\
    \ flights;std::uint64_t value;};\nclass FewestFlightsRichestSouvenirs{\n    int\
    \ n_;std::vector<std::vector<ShortestSouvenirTrip>> table_;\npublic:\n    FewestFlightsRichestSouvenirs(const\
    \ std::vector<std::uint64_t>& value,const std::vector<std::pair<int,int>>& flights):n_(transport_detail::size(value.size())),table_(n_,std::vector<ShortestSouvenirTrip>(n_,{-1,0})){\n\
    \        std::vector<std::vector<int>> g(n_);for(auto[u,v]:flights){transport_detail::check(u>=0\
    \ && u<n_ && v>=0 && v<n_);g[u].push_back(v);}\n        for(int s=0;s<n_;++s){auto&\
    \ row=table_[s];std::vector<int> q{s};row[s]={0,value[s]};\n            for(std::size_t\
    \ i=0;i<q.size();++i){int u=q[i];for(int v:g[u]){\n                int d=row[u].flights+1;if(row[v].flights>=0\
    \ && row[v].flights!=d)continue;\n                auto score=transport_detail::add(row[u].value,value[v]);\n\
    \                if(row[v].flights<0){row[v]={d,score};q.push_back(v);}else if(row[v].flights==d)row[v].value=std::max(row[v].value,score);\n\
    \            }}\n        }\n    }\n    std::optional<ShortestSouvenirTrip> query(int\
    \ from,int to)const{\n        transport_detail::check(from>=0 && from<n_ && to>=0\
    \ && to<n_);auto s=table_[from][to];if(s.flights<0)return std::nullopt;return\
    \ s;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FewestFlightsRichestSouvenirs.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FewestFlightsRichestSouvenirs.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct ShortestSouvenirTrip{int flights;std::uint64_t\
    \ value;};\nclass FewestFlightsRichestSouvenirs{\n    int n_;std::vector<std::vector<ShortestSouvenirTrip>>\
    \ table_;\npublic:\n    FewestFlightsRichestSouvenirs(const std::vector<std::uint64_t>&\
    \ value,const std::vector<std::pair<int,int>>& flights):n_(transport_detail::size(value.size())),table_(n_,std::vector<ShortestSouvenirTrip>(n_,{-1,0})){\n\
    \        std::vector<std::vector<int>> g(n_);for(auto[u,v]:flights){transport_detail::check(u>=0\
    \ && u<n_ && v>=0 && v<n_);g[u].push_back(v);}\n        for(int s=0;s<n_;++s){auto&\
    \ row=table_[s];std::vector<int> q{s};row[s]={0,value[s]};\n            for(std::size_t\
    \ i=0;i<q.size();++i){int u=q[i];for(int v:g[u]){\n                int d=row[u].flights+1;if(row[v].flights>=0\
    \ && row[v].flights!=d)continue;\n                auto score=transport_detail::add(row[u].value,value[v]);\n\
    \                if(row[v].flights<0){row[v]={d,score};q.push_back(v);}else if(row[v].flights==d)row[v].value=std::max(row[v].value,score);\n\
    \            }}\n        }\n    }\n    std::optional<ShortestSouvenirTrip> query(int\
    \ from,int to)const{\n        transport_detail::check(from>=0 && from<n_ && to>=0\
    \ && to<n_);auto s=table_[from][to];if(s.flights<0)return std::nullopt;return\
    \ s;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FewestFlightsRichestSouvenirs.hpp
  requiredBy:
  - tests/sequence_transport/official2_17.cpp
  - tests/sequence_transport/batch2_17.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FewestFlightsRichestSouvenirs.hpp
layout: document
title: "\u6700\u77ED\u8FBA\u6570\u306E\u4E2D\u3067\u9802\u70B9\u91CD\u307F\u548C\u304C\
  \u6700\u5927\u306E\u5168\u9802\u70B9\u5BFE\u7D4C\u8DEF"
---

## 問題

有向の直行便と都市の価値に対し、任意の二都市間の最少搭乗回数と、その回数内で得られる最大価値を求める。

## API

`FewestFlightsRichestSouvenirs index(value, flights)` を構築し `index.query(from,to)`。価値は非負の `uint64_t` で両端を含む。最短路上の価値和が型に収まらない場合は例外。始終点が同じならその都市だけ。

## 計算量

前処理時間 $O(N(N+M))$、空間 $O(N^2+M)$。問合せ $O(1)$。

## なぜ正しいか

最少搭乗経路は BFS 層が毎回 1 ずつ増えるので、価値を加えても同じ都市の二重取得はない。前の全層を確定した時点で次層に到達する経路の最大価値を記録する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FewestFlightsRichestSouvenirs.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    FewestFlightsRichestSouvenirs a({4,9,2,5},{{0,1},{0,2},{1,3},{2,3}});
    auto z=a.query(0,3);assert(z && z->flights==2 && z->value==18);
}
~~~
{% endraw %}
