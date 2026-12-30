---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_34.cpp
    title: tests/sequence_transport/batch2_34.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_34.cpp
    title: tests/sequence_transport/official2_34.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SharedRouteMaskShortestCycle.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedRouteMaskShortestCycle.hpp
  bundledCode: "#line 2 \"daily/algorithm/SharedRouteMaskShortestCycle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedRouteMaskShortestCycle.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/SharedRouteMaskShortestCycle.hpp\"\
    \n#include <array>\n#include <bit>\n#include <optional>\n\nnamespace eez::daily\
    \ {\nstruct SharedRouteMaskShortestCycle {\n    static std::optional<int> length(std::span<const\
    \ std::uint64_t> masks){\n        std::array<int,64>cnt{};std::vector<std::uint64_t>a;for(auto\
    \ x:masks)if(x){for(auto bits=x;bits;bits&=bits-1)if(++cnt[std::countr_zero(bits)]>=3)return\
    \ 3;a.push_back(x);}\n        int n=int(a.size()),best=n+1;std::vector<std::vector<int>>g(n);for(int\
    \ i=0;i<n;++i)for(int j=0;j<i;++j)if(a[i]&a[j]){g[i].push_back(j);g[j].push_back(i);}\n\
    \        for(int s=0;s<n;++s){std::vector<int>d(n,-1),par(n,-1),q{s};d[s]=0;for(std::size_t\
    \ j=0;j<q.size();++j){int v=q[j];for(int u:g[v]){\n                    if(d[u]<0){d[u]=d[v]+1;par[u]=v;q.push_back(u);}else\
    \ if(par[v]!=u&&par[u]!=v)best=std::min(best,d[u]+d[v]+1);}}}\n        if(best>n)return\
    \ {};\n        return best;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedRouteMaskShortestCycle.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SharedRouteMaskShortestCycle.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <array>\n#include <bit>\n#include\
    \ <optional>\n\nnamespace eez::daily {\nstruct SharedRouteMaskShortestCycle {\n\
    \    static std::optional<int> length(std::span<const std::uint64_t> masks){\n\
    \        std::array<int,64>cnt{};std::vector<std::uint64_t>a;for(auto x:masks)if(x){for(auto\
    \ bits=x;bits;bits&=bits-1)if(++cnt[std::countr_zero(bits)]>=3)return 3;a.push_back(x);}\n\
    \        int n=int(a.size()),best=n+1;std::vector<std::vector<int>>g(n);for(int\
    \ i=0;i<n;++i)for(int j=0;j<i;++j)if(a[i]&a[j]){g[i].push_back(j);g[j].push_back(i);}\n\
    \        for(int s=0;s<n;++s){std::vector<int>d(n,-1),par(n,-1),q{s};d[s]=0;for(std::size_t\
    \ j=0;j<q.size();++j){int v=q[j];for(int u:g[v]){\n                    if(d[u]<0){d[u]=d[v]+1;par[u]=v;q.push_back(u);}else\
    \ if(par[v]!=u&&par[u]!=v)best=std::min(best,d[u]+d[v]+1);}}}\n        if(best>n)return\
    \ {};\n        return best;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SharedRouteMaskShortestCycle.hpp
  requiredBy:
  - tests/sequence_transport/official2_34.cpp
  - tests/sequence_transport/batch2_34.cpp
  timestamp: '2026-12-27 18:35:28+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SharedRouteMaskShortestCycle.hpp
layout: document
title: "\u9802\u70B9\u30D3\u30C3\u30C8\u30DE\u30B9\u30AF\u306E\u5171\u901A\u30D3\u30C3\
  \u30C8\u3092\u8FBA\u3068\u3059\u308B\u30B0\u30E9\u30D5\u306E\u6700\u77ED\u9589\u8DEF"
---

## 問題

駅ごとの64ビットマスクが与えられる。共通の立ったビットを一つ以上持つ異なる駅を結ぶ単純無向グラフで、最短の単純閉路長を求める。

## API

`length(masks)` は `optional<int>` を返す。頂点ラベルは 64 ビット。頂点対が複数のビットを共有しても辺は一本であり、長さ二の閉路にはならない。

## 計算量

ビット幅 $B=64$ として時間 $O(NB+B^3)$、空間 $O(B^2)$。

## なぜ正しいか

同一ビットが三頂点に現れれば三角形があり、答えは三。そうでなければ全ビット出現回数は高々 $2B$ で、ゼロでないラベルの頂点も $2B$ 個以下。これだけでグラフを構成し各頂点を始点に BFS して、探索木辺でない辺でできる閉路候補を最小化する。任意の最短閉路上の頂点を始点にしたとき最短長を達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SharedRouteMaskShortestCycle.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::uint64_t> a{3,6,28,9};assert(SharedRouteMaskShortestCycle::length(a)==4);
}
~~~
{% endraw %}
