---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTreeHops.hpp
    title: daily/algorithm/detail/TransportTreeHops.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_37.cpp
    title: tests/sequence_transport/batch2_37.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_37.cpp
    title: tests/sequence_transport/official2_37.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FarNeighborConnectivityProfile.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FarNeighborConnectivityProfile.hpp
  bundledCode: "#line 2 \"daily/algorithm/FarNeighborConnectivityProfile.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/FarNeighborConnectivityProfile.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportTreeHops.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTreeHops.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportTreeHops.hpp\"\
    \n\nnamespace eez::daily::transport_detail {\nstruct TreeHops {std::vector<int>\
    \ distance,order;};\ninline TreeHops tree_hops(const Tree& t,const std::vector<int>&\
    \ parent,int start) {\n    check(start>=0 && start<t.n);\n    TreeHops result{std::vector<int>(t.n,-1),{start}};result.distance[start]=0;\n\
    \    for(std::size_t i=0;i<result.order.size();++i){int v=result.order[i];\n \
    \       auto visit=[&](int u){if(u>=0 && result.distance[u]<0){result.distance[u]=result.distance[v]+1;result.order.push_back(u);}};\n\
    \        visit(parent[v]);for(int u:t.child[v])visit(u);\n    }\n    return result;\n\
    }\n}\n#line 4 \"daily/algorithm/FarNeighborConnectivityProfile.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct FarNeighborConnectivityProfile {\n    static std::vector<int>\
    \ counts(const std::vector<int>& parent) {\n        using namespace transport_detail;Tree\
    \ t(parent);auto far=[](const auto&d){return static_cast<int>(std::max_element(d.begin(),d.end())-d.begin());};\n\
    \        auto a=tree_hops(t,parent,far(t.depth)).distance,b=tree_hops(t,parent,far(a)).distance;\n\
    \        std::vector<int>freq(t.n),answer(t.n);for(int v=0;v<t.n;++v)++freq[std::max(a[v],b[v])];\n\
    \        int single=0;for(int k=0;k<t.n;++k){single+=freq[k];answer[k]=single+(single<t.n);}return\
    \ answer;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FarNeighborConnectivityProfile.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FarNeighborConnectivityProfile.hpp.html\n\
    #include \"detail/TransportTreeHops.hpp\"\n\nnamespace eez::daily {\nstruct FarNeighborConnectivityProfile\
    \ {\n    static std::vector<int> counts(const std::vector<int>& parent) {\n  \
    \      using namespace transport_detail;Tree t(parent);auto far=[](const auto&d){return\
    \ static_cast<int>(std::max_element(d.begin(),d.end())-d.begin());};\n       \
    \ auto a=tree_hops(t,parent,far(t.depth)).distance,b=tree_hops(t,parent,far(a)).distance;\n\
    \        std::vector<int>freq(t.n),answer(t.n);for(int v=0;v<t.n;++v)++freq[std::max(a[v],b[v])];\n\
    \        int single=0;for(int k=0;k<t.n;++k){single+=freq[k];answer[k]=single+(single<t.n);}return\
    \ answer;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTreeHops.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FarNeighborConnectivityProfile.hpp
  requiredBy:
  - tests/sequence_transport/batch2_37.cpp
  - tests/sequence_transport/official2_37.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FarNeighborConnectivityProfile.hpp
layout: document
title: "\u6728\u8DDD\u96E2\u304C k \u4EE5\u4E0A\u306E\u9802\u70B9\u5BFE\u3092\u8FBA\
  \u3068\u3059\u308B\u30B0\u30E9\u30D5\u306E\u5168 k \u306E\u9023\u7D50\u6210\u5206\
  \u6570"
---

## 問題

木の距離が $k$ 以上の駅対だけを結んだ網を考える。すべての $k=1,\ldots,N$ について連結成分数を求める。

## API

`FarNeighborConnectivityProfile::counts(parent)` は長さ $N$ の配列を返す。要素 `k-1` は距離下限 $k$ の答え。親は 0 始まりで根だけ `-1`。

## 計算量

時間・空間ともに $O(N)$。

## なぜ正しいか

木の直径端を $a,b$ とすると各駅の遠心距離は両端までの距離の大きい方。閾値以上の遠心距離を持つ駅は $a$ か $b$ に直接つながり、こうした駅があれば $a,b$ 相互にも辺がある。他の駅は孤立する。遠心距離の度数を累積して全閾値を処理する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FarNeighborConnectivityProfile.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1,2};
    assert(FarNeighborConnectivityProfile::counts(p)==std::vector<int>({1,1,3,4}));
}
~~~
{% endraw %}
