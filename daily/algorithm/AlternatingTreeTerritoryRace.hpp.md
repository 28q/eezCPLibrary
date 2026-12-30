---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_14.cpp
    title: tests/sequence_transport/batch2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_14.cpp
    title: tests/sequence_transport/official2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreeTerritoryRace.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTreeTerritoryRace.hpp
  bundledCode: "#line 2 \"daily/algorithm/AlternatingTreeTerritoryRace.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreeTerritoryRace.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/AlternatingTreeTerritoryRace.hpp\"\
    \n\nnamespace eez::daily {\nstruct AlternatingTreeTerritories{int first_size,second_size;bool\
    \ first_wins()const{return first_size>second_size;}};\ninline AlternatingTreeTerritories\
    \ alternating_tree_territory_race(const std::vector<int>& p,int first,int second){\n\
    \    using namespace transport_detail;\n    Tree t(p);check(0<=first && first<t.n\
    \ && 0<=second && second<t.n && first!=second);\n    auto dist=[&](int src){\n\
    \        std::vector<int> q{src},d(t.n,-1);d[src]=0;\n        for(std::size_t\
    \ i=0;i<q.size();++i){int v=q[i];\n            auto push=[&](int u){if(u!=-1 &&\
    \ d[u]<0){d[u]=d[v]+1;q.push_back(u);}};\n            push(p[v]);for(int u:t.child[v])push(u);\n\
    \        }\n        return d;\n    };\n    auto d=dist(first),e=dist(second);int\
    \ a=0;\n    for(int v=0;v<t.n;++v)a+=(d[v]<=e[v]);\n    return {a,t.n-a};\n}\n\
    } // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingTreeTerritoryRace.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingTreeTerritoryRace.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct AlternatingTreeTerritories{int\
    \ first_size,second_size;bool first_wins()const{return first_size>second_size;}};\n\
    inline AlternatingTreeTerritories alternating_tree_territory_race(const std::vector<int>&\
    \ p,int first,int second){\n    using namespace transport_detail;\n    Tree t(p);check(0<=first\
    \ && first<t.n && 0<=second && second<t.n && first!=second);\n    auto dist=[&](int\
    \ src){\n        std::vector<int> q{src},d(t.n,-1);d[src]=0;\n        for(std::size_t\
    \ i=0;i<q.size();++i){int v=q[i];\n            auto push=[&](int u){if(u!=-1 &&\
    \ d[u]<0){d[u]=d[v]+1;q.push_back(u);}};\n            push(p[v]);for(int u:t.child[v])push(u);\n\
    \        }\n        return d;\n    };\n    auto d=dist(first),e=dist(second);int\
    \ a=0;\n    for(int v=0;v<t.n;++v)a+=(d[v]<=e[v]);\n    return {a,t.n-a};\n}\n\
    } // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/AlternatingTreeTerritoryRace.hpp
  requiredBy:
  - tests/sequence_transport/official2_14.cpp
  - tests/sequence_transport/batch2_14.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/AlternatingTreeTerritoryRace.hpp
layout: document
title: "\u6728\u4E0A\u3067\u96A3\u63A5\u672A\u9078\u629E\u70B9\u3092\u4EA4\u4E92\u306B\
  \u53D6\u308B\u4E8C\u8005\u306E\u5360\u6709\u6570\u3068\u52DD\u6557"
---

## 問題

木の異なる二地点から交互に、自分の領地に隣接する未占領地を 1 頂点取る。手がなくなると負けるとき先手の必勝可否を求める。

## API

`alternating_tree_territory_race(parent, first, second)` は `{first_size, second_size}`。異なる初期頂点を指定し、`first_wins()` が勝敗を返す。同数なら先手の手が先に尽きる。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

両者を結ぶ唯一の道を先に伸ばす戦略では、先手は中点まで（等距離なら先手）、後手はその次まで確保できる。境界の辺を超えて奪うには相手の確保済み頂点を通る必要がある。他の枝は連結な自分側だけから回収できるので、相手が逸れてもこの領地数を保証できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/AlternatingTreeTerritoryRace.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto s=alternating_tree_territory_race({-1,0,1},0,2);
    assert(s.first_size==2 && s.first_wins());
}
~~~
{% endraw %}
