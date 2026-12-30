---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_03.cpp
    title: tests/sequence_transport/batch2_03.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_03.cpp
    title: tests/sequence_transport/official2_03.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FullTankRefuelHops.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FullTankRefuelHops.hpp
  bundledCode: "#line 2 \"daily/algorithm/FullTankRefuelHops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/FullTankRefuelHops.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/FullTankRefuelHops.hpp\"\
    \n#include <queue>\n\nnamespace eez::daily {\nstruct TankRoad{int u,v;std::uint32_t\
    \ liters;};\ninline std::vector<std::vector<int>> full_tank_refuels(int n,std::span<const\
    \ TankRoad>roads,std::uint32_t capacity){\n    using namespace transport_detail;check(n>=0);U\
    \ inf=U(capacity)+1;\n    std::vector<std::vector<U>>d(n,std::vector<U>(n,inf));for(int\
    \ u=0;u<n;++u)d[u][u]=0;\n    for(auto [u,v,c]:roads){check(u>=0&&u<n&&v>=0&&v<n);d[u][v]=d[v][u]=std::min<U>(d[u][v],c);}\n\
    \    for(int k=0;k<n;++k)for(int i=0;i<n;++i)if(d[i][k]<inf)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \    std::vector<std::vector<int>>ans(n,std::vector<int>(n,-1));for(int s=0;s<n;++s){std::queue<int>q;q.push(s);auto&\
    \ a=ans[s];a[s]=0;\n        while(!q.empty()){int u=q.front();q.pop();for(int\
    \ v=0;v<n;++v)if(a[v]==-1&&d[u][v]<inf){a[v]=a[u]+1;q.push(v);}}\n        for(int&\
    \ x:a)if(x>0)--x;}\n    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FullTankRefuelHops.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FullTankRefuelHops.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n\nnamespace eez::daily\
    \ {\nstruct TankRoad{int u,v;std::uint32_t liters;};\ninline std::vector<std::vector<int>>\
    \ full_tank_refuels(int n,std::span<const TankRoad>roads,std::uint32_t capacity){\n\
    \    using namespace transport_detail;check(n>=0);U inf=U(capacity)+1;\n    std::vector<std::vector<U>>d(n,std::vector<U>(n,inf));for(int\
    \ u=0;u<n;++u)d[u][u]=0;\n    for(auto [u,v,c]:roads){check(u>=0&&u<n&&v>=0&&v<n);d[u][v]=d[v][u]=std::min<U>(d[u][v],c);}\n\
    \    for(int k=0;k<n;++k)for(int i=0;i<n;++i)if(d[i][k]<inf)for(int j=0;j<n;++j)d[i][j]=std::min(d[i][j],d[i][k]+d[k][j]);\n\
    \    std::vector<std::vector<int>>ans(n,std::vector<int>(n,-1));for(int s=0;s<n;++s){std::queue<int>q;q.push(s);auto&\
    \ a=ans[s];a[s]=0;\n        while(!q.empty()){int u=q.front();q.pop();for(int\
    \ v=0;v<n;++v)if(a[v]==-1&&d[u][v]<inf){a[v]=a[u]+1;q.push(v);}}\n        for(int&\
    \ x:a)if(x>0)--x;}\n    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FullTankRefuelHops.hpp
  requiredBy:
  - tests/sequence_transport/official2_03.cpp
  - tests/sequence_transport/batch2_03.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FullTankRefuelHops.hpp
layout: document
title: "\u6307\u5B9A\u8DDD\u96E2\u4EE5\u5185\u306E\u6B69\u9053\u3092\u4E00\u9077\u79FB\
  \u3068\u3059\u308B\u30B0\u30E9\u30D5\u6700\u77ED\u9077\u79FB\u6570"
---

## 問題

容量つき満タンから始めるとき、各都市で一回の給油で満タンにしてよい。全頂点対の最少給油回数。

## API

`full_tank_refuels(n,roads,capacity)` は全点対の表。`TankRoad{u,v,liters}` は無向、容量・消費は `uint32_t`。開始時は無料で満タン。同一点は 0、到達不能は `-1`。

## 計算量

時間 $O(N^3+M)$、空間 $O(N^2)$。

## なぜ正しいか

まず最少消費燃料を全点対で計算し、容量以下で通れる都市対に無給油の一走行を表す辺を置く。この新しいグラフで $k>0$ 辺の経路を走るには途中でちょうど $k-1$ 回の給油が必要十分。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FullTankRefuelHops.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<TankRoad>e{{0,1,3},{1,2,4}};auto r=full_tank_refuels(3,e,5);
    assert(r[0][2]==1 && r[0][1]==0);
}
~~~
{% endraw %}
