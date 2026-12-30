---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_05.cpp
    title: tests/sequence_transport/batch2_05.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_05.cpp
    title: tests/sequence_transport/official2_05.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromeLabeledItinerary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalindromeLabeledItinerary.hpp
  bundledCode: "#line 2 \"daily/algorithm/PalindromeLabeledItinerary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromeLabeledItinerary.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/PalindromeLabeledItinerary.hpp\"\
    \n#include <optional>\n#include <queue>\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct MarkedArc{int from,to;std::uint32_t label;};\ninline std::optional<std::uint64_t>\
    \ palindrome_itinerary_length(int n,std::span<const MarkedArc>arcs,int s,int t,std::size_t\
    \ state_limit=4000000){\n    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);if(std::size_t(n)>state_limit/std::size_t(n))throw\
    \ std::length_error(\"palindrome itinerary state cap\");\n    using P=std::pair<int,std::uint32_t>;std::vector<std::vector<P>>in(n),out(n);for(auto\
    \ [u,v,c]:arcs){check(u>=0&&u<n&&v>=0&&v<n);out[u].emplace_back(v,c);in[v].emplace_back(u,c);}\n\
    \    constexpr U inf=std::numeric_limits<U>::max();std::vector<U>d(std::size_t(n)*n,inf);std::queue<std::pair<int,int>>q;\n\
    \    auto insert=[&](int u,int v,U k){auto& f=d[std::size_t(u)*n+v];if(f==inf){f=k;q.emplace(u,v);}};\n\
    \    for(int v=0;v<n;++v)insert(v,v,0);\n    for(auto [u,v,c]:arcs){(void)c;insert(u,v,1);}\n\
    \    while(!q.empty()){auto [u,v]=q.front();q.pop();U x=d[std::size_t(u)*n+v];if(u==s&&v==t)return\
    \ x;\n        for(auto [a,c]:in[u])for(auto [b,f]:out[v])if(c==f)insert(a,b,x+2);}\n\
    \    return {};\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalindromeLabeledItinerary.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromeLabeledItinerary.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <queue>\n\
    #include <utility>\n\nnamespace eez::daily {\nstruct MarkedArc{int from,to;std::uint32_t\
    \ label;};\ninline std::optional<std::uint64_t> palindrome_itinerary_length(int\
    \ n,std::span<const MarkedArc>arcs,int s,int t,std::size_t state_limit=4000000){\n\
    \    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);if(std::size_t(n)>state_limit/std::size_t(n))throw\
    \ std::length_error(\"palindrome itinerary state cap\");\n    using P=std::pair<int,std::uint32_t>;std::vector<std::vector<P>>in(n),out(n);for(auto\
    \ [u,v,c]:arcs){check(u>=0&&u<n&&v>=0&&v<n);out[u].emplace_back(v,c);in[v].emplace_back(u,c);}\n\
    \    constexpr U inf=std::numeric_limits<U>::max();std::vector<U>d(std::size_t(n)*n,inf);std::queue<std::pair<int,int>>q;\n\
    \    auto insert=[&](int u,int v,U k){auto& f=d[std::size_t(u)*n+v];if(f==inf){f=k;q.emplace(u,v);}};\n\
    \    for(int v=0;v<n;++v)insert(v,v,0);\n    for(auto [u,v,c]:arcs){(void)c;insert(u,v,1);}\n\
    \    while(!q.empty()){auto [u,v]=q.front();q.pop();U x=d[std::size_t(u)*n+v];if(u==s&&v==t)return\
    \ x;\n        for(auto [a,c]:in[u])for(auto [b,f]:out[v])if(c==f)insert(a,b,x+2);}\n\
    \    return {};\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/PalindromeLabeledItinerary.hpp
  requiredBy:
  - tests/sequence_transport/official2_05.cpp
  - tests/sequence_transport/batch2_05.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/PalindromeLabeledItinerary.hpp
layout: document
title: "\u8FBA\u30E9\u30D9\u30EB\u5217\u304C\u56DE\u6587\u3068\u306A\u308B\u30B0\u30E9\
  \u30D5\u6700\u77ED\u8DEF"
---

## 問題

ラベル付き有向道を歩き、通るラベル列が回文となる始終点間の最少道路数。

## API

`palindrome_itinerary_length(n,arcs,s,t,state_limit)`。`MarkedArc{from,to,label}` は有向で `label` は 32 ビット符号なし整数。得られなければ `nullopt`。$N^2$ が上限（既定 4,000,000 状態）を超える場合は `length_error`。

## 計算量

時間 $O(N^2+M^2)$、空間 $O(N^2+M)$。

## なぜ正しいか

長さ 0 の経路と一辺の経路は回文。回文の両端を同じ標識の辺でそれぞれ一つ外側へ延ばせば再び回文であり、すべての非自明な回文はこの形を持つ。長さ 0 と 1 の順で探索を初期化した後、2 辺ずつ延ばすと最初の到達が最短となる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/PalindromeLabeledItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<MarkedArc>e{{0,1,5},{1,2,8},{2,3,5}};
    assert(palindrome_itinerary_length(4,e,0,3)==3);
}
~~~
{% endraw %}
