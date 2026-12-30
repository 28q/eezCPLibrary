---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_02.cpp
    title: tests/sequence_transport/batch2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTravelerPiggyback.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTravelerPiggyback.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoTravelerPiggyback.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTravelerPiggyback.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TwoTravelerPiggyback.hpp\"\
    \n#include <optional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::optional<std::pair<std::uint64_t,int>> two_traveler_piggyback(int\
    \ n,\n      std::span<const std::pair<int,int>> roads,int a,int b,int t,std::uint32_t\
    \ ca,std::uint32_t cb,std::uint32_t joint){\n    using namespace transport_detail;auto\
    \ valid=[&](int v){return v>=0&&v<n;};\n    check(valid(a)&&valid(b)&&valid(t));std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [u,v]:roads){check(valid(u)&&valid(v));g[u].push_back(v);g[v].push_back(u);}\n\
    \    auto bfs=[&](int s){std::vector<int>d(n,-1);std::queue<int>q;d[s]=0;q.push(s);\n\
    \        while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}return\
    \ d;};\n    auto x=bfs(a),y=bfs(b),z=bfs(t);if(x[t]<0||y[t]<0)return {};\n   \
    \ std::pair<U,int> best{U(x[t])*ca+U(y[t])*cb,t};\n    for(int i=0;i<n;++i)if(x[i]>=0){\n\
    \        U apart=U(x[i])*ca+U(y[i])*cb,shared=U(z[i])*joint;\n        if(shared>std::numeric_limits<U>::max()-apart)continue;\n\
    \        best=std::min(best,std::pair{apart+shared,i});\n    }\n    return best;\n\
    }\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTravelerPiggyback.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTravelerPiggyback.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::optional<std::pair<std::uint64_t,int>>\
    \ two_traveler_piggyback(int n,\n      std::span<const std::pair<int,int>> roads,int\
    \ a,int b,int t,std::uint32_t ca,std::uint32_t cb,std::uint32_t joint){\n    using\
    \ namespace transport_detail;auto valid=[&](int v){return v>=0&&v<n;};\n    check(valid(a)&&valid(b)&&valid(t));std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [u,v]:roads){check(valid(u)&&valid(v));g[u].push_back(v);g[v].push_back(u);}\n\
    \    auto bfs=[&](int s){std::vector<int>d(n,-1);std::queue<int>q;d[s]=0;q.push(s);\n\
    \        while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}return\
    \ d;};\n    auto x=bfs(a),y=bfs(b),z=bfs(t);if(x[t]<0||y[t]<0)return {};\n   \
    \ std::pair<U,int> best{U(x[t])*ca+U(y[t])*cb,t};\n    for(int i=0;i<n;++i)if(x[i]>=0){\n\
    \        U apart=U(x[i])*ca+U(y[i])*cb,shared=U(z[i])*joint;\n        if(shared>std::numeric_limits<U>::max()-apart)continue;\n\
    \        best=std::min(best,std::pair{apart+shared,i});\n    }\n    return best;\n\
    }\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoTravelerPiggyback.hpp
  requiredBy:
  - tests/sequence_transport/batch2_02.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoTravelerPiggyback.hpp
layout: document
title: "\u4E8C\u59CB\u70B9\u304B\u3089\u5171\u901A\u7D42\u70B9\u3078\u306E\u5408\u6D41\
  \u524D\u5F8C\u306E\u8FBA\u5358\u4FA1\u4ED8\u304D\u6700\u77ED\u7D4C\u8DEF"
---

## 問題

無向の交通網に二人の出発点と共通の目的地がある。別々に進む間は各人の単価、合流後は二人共通の単価を1辺ごとに支払う。最小費用と合流点を求める。

## API

`two_traveler_piggyback(n,edges,a,b,t,rate_a,rate_b,shared)` は `(最小費用,合流点)`、不可能なら `nullopt`。単価は非負32ビット。費用が同じなら最小番号の合流点。合流後は別れずに目的地へ進む（目的地での合流も可）。

## 計算量

$O(N+M)$ 時間・領域。

## なぜ正しいか

合流点を固定すれば、前半の二人の経路と後半の共通経路は独立に最短でよい。2つの始点と目的地からの3回の BFS で全候補を評価する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoTravelerPiggyback.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,2},{1,2},{2,3}};
    auto p=two_traveler_piggyback(4,e,0,1,3,3,3,1);assert(p && p->first==7 && p->second==2);
}
~~~
{% endraw %}
