---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_14.cpp
    title: tests/sequence_transport/batch2_14.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_14.cpp
    title: tests/sequence_transport/official2_14.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHopSubwayDistanceTotal.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoHopSubwayDistanceTotal.hpp
  bundledCode: "#line 2 \"daily/algorithm/TwoHopSubwayDistanceTotal.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHopSubwayDistanceTotal.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/TwoHopSubwayDistanceTotal.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint64_t two_hop_subway_distance_total(const\
    \ std::vector<int>& p){\n    using namespace transport_detail;\n    Tree t(p);std::vector<U>\
    \ sz(t.n,1);U ans=0,odd_vertices=0,carry=0;\n    auto half_add=[&](U x){ans=add(ans,x/2);carry+=x%2;if(carry==2){ans=add(ans,1);carry=0;}};\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n        int v=*it;odd_vertices+=t.depth[v]%2;\n\
    \        if(v!=t.root){half_add(sz[v]*(t.n-sz[v]));sz[p[v]]+=sz[v];}\n    }\n\
    \    half_add(odd_vertices*(t.n-odd_vertices));return ans;\n}\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoHopSubwayDistanceTotal.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TwoHopSubwayDistanceTotal.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::uint64_t\
    \ two_hop_subway_distance_total(const std::vector<int>& p){\n    using namespace\
    \ transport_detail;\n    Tree t(p);std::vector<U> sz(t.n,1);U ans=0,odd_vertices=0,carry=0;\n\
    \    auto half_add=[&](U x){ans=add(ans,x/2);carry+=x%2;if(carry==2){ans=add(ans,1);carry=0;}};\n\
    \    for(auto it=t.order.rbegin();it!=t.order.rend();++it){\n        int v=*it;odd_vertices+=t.depth[v]%2;\n\
    \        if(v!=t.root){half_add(sz[v]*(t.n-sz[v]));sz[p[v]]+=sz[v];}\n    }\n\
    \    half_add(odd_vertices*(t.n-odd_vertices));return ans;\n}\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/TwoHopSubwayDistanceTotal.hpp
  requiredBy:
  - tests/sequence_transport/official2_14.cpp
  - tests/sequence_transport/batch2_14.cpp
  timestamp: '2026-12-27 03:16:29+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TwoHopSubwayDistanceTotal.hpp
layout: document
title: "\u6728\u306E\u8DDD\u96E22\u306E\u5168\u9802\u70B9\u5BFE\u306B\u8FBA\u3092\u8FFD\
  \u52A0\u3057\u305F\u5168\u9802\u70B9\u5BFE\u8DDD\u96E2\u548C"
---

## 問題

木の全ての距離 2 の駅対に直通線を加える。異なる駅の非順序対について最短乗車回数の和を求める。

## API

`two_hop_subway_distance_total(parent)`。結果は `uint64_t`、表せなければ `overflow_error`。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

旧距離 $d$ は新路線で $\lceil d/2\rceil$。旧距離総和は各辺を跨ぐ頂点対数の和、奇距離の対数は二部彩色の両組サイズの積である。この二数の和を半分にすれば切り上げを反映できる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TwoHopSubwayDistanceTotal.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(two_hop_subway_distance_total({-1,0,1,2})==7);
}
~~~
{% endraw %}
