---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_35.cpp
    title: tests/sequence_transport/batch2_35.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_35.cpp
    title: tests/sequence_transport/official2_35.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinDiameterFixedLeafNetwork.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinDiameterFixedLeafNetwork.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinDiameterFixedLeafNetwork.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/MinDiameterFixedLeafNetwork.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/MinDiameterFixedLeafNetwork.hpp\"\
    \n#include <utility>\n\nnamespace eez::daily {\nstruct MinDiameterFixedLeafNetwork\
    \ {\n    struct Plan{int diameter;std::vector<std::pair<int,int>> edges;};\n \
    \   static Plan build(int n,int leaves){\n        transport_detail::check(n>=3&&2<=leaves&&leaves<n);int\
    \ q=(n-1)/leaves,r=(n-1)%leaves;Plan a{2*q+(r>0)+(r>1),{}};\n        int next=1;for(int\
    \ i=0;i<leaves;++i){int u=0;for(int j=0;j<q+(i<r);++j){a.edges.emplace_back(u,next);u=next++;}}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinDiameterFixedLeafNetwork.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinDiameterFixedLeafNetwork.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <utility>\n\nnamespace eez::daily\
    \ {\nstruct MinDiameterFixedLeafNetwork {\n    struct Plan{int diameter;std::vector<std::pair<int,int>>\
    \ edges;};\n    static Plan build(int n,int leaves){\n        transport_detail::check(n>=3&&2<=leaves&&leaves<n);int\
    \ q=(n-1)/leaves,r=(n-1)%leaves;Plan a{2*q+(r>0)+(r>1),{}};\n        int next=1;for(int\
    \ i=0;i<leaves;++i){int u=0;for(int j=0;j<q+(i<r);++j){a.edges.emplace_back(u,next);u=next++;}}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MinDiameterFixedLeafNetwork.hpp
  requiredBy:
  - tests/sequence_transport/official2_35.cpp
  - tests/sequence_transport/batch2_35.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinDiameterFixedLeafNetwork.hpp
layout: document
title: "\u8449\u306E\u99C5\u6570\u3092\u6307\u5B9A\u3057\u3066\u76F4\u5F84\u304C\u6700\
  \u5C0F\u306E\u6728\u72B6\u7DB2\u3092\u3064\u304F\u308B"
---

## 問題

駅数 $N$ と葉の数 $K$ が与えられる。葉がちょうど $K$ 駅である木のうち直径が最小のものを構成し、その直径を返す。

## API

`build(n, leaves)` は `{diameter,edges}`。$N\ge3$、$2\le K\le N-1$。辺集合は 0 始まり。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

中心から $K$ 本の長さが高々一しか違わない鎖を出す。直径は最長二鎖の和である。逆に直径 $2h$ の木では中心から全葉までの経路が全辺を覆い、辺数は $Kh$ 以下。直径 $2h+1$ なら中央辺の各側で深さが $h$ 以下なので辺数は $Kh+1$ 以下。均等鎖の直径より小さい候補はこの上限に反する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinDiameterFixedLeafNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=MinDiameterFixedLeafNetwork::build(5,3);
    assert(a.diameter==3 && a.edges.size()==4);
}
~~~
{% endraw %}
