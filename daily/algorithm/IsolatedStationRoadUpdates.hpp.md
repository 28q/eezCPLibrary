---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_19.cpp
    title: tests/sequence_transport/batch2_19.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_19.cpp
    title: tests/sequence_transport/official2_19.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/IsolatedStationRoadUpdates.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IsolatedStationRoadUpdates.hpp
  bundledCode: "#line 2 \"daily/algorithm/IsolatedStationRoadUpdates.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/IsolatedStationRoadUpdates.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/IsolatedStationRoadUpdates.hpp\"\
    \n#include <set>\n\nnamespace eez::daily {\nclass IsolatedStationRoadUpdates{\n\
    \    std::vector<std::set<int>> adj_;int count_;\n    void check_station(int v)const{transport_detail::check(v>=0\
    \ && std::size_t(v)<adj_.size());}\npublic:\n    explicit IsolatedStationRoadUpdates(int\
    \ n):count_(n){transport_detail::check(n>=0);adj_.resize(n);}\n    int isolated()const{return\
    \ count_;}\n    int add(int a,int b){check_station(a);check_station(b);transport_detail::check(a!=b);if(adj_[a].contains(b))return\
    \ count_;\n        count_-=int(adj_[a].empty())+int(adj_[b].empty());adj_[a].insert(b);adj_[b].insert(a);return\
    \ count_;}\n    int isolate(int a){check_station(a);if(!adj_[a].empty())++count_;\n\
    \        for(int v:adj_[a]){adj_[v].erase(a);if(adj_[v].empty())++count_;}adj_[a].clear();return\
    \ count_;}\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IsolatedStationRoadUpdates.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/IsolatedStationRoadUpdates.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <set>\n\nnamespace eez::daily\
    \ {\nclass IsolatedStationRoadUpdates{\n    std::vector<std::set<int>> adj_;int\
    \ count_;\n    void check_station(int v)const{transport_detail::check(v>=0 &&\
    \ std::size_t(v)<adj_.size());}\npublic:\n    explicit IsolatedStationRoadUpdates(int\
    \ n):count_(n){transport_detail::check(n>=0);adj_.resize(n);}\n    int isolated()const{return\
    \ count_;}\n    int add(int a,int b){check_station(a);check_station(b);transport_detail::check(a!=b);if(adj_[a].contains(b))return\
    \ count_;\n        count_-=int(adj_[a].empty())+int(adj_[b].empty());adj_[a].insert(b);adj_[b].insert(a);return\
    \ count_;}\n    int isolate(int a){check_station(a);if(!adj_[a].empty())++count_;\n\
    \        for(int v:adj_[a]){adj_[v].erase(a);if(adj_[v].empty())++count_;}adj_[a].clear();return\
    \ count_;}\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/IsolatedStationRoadUpdates.hpp
  requiredBy:
  - tests/sequence_transport/batch2_19.cpp
  - tests/sequence_transport/official2_19.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/IsolatedStationRoadUpdates.hpp
layout: document
title: "\u8FBA\u8FFD\u52A0\u30FB\u6307\u5B9A\u9802\u70B9\u306E\u5168\u63A5\u7D9A\u8FBA\
  \u524A\u9664\u5F8C\u306E\u5B64\u7ACB\u9802\u70B9\u6570"
---

## 問題

道路を一本加える操作と、一駅に接続する全道路を撤去する操作の各直後について孤立駅数を求める。

## API

`IsolatedStationRoadUpdates(n)` は空の無向グラフ。`add(u,v)` と `isolate(v)` は更新後の孤立数、`isolated()` は現在数を返す。既設辺の再追加は何もしない。

## 計算量

追加 $O(\log N)$、撤去 $O((d+1)\log N)$。撤去する道路は一度の追加につき一度しか消えず、$Q$ 操作で合計 $O(N+Q\log N)$。空間 $O(N+M)$。

## なぜ正しいか

孤立かどうかが変わるのは次数が 0 と 1 の間で変わったときだけ。対向する駅の隣接集合から道路を取り除いて、その直後に空になった駅と撤去した駅の分を数え直す。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/IsolatedStationRoadUpdates.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    IsolatedStationRoadUpdates g(3);
    assert(g.add(0,1)==1 && g.add(1,2)==0 && g.isolate(1)==3);
}
~~~
{% endraw %}
