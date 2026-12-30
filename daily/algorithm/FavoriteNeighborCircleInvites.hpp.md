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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FavoriteNeighborCircleInvites.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FavoriteNeighborCircleInvites.hpp
  bundledCode: "#line 2 \"daily/algorithm/FavoriteNeighborCircleInvites.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/FavoriteNeighborCircleInvites.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FavoriteNeighborCircleInvites.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<int> favorite_neighbor_circle_invites(const\
    \ std::vector<int>& f){\n    using namespace transport_detail;int n=size(f.size());std::vector<int>\
    \ deg(n),prev(n,-1),depth(n,1),q;\n    for(int i=0;i<n;++i){check(f[i]>=0 && f[i]<n\
    \ && f[i]!=i);++deg[f[i]];}\n    for(int i=0;i<n;++i)if(!deg[i])q.push_back(i);\n\
    \    for(std::size_t j=0;j<q.size();++j){int u=q[j],v=f[u];if(depth[v]<depth[u]+1){depth[v]=depth[u]+1;prev[v]=u;}if(--deg[v]==0)q.push_back(v);}\n\
    \    std::vector<int> pairs,large;\n    for(int r=0;r<n;++r)if(deg[r]){std::vector<int>\
    \ cycle;int v=r;\n        do{cycle.push_back(v);deg[v]=0;v=f[v];}while(v!=r);\n\
    \        if(cycle.size()==2){std::vector<int> left;for(int u=cycle[0];u>=0;u=prev[u])left.push_back(u);\n\
    \            pairs.insert(pairs.end(),left.rbegin(),left.rend());for(int u=cycle[1];u>=0;u=prev[u])pairs.push_back(u);\n\
    \        }else if(cycle.size()>large.size())large=std::move(cycle);\n    }\n \
    \   return pairs.size()>large.size()?pairs:large;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FavoriteNeighborCircleInvites.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FavoriteNeighborCircleInvites.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::vector<int>\
    \ favorite_neighbor_circle_invites(const std::vector<int>& f){\n    using namespace\
    \ transport_detail;int n=size(f.size());std::vector<int> deg(n),prev(n,-1),depth(n,1),q;\n\
    \    for(int i=0;i<n;++i){check(f[i]>=0 && f[i]<n && f[i]!=i);++deg[f[i]];}\n\
    \    for(int i=0;i<n;++i)if(!deg[i])q.push_back(i);\n    for(std::size_t j=0;j<q.size();++j){int\
    \ u=q[j],v=f[u];if(depth[v]<depth[u]+1){depth[v]=depth[u]+1;prev[v]=u;}if(--deg[v]==0)q.push_back(v);}\n\
    \    std::vector<int> pairs,large;\n    for(int r=0;r<n;++r)if(deg[r]){std::vector<int>\
    \ cycle;int v=r;\n        do{cycle.push_back(v);deg[v]=0;v=f[v];}while(v!=r);\n\
    \        if(cycle.size()==2){std::vector<int> left;for(int u=cycle[0];u>=0;u=prev[u])left.push_back(u);\n\
    \            pairs.insert(pairs.end(),left.rbegin(),left.rend());for(int u=cycle[1];u>=0;u=prev[u])pairs.push_back(u);\n\
    \        }else if(cycle.size()>large.size())large=std::move(cycle);\n    }\n \
    \   return pairs.size()>large.size()?pairs:large;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FavoriteNeighborCircleInvites.hpp
  requiredBy:
  - tests/sequence_transport/official2_17.cpp
  - tests/sequence_transport/batch2_17.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FavoriteNeighborCircleInvites.hpp
layout: document
title: "\u6A5F\u80FD\u30B0\u30E9\u30D5\u306E\u5F8C\u7D99\u9802\u70B9\u304C\u5186\u5468\
  \u96A3\u63A5\u3059\u308B\u6700\u5927\u9802\u70B9\u96C6\u5408"
---

## 問題

各人が他の一人を指名する。招待された全員が指名相手の隣に座れる一つの円卓の最大人数を求める。

## API

`favorite_neighbor_circle_invites(favorite)`。番号は 0 始まりで自己指名不可。空入力は空列。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

指名を辿ると各成分は一つの閉路に入る。長さ 3 以上の閉路では両隣が使い切られるのでそれだけを招く。相互指名の二人には両端に最長の入枝鎖を 1 本ずつ足せ、この形の組を全て一列につないで円を閉じられる。両形の人数を比較する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FavoriteNeighborCircleInvites.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto p=favorite_neighbor_circle_invites({2,2,1,2});
    assert(p.size()==3);
}
~~~
{% endraw %}
