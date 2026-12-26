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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueFareNetwork.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueFareNetwork.hpp
  bundledCode: "#line 2 \"daily/algorithm/ResidueFareNetwork.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueFareNetwork.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ResidueFareNetwork.hpp\"\
    \n#include <queue>\n#include <functional>\n#include <utility>\n\nnamespace eez::daily\
    \ {\ninline std::vector<std::uint64_t> residue_fares(std::span<const std::uint32_t>a,std::span<const\
    \ std::uint32_t>b,std::uint32_t mod,int source){\n    using namespace transport_detail;int\
    \ n=size(a.size());check(a.size()==b.size()&&mod>0&&source>=0&&source<n);\n  \
    \  std::vector<U>x;for(int i=0;i<n;++i){x.push_back((U(mod)-a[i]%mod)%mod);x.push_back(b[i]%mod);}\n\
    \    std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \    int h=size(x.size());check(n<=std::numeric_limits<int>::max()-h);\n    std::vector<std::vector<std::pair<int,U>>>\
    \ g(n+h);\n    auto id=[&](U v){return n+static_cast<int>(std::lower_bound(x.begin(),x.end(),v)-x.begin());};\n\
    \    for(int i=0;i<n;++i){g[i].push_back({id((U(mod)-a[i]%mod)%mod),0});g[id(b[i]%mod)].push_back({i,0});}\n\
    \    for(int i=0;i<h;++i){int j=(i+1==h?0:i+1);g[n+i].push_back({n+j,(i+1==h?U(mod):0)+x[j]-x[i]});}\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \    std::vector<U>d(n+h,std::numeric_limits<U>::max());d[source]=0;q.emplace(0,source);\n\
    \    while(!q.empty()){auto [v,u]=q.top();q.pop();if(v!=d[u])continue;\n     \
    \   for(auto [w,c]:g[u])if(v+c<d[w]){d[w]=v+c;q.emplace(d[w],w);}}\n    d.resize(n);return\
    \ d;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueFareNetwork.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueFareNetwork.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <queue>\n#include <functional>\n\
    #include <utility>\n\nnamespace eez::daily {\ninline std::vector<std::uint64_t>\
    \ residue_fares(std::span<const std::uint32_t>a,std::span<const std::uint32_t>b,std::uint32_t\
    \ mod,int source){\n    using namespace transport_detail;int n=size(a.size());check(a.size()==b.size()&&mod>0&&source>=0&&source<n);\n\
    \    std::vector<U>x;for(int i=0;i<n;++i){x.push_back((U(mod)-a[i]%mod)%mod);x.push_back(b[i]%mod);}\n\
    \    std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());\n\
    \    int h=size(x.size());check(n<=std::numeric_limits<int>::max()-h);\n    std::vector<std::vector<std::pair<int,U>>>\
    \ g(n+h);\n    auto id=[&](U v){return n+static_cast<int>(std::lower_bound(x.begin(),x.end(),v)-x.begin());};\n\
    \    for(int i=0;i<n;++i){g[i].push_back({id((U(mod)-a[i]%mod)%mod),0});g[id(b[i]%mod)].push_back({i,0});}\n\
    \    for(int i=0;i<h;++i){int j=(i+1==h?0:i+1);g[n+i].push_back({n+j,(i+1==h?U(mod):0)+x[j]-x[i]});}\n\
    \    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;\n\
    \    std::vector<U>d(n+h,std::numeric_limits<U>::max());d[source]=0;q.emplace(0,source);\n\
    \    while(!q.empty()){auto [v,u]=q.top();q.pop();if(v!=d[u])continue;\n     \
    \   for(auto [w,c]:g[u])if(v+c<d[w]){d[w]=v+c;q.emplace(d[w],w);}}\n    d.resize(n);return\
    \ d;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ResidueFareNetwork.hpp
  requiredBy:
  - tests/sequence_transport/official2_03.cpp
  - tests/sequence_transport/batch2_03.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ResidueFareNetwork.hpp
layout: document
title: "\u4E57\u8ECA\u5024\u3068\u964D\u8ECA\u5024\u306E\u548C\u3092\u5468\u671F\u3067\
  \u6298\u308A\u8FD4\u3059\u5168\u7D50\u5408\u8DEF\u7DDA"
---

## 問題

都市i→jの料金が (A_i+B_j) mod M の全結合網、辺列挙なしに最短運賃。

## API

`residue_fares(a,b,m,source)` は各都市の最短料金を `uint64_t` の列で返す。`a,b` は同長の `uint32_t` 列、`m>0`、都市番号は 0 始まり。

## 計算量

時間 $O(N\log N)$、空間 $O(N)$。

## なぜ正しいか

円周 $M$ 上に乗車座標 $-A_i$ と降車座標 $B_j$ を置く。時計回りの距離はちょうど規定料金である。都市から乗車座標へ・降車座標から都市へ無料辺を張り、隣り合う座標間だけを結べば、都市間の任意の旅を同じ費用で再現できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ResidueFareNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint32_t> a{3,7,0}, b{8,9,5};
    auto d=residue_fares(a,b,10,0); assert(d[1]==2 && d[2]==4);
}
~~~
{% endraw %}
