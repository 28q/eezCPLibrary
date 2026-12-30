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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ResendingNetworkIdleTime.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResendingNetworkIdleTime.hpp
  bundledCode: "#line 2 \"daily/algorithm/ResendingNetworkIdleTime.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ResendingNetworkIdleTime.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ResendingNetworkIdleTime.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\ninline std::uint64_t resending_network_idle_time(int\
    \ n,const std::vector<std::pair<int,int>>& edges,const std::vector<std::uint32_t>&\
    \ patience){\n    using namespace transport_detail;check(n>0 && size(patience.size())==n\
    \ && !patience[0]);\n    std::vector<std::vector<int>> g(n);for(auto [u,v]:edges){check(u>=0\
    \ && u<n && v>=0 && v<n);g[u].push_back(v);g[v].push_back(u);}\n    std::vector<int>\
    \ q{0},d(n,-1);d[0]=0;\n    for(std::size_t i=0;i<q.size();++i){int u=q[i];for(int\
    \ v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push_back(v);}}\n    check(size(q.size())==n);U\
    \ end=0;\n    for(int i=1;i<n;++i){check(patience[i]>0);U r=U(2)*d[i],a=patience[i];end=std::max(end,(r-1)/a*a+r+1);}\n\
    \    return end;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResendingNetworkIdleTime.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ResendingNetworkIdleTime.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::uint64_t resending_network_idle_time(int n,const std::vector<std::pair<int,int>>&\
    \ edges,const std::vector<std::uint32_t>& patience){\n    using namespace transport_detail;check(n>0\
    \ && size(patience.size())==n && !patience[0]);\n    std::vector<std::vector<int>>\
    \ g(n);for(auto [u,v]:edges){check(u>=0 && u<n && v>=0 && v<n);g[u].push_back(v);g[v].push_back(u);}\n\
    \    std::vector<int> q{0},d(n,-1);d[0]=0;\n    for(std::size_t i=0;i<q.size();++i){int\
    \ u=q[i];for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push_back(v);}}\n    check(size(q.size())==n);U\
    \ end=0;\n    for(int i=1;i<n;++i){check(patience[i]>0);U r=U(2)*d[i],a=patience[i];end=std::max(end,(r-1)/a*a+r+1);}\n\
    \    return end;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ResendingNetworkIdleTime.hpp
  requiredBy:
  - tests/sequence_transport/official2_17.cpp
  - tests/sequence_transport/batch2_17.cpp
  timestamp: '2026-12-27 03:32:43+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ResendingNetworkIdleTime.hpp
layout: document
title: "\u56FA\u5B9A\u5468\u671F\u306E\u518D\u9001\u3068\u6700\u77ED\u8DEF\u5F80\u5FA9\
  \u6642\u9593\u306B\u3088\u308B\u5168\u901A\u4FE1\u7D42\u4E86\u6642\u523B"
---

## 問題

各サーバーが中央へ送信し、初返信まで指定の周期で再送する。等速最短路で往復した全通信が消える最初の整数時刻を求める。

## API

`resending_network_idle_time(n, edges, patience)`。中央は 0。初期時刻に他の全頂点から送信し、初返信の到着と再送が同時なら再送しない。連結が必要。

## 計算量

時間・空間ともに $O(N+M)$。

## なぜ正しいか

辺は単位時間なので BFS 距離の二倍が初返信時刻 $R$。最後の再送は $R$ 未満で最大の周期の倍数、その返信が到着した次の整数時刻がその頂点に対する静止時刻。最大を取る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ResendingNetworkIdleTime.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(resending_network_idle_time(3,{{0,1},{1,2}},{0,2,1})==8);
}
~~~
{% endraw %}
