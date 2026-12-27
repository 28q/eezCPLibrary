---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_33.cpp
    title: tests/sequence_transport/batch2_33.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_33.cpp
    title: tests/sequence_transport/official2_33.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ListedThreeColorTreeStations.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ListedThreeColorTreeStations.hpp
  bundledCode: "#line 2 \"daily/algorithm/ListedThreeColorTreeStations.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ListedThreeColorTreeStations.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ListedThreeColorTreeStations.hpp\"\
    \n#include <array>\n\nnamespace eez::daily {\nstruct ListedThreeColorTreeStations\
    \ {\n    static int count(std::span<const int> p,std::span<const int> masks,int\
    \ mod=1000000007){\n        transport_detail::Tree t(p);transport_detail::check(p.size()==masks.size()&&mod>0);std::vector<std::array<std::int64_t,3>>dp(t.n);\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;transport_detail::check(0<=masks[v]&&masks[v]<8);\n\
    \            for(int c=0;c<3;++c){auto& f=dp[v][c];f=((masks[v]>>c)&1)%mod;for(int\
    \ u:t.child[v])f=f*((dp[u][(c+1)%3]+dp[u][(c+2)%3])%mod)%mod;}}\n        const\
    \ auto& r=dp[t.root];return int((r[0]+r[1]+r[2])%mod);\n    }\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ListedThreeColorTreeStations.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ListedThreeColorTreeStations.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n\nnamespace eez::daily\
    \ {\nstruct ListedThreeColorTreeStations {\n    static int count(std::span<const\
    \ int> p,std::span<const int> masks,int mod=1000000007){\n        transport_detail::Tree\
    \ t(p);transport_detail::check(p.size()==masks.size()&&mod>0);std::vector<std::array<std::int64_t,3>>dp(t.n);\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;transport_detail::check(0<=masks[v]&&masks[v]<8);\n\
    \            for(int c=0;c<3;++c){auto& f=dp[v][c];f=((masks[v]>>c)&1)%mod;for(int\
    \ u:t.child[v])f=f*((dp[u][(c+1)%3]+dp[u][(c+2)%3])%mod)%mod;}}\n        const\
    \ auto& r=dp[t.root];return int((r[0]+r[1]+r[2])%mod);\n    }\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ListedThreeColorTreeStations.hpp
  requiredBy:
  - tests/sequence_transport/official2_33.cpp
  - tests/sequence_transport/batch2_33.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ListedThreeColorTreeStations.hpp
layout: document
title: "\u4E00\u90E8\u306E\u99C5\u8272\u3092\u56FA\u5B9A\u3057\u305F\u6728\u306E\u96A3\
  \u63A5\u7570\u8272\u5F69\u8272\u6570"
---

## 問題

木と各駅の色候補が与えられる。三色で各駅を塗り、隣接駅の色が必ず異なる塗り方の数を求める。

## API

`count(parent, masks, mod)`。駅の色 $c\in\{0,1,2\}$ を選んでよいことを `masks[v]` のビット $c$ で表す。0 は不可能、7 は三色自由。法は正で既定値 $10^9+7$。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

部分木根を色 $c$ に固定した塗り方の数を持つ。子の根では $c$ 以外の二色の数を足して選べ、子部分木は独立。これらの積を許可色ごとに計算し、最後に根の三色を合計する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ListedThreeColorTreeStations.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,0},m{7,1,2};assert(ListedThreeColorTreeStations::count(p,m)==1);
}
~~~
{% endraw %}
