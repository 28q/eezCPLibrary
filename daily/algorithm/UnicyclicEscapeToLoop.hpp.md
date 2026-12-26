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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnicyclicEscapeToLoop.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnicyclicEscapeToLoop.hpp
  bundledCode: "#line 2 \"daily/algorithm/UnicyclicEscapeToLoop.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UnicyclicEscapeToLoop.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/UnicyclicEscapeToLoop.hpp\"\
    \n#include <queue>\n#include <utility>\n\nnamespace eez::daily {\ninline bool\
    \ unicyclic_escape_to_loop(int n,std::vector<std::pair<int,int>>road,int pursuer,int\
    \ runner){\n    using namespace transport_detail;check(n>=3&&size(road.size())==n&&pursuer>=0&&pursuer<n&&runner>=0&&runner<n);\n\
    \    for(auto&[a,b]:road){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);if(a>b)std::swap(a,b);}\n\
    \    std::sort(road.begin(),road.end());check(std::adjacent_find(road.begin(),road.end())==road.end());std::vector<std::vector<int>>g(n);std::vector<int>deg(n);\n\
    \    for(auto[a,b]:road){g[a].push_back(b);g[b].push_back(a);++deg[a];++deg[b];}\n\
    \    auto distances=[&](int s){std::vector<int>d(n,-1),q{s};d[s]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int w:g[q[i]])if(d[w]<0){d[w]=d[q[i]]+1;q.push_back(w);}return\
    \ d;};\n    auto dr=distances(runner),dp=distances(pursuer);for(int d:dr)check(d>=0);\n\
    \    std::queue<int>leaves;for(int i=0;i<n;++i)if(deg[i]==1)leaves.push(i);\n\
    \    while(!leaves.empty()){int v=leaves.front();leaves.pop();deg[v]=0;for(int\
    \ w:g[v])if(deg[w]>0&&--deg[w]==1)leaves.push(w);}\n    int gate=-1;for(int i=0;i<n;++i)if(deg[i]>0&&(gate<0||dr[i]<dr[gate]))gate=i;\n\
    \    return dr[gate]<dp[gate];\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnicyclicEscapeToLoop.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnicyclicEscapeToLoop.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <utility>\n\n\
    namespace eez::daily {\ninline bool unicyclic_escape_to_loop(int n,std::vector<std::pair<int,int>>road,int\
    \ pursuer,int runner){\n    using namespace transport_detail;check(n>=3&&size(road.size())==n&&pursuer>=0&&pursuer<n&&runner>=0&&runner<n);\n\
    \    for(auto&[a,b]:road){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);if(a>b)std::swap(a,b);}\n\
    \    std::sort(road.begin(),road.end());check(std::adjacent_find(road.begin(),road.end())==road.end());std::vector<std::vector<int>>g(n);std::vector<int>deg(n);\n\
    \    for(auto[a,b]:road){g[a].push_back(b);g[b].push_back(a);++deg[a];++deg[b];}\n\
    \    auto distances=[&](int s){std::vector<int>d(n,-1),q{s};d[s]=0;for(std::size_t\
    \ i=0;i<q.size();++i)for(int w:g[q[i]])if(d[w]<0){d[w]=d[q[i]]+1;q.push_back(w);}return\
    \ d;};\n    auto dr=distances(runner),dp=distances(pursuer);for(int d:dr)check(d>=0);\n\
    \    std::queue<int>leaves;for(int i=0;i<n;++i)if(deg[i]==1)leaves.push(i);\n\
    \    while(!leaves.empty()){int v=leaves.front();leaves.pop();deg[v]=0;for(int\
    \ w:g[v])if(deg[w]>0&&--deg[w]==1)leaves.push(w);}\n    int gate=-1;for(int i=0;i<n;++i)if(deg[i]>0&&(gate<0||dr[i]<dr[gate]))gate=i;\n\
    \    return dr[gate]<dp[gate];\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/UnicyclicEscapeToLoop.hpp
  requiredBy:
  - tests/sequence_transport/batch2_12.cpp
  - tests/sequence_transport/official2_12.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnicyclicEscapeToLoop.hpp
layout: document
title: "\u4E00\u672C\u9053\u3092\u7D4C\u3066\u30EB\u30FC\u30D7\u3078\u9003\u3052\u8FBC\
  \u3081\u308B\u304B\u3092\u4E00\u9589\u8DEF\u30B0\u30E9\u30D5\u3067\u5224\u5B9A\u3059\
  \u308B"
---

## 問題

連結な単純一閉路グラフで同時に隣接移動または待機できる追跡者・逃走者について、逃走者が捕まらず動き続けられるかを判定する。

## API

`unicyclic_escape_to_loop(n, roads, pursuer, runner)`。連結・単純無向・ちょうど一閉路。各ターン、両者は隣に動くか待機し、逃走側は相手の手を知って選ぶ。同じ頂点で合流、または同じ辺ですれ違うと捕まる。

## 計算量

$N$ 頂点・$N$ 辺で時間 $O(N\log N)$（単純グラフの検査を含む）、空間 $O(N)$。

## なぜ正しいか

葉を剥がして残る唯一の閉路を取り出す。逃走者の枝からその閉路へ入る頂点は一つ。そこへ追跡者より早く着けば、以後は長さ 3 以上の閉路上で相手の一手を見て、待機または安全な隣接移動を続けられる。逆に追跡者が先着または同着できるなら、その入口を押さえて木の枝の側へ追い込める。一本道を横切って逃げることもできない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UnicyclicEscapeToLoop.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(unicyclic_escape_to_loop(4,{{0,1},{1,2},{2,0},{2,3}},3,0));
}
~~~
{% endraw %}
