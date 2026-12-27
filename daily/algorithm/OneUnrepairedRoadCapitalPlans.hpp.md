---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_25.cpp
    title: tests/sequence_transport/batch2_25.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_25.cpp
    title: tests/sequence_transport/official2_25.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp
  bundledCode: "#line 2 \"daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp\"\
    \n\nnamespace eez::daily {\ninline std::vector<std::uint32_t> one_unrepaired_road_capital_plans(const\
    \ std::vector<int>& p,std::uint32_t mod){\n    using namespace transport_detail;Tree\
    \ t(p);check(mod>0);std::vector<U> down(t.n,1%mod),up(t.n);for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;for(int u:t.child[v])down[v]=down[v]*(1+down[u])%mod;}\n    std::vector<std::uint32_t>\
    \ ans(t.n);for(int v:t.order){const auto& children=t.child[v];std::vector<U> prefix(children.size()+1);prefix[0]=(up[v]+1)%mod;\n\
    \        for(std::size_t i=0;i<children.size();++i)prefix[i+1]=prefix[i]*(1+down[children[i]])%mod;\n\
    \        ans[v]=static_cast<std::uint32_t>(prefix.back());U tail=1%mod;\n    \
    \    for(std::size_t i=children.size();i-->0;){int u=children[i];up[u]=prefix[i]*tail%mod;tail=tail*(1+down[u])%mod;}}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n\nnamespace eez::daily {\ninline std::vector<std::uint32_t>\
    \ one_unrepaired_road_capital_plans(const std::vector<int>& p,std::uint32_t mod){\n\
    \    using namespace transport_detail;Tree t(p);check(mod>0);std::vector<U> down(t.n,1%mod),up(t.n);for(auto\
    \ it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;for(int u:t.child[v])down[v]=down[v]*(1+down[u])%mod;}\n\
    \    std::vector<std::uint32_t> ans(t.n);for(int v:t.order){const auto& children=t.child[v];std::vector<U>\
    \ prefix(children.size()+1);prefix[0]=(up[v]+1)%mod;\n        for(std::size_t\
    \ i=0;i<children.size();++i)prefix[i+1]=prefix[i]*(1+down[children[i]])%mod;\n\
    \        ans[v]=static_cast<std::uint32_t>(prefix.back());U tail=1%mod;\n    \
    \    for(std::size_t i=children.size();i-->0;){int u=children[i];up[u]=prefix[i]*tail%mod;tail=tail*(1+down[u])%mod;}}\n\
    \    return ans;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp
  requiredBy:
  - tests/sequence_transport/official2_25.cpp
  - tests/sequence_transport/batch2_25.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp
layout: document
title: "\u9996\u90FD\u767A\u306E\u3069\u3053\u3078\u306E\u65C5\u3067\u3082\u672A\u6539\
  \u4FEE\u9053\u8DEF\u3092\u4E00\u672C\u307E\u3067\u306B\u3059\u308B\u6574\u5099\u6848\
  \u6570"
---

## 問題

木の道路の一部を改修する。各候補首都について、首都から全駅への道に未改修道路が高々一本だけ含まれる改修集合の数を求める。

## API

`one_unrepaired_road_capital_plans(parent,mod)`。入力の根は木の表現に使うのみ。法は正の 32 bit、合成数でもよい。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

首都から改修済み道路だけで届く区域を取ると、境界道路だけが未改修で、その向こうの全道路は改修済みでなければならない。よって整備案は首都を含む連結頂点集合と一対一。各隣接枝について「入れない 1 通り + その枝の入口を含む通り数」を掛ける。前後積で特定一枝を除くので法による除算は不要。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/OneUnrepairedRoadCapitalPlans.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((one_unrepaired_road_capital_plans({-1,0,1},10)==std::vector<std::uint32_t>{3,4,3}));
}
~~~
{% endraw %}
