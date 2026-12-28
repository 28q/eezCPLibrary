---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_40.cpp
    title: tests/sequence_transport/batch2_40.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_40.cpp
    title: tests/sequence_transport/official2_40.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UnrestrictedRoadWalkCounts.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnrestrictedRoadWalkCounts.hpp
  bundledCode: "#line 2 \"daily/algorithm/UnrestrictedRoadWalkCounts.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UnrestrictedRoadWalkCounts.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/UnrestrictedRoadWalkCounts.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct UnrestrictedRoadWalkCounts\
    \ {\n    struct Cell{bool infinite=false;std::uint32_t count=0;};\n    static\
    \ std::vector<std::vector<Cell>> table(int n,const std::vector<std::pair<int,int>>&\
    \ arcs,std::uint32_t mod){\n        using transport_detail::check;check(n>=0&&mod>0);\n\
    \        std::vector<std::vector<unsigned char>> reach(n,std::vector<unsigned\
    \ char>(n));\n        std::vector<std::vector<int>> g(n);\n        for(auto [u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);reach[u][v]=1;}\n\
    \        for(int k=0;k<n;++k)for(int u=0;u<n;++u)if(reach[u][k])\n           \
    \ for(int v=0;v<n;++v)reach[u][v]|=reach[k][v];\n        std::vector<std::vector<Cell>>\
    \ r(n,std::vector<Cell>(n));\n        for(int k=0;k<n;++k)if(reach[k][k])for(int\
    \ u=0;u<n;++u)if(reach[u][k])\n            for(int v=0;v<n;++v)if(reach[k][v])r[u][v].infinite=true;\n\
    \        std::vector<std::size_t> degree(n);std::vector<int> order;\n        for(auto\
    \ [u,v]:arcs)if(!reach[u][u]&&!reach[v][v])++degree[v];\n        for(int v=0;v<n;++v)if(!reach[v][v]&&!degree[v])order.push_back(v);\n\
    \        for(std::size_t i=0;i<order.size();++i)for(int v:g[order[i]])if(!reach[v][v]&&!--degree[v])order.push_back(v);\n\
    \        for(int s:order){\n            std::vector<std::uint32_t> dp(n);dp[s]=1%mod;\n\
    \            for(int u:order)for(int v:g[u])if(!reach[v][v])dp[v]=static_cast<std::uint32_t>((std::uint64_t(dp[v])+dp[u])%mod);\n\
    \            for(int v:order) if(s!=v && !r[s][v].infinite)r[s][v].count=dp[v];\n\
    \        }\n        return r;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnrestrictedRoadWalkCounts.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UnrestrictedRoadWalkCounts.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct UnrestrictedRoadWalkCounts {\n    struct Cell{bool infinite=false;std::uint32_t\
    \ count=0;};\n    static std::vector<std::vector<Cell>> table(int n,const std::vector<std::pair<int,int>>&\
    \ arcs,std::uint32_t mod){\n        using transport_detail::check;check(n>=0&&mod>0);\n\
    \        std::vector<std::vector<unsigned char>> reach(n,std::vector<unsigned\
    \ char>(n));\n        std::vector<std::vector<int>> g(n);\n        for(auto [u,v]:arcs){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back(v);reach[u][v]=1;}\n\
    \        for(int k=0;k<n;++k)for(int u=0;u<n;++u)if(reach[u][k])\n           \
    \ for(int v=0;v<n;++v)reach[u][v]|=reach[k][v];\n        std::vector<std::vector<Cell>>\
    \ r(n,std::vector<Cell>(n));\n        for(int k=0;k<n;++k)if(reach[k][k])for(int\
    \ u=0;u<n;++u)if(reach[u][k])\n            for(int v=0;v<n;++v)if(reach[k][v])r[u][v].infinite=true;\n\
    \        std::vector<std::size_t> degree(n);std::vector<int> order;\n        for(auto\
    \ [u,v]:arcs)if(!reach[u][u]&&!reach[v][v])++degree[v];\n        for(int v=0;v<n;++v)if(!reach[v][v]&&!degree[v])order.push_back(v);\n\
    \        for(std::size_t i=0;i<order.size();++i)for(int v:g[order[i]])if(!reach[v][v]&&!--degree[v])order.push_back(v);\n\
    \        for(int s:order){\n            std::vector<std::uint32_t> dp(n);dp[s]=1%mod;\n\
    \            for(int u:order)for(int v:g[u])if(!reach[v][v])dp[v]=static_cast<std::uint32_t>((std::uint64_t(dp[v])+dp[u])%mod);\n\
    \            for(int v:order) if(s!=v && !r[s][v].infinite)r[s][v].count=dp[v];\n\
    \        }\n        return r;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/UnrestrictedRoadWalkCounts.hpp
  requiredBy:
  - tests/sequence_transport/batch2_40.cpp
  - tests/sequence_transport/official2_40.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UnrestrictedRoadWalkCounts.hpp
layout: document
title: "\u99C5\u5BFE\u5225\u306B\u975E\u7A7A\u884C\u7A0B\u306E\u500B\u6570\u3068\u7121\
  \u9650\u306B\u306A\u308B\u5BFE\u3092\u5206\u985E"
---

## 問題

有向道路網上で辺を一本以上使う行程を数える。すべての始終点対について、行程数が有限か無限か、および有限なら指定した法での余りを求める。

## API

`table(n, arcs, mod)`。有向平行辺は区別する。`Cell{infinite,count}` を始終点別に返す。非空行程のみで、`count` は有限時における正の `mod` での剰余。自己ループを許す。

## 計算量

時間 $O(N^3+N(N+M))$、空間 $O(N^2+M)$。

## なぜ正しいか

行程数が無限なのは、始点から到達できて終点に到達できる閉路がある場合に限る。他の対の行程は閉路上の頂点を含まないので、それらを除いた DAG のトポロジカル順に初期値 1 から伝播する。空行程は答えから除外する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UnrestrictedRoadWalkCounts.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using W=UnrestrictedRoadWalkCounts;
    auto a=W::table(3,{{0,1},{0,1},{2,2}},100);
    assert(a[0][1].count==2 && !a[0][1].infinite && a[2][2].infinite);
}
~~~
{% endraw %}
