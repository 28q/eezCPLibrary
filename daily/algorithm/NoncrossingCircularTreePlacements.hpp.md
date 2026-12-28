---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_41.cpp
    title: tests/sequence_transport/batch2_41.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_41.cpp
    title: tests/sequence_transport/official2_41.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/NoncrossingCircularTreePlacements.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoncrossingCircularTreePlacements.hpp
  bundledCode: "#line 2 \"daily/algorithm/NoncrossingCircularTreePlacements.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoncrossingCircularTreePlacements.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/NoncrossingCircularTreePlacements.hpp\"\
    \n\nnamespace eez::daily {\nstruct NoncrossingCircularTreePlacements {\n    static\
    \ std::uint32_t count(const std::vector<int>& p,std::uint32_t mod){\n        transport_detail::Tree\
    \ t(p);transport_detail::check(mod>0);std::uint64_t ans=std::uint32_t(t.n)%mod;\n\
    \        for(int v:t.order){std::size_t d=t.child[v].size()+(p[v]>=0);for(std::size_t\
    \ j=2;j<=d;++j)ans=ans*j%mod;}\n        return static_cast<std::uint32_t>(ans);\n\
    \    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NoncrossingCircularTreePlacements.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/NoncrossingCircularTreePlacements.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\nstruct NoncrossingCircularTreePlacements\
    \ {\n    static std::uint32_t count(const std::vector<int>& p,std::uint32_t mod){\n\
    \        transport_detail::Tree t(p);transport_detail::check(mod>0);std::uint64_t\
    \ ans=std::uint32_t(t.n)%mod;\n        for(int v:t.order){std::size_t d=t.child[v].size()+(p[v]>=0);for(std::size_t\
    \ j=2;j<=d;++j)ans=ans*j%mod;}\n        return static_cast<std::uint32_t>(ans);\n\
    \    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/NoncrossingCircularTreePlacements.hpp
  requiredBy:
  - tests/sequence_transport/official2_41.cpp
  - tests/sequence_transport/batch2_41.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/NoncrossingCircularTreePlacements.hpp
layout: document
title: "\u56FA\u5B9A\u5186\u5468\u5E2D\u306B\u7121\u4EA4\u5DEE\u3067\u6728\u3092\u914D\
  \u7F6E\u3059\u308B\u901A\u308A\u6570"
---

## 問題

ラベル付きの木の全駅を固定した円周上の席に配置する。辺の弦同士が内部で交わらない配置数を求める。

## API

`count(parent,mod)`。席は区別し回転・反転も別に数える。正の法は素数でなくてもよい。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

各子の部分木は円周順の連続区間となる。根では子の順を選び、非根では子の順に加えて自身を置く間を選ぶ。各頂点の選択肢はその次数の階乗であり、根の席の $N$ 通りを掛ける。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/NoncrossingCircularTreePlacements.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert(NoncrossingCircularTreePlacements::count({-1,0,0,0},100)==24);
}
~~~
{% endraw %}
