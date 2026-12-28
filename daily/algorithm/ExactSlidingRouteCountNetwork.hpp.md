---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_38.cpp
    title: tests/sequence_transport/batch2_38.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_38.cpp
    title: tests/sequence_transport/official2_38.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ExactSlidingRouteCountNetwork.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactSlidingRouteCountNetwork.hpp
  bundledCode: "#line 2 \"daily/algorithm/ExactSlidingRouteCountNetwork.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/ExactSlidingRouteCountNetwork.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/ExactSlidingRouteCountNetwork.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct ExactSlidingRouteCountNetwork\
    \ {\n    static std::optional<std::vector<std::pair<int,int>>> build(int n,std::uint64_t\
    \ m) {\n        using namespace transport_detail;check(2<=n&&n<=66);int bits=n-2;bool\
    \ full=false;\n        if(bits<64){U cap=U{1}<<bits;if(m>cap)return std::nullopt;full=m==cap;}\n\
    \        std::vector<std::pair<int,int>>edges;for(int i=1;i<n;++i)for(int j=i+1;j<n;++j)edges.emplace_back(i,j);\n\
    \        if(full){for(int j=1;j<n;++j)edges.emplace_back(0,j);}\n        else\
    \ for(int bit=0;bit<bits;++bit)if((m>>bit)&1U)edges.emplace_back(0,n-2-bit);\n\
    \        return edges;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactSlidingRouteCountNetwork.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ExactSlidingRouteCountNetwork.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct ExactSlidingRouteCountNetwork {\n    static std::optional<std::vector<std::pair<int,int>>>\
    \ build(int n,std::uint64_t m) {\n        using namespace transport_detail;check(2<=n&&n<=66);int\
    \ bits=n-2;bool full=false;\n        if(bits<64){U cap=U{1}<<bits;if(m>cap)return\
    \ std::nullopt;full=m==cap;}\n        std::vector<std::pair<int,int>>edges;for(int\
    \ i=1;i<n;++i)for(int j=i+1;j<n;++j)edges.emplace_back(i,j);\n        if(full){for(int\
    \ j=1;j<n;++j)edges.emplace_back(0,j);}\n        else for(int bit=0;bit<bits;++bit)if((m>>bit)&1U)edges.emplace_back(0,n-2-bit);\n\
    \        return edges;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ExactSlidingRouteCountNetwork.hpp
  requiredBy:
  - tests/sequence_transport/batch2_38.cpp
  - tests/sequence_transport/official2_38.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ExactSlidingRouteCountNetwork.hpp
layout: document
title: "\u59CB\u70B9\u304B\u3089\u7D42\u70B9\u307E\u3067\u306E\u9053\u6570\u304C\u6307\
  \u5B9A\u5024\u306B\u306A\u308B\u6ED1\u308A\u53F0\u7DB2"
---

## 問題

頂点数 $N$ と希望する始終点経路数 $M$ が与えられる。平行辺のない有向非巡回網で経路数をちょうど $M$ にする構成を求める。

## API

`ExactSlidingRouteCountNetwork::build(n,m)` は 0 始まりの辺列を返す。頂点は $2\le N\le66$、希望数は `uint64_t`。0 から $N-1$ への経路を数え、$M=0$ も許す。

## 計算量

時間・出力空間ともに $O(N^2)$。

## なぜ正しいか

始点以外を番号昇順の完全 DAG にする。各中間駅から終点への道数は 1, 2, 4, … になるため、始点の辺で希望数の二進表示を選べる。最大 $2^{N-2}$ に等しい場合だけ始点をすべてに結ぶ。任意の経路は中間点の部分集合で決まるのでこれを超えられない。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ExactSlidingRouteCountNetwork.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto e=ExactSlidingRouteCountNetwork::build(4,3);
    assert(e && !ExactSlidingRouteCountNetwork::build(4,5));
}
~~~
{% endraw %}
