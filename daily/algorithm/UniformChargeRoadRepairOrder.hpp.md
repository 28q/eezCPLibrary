---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_27.cpp
    title: tests/sequence_transport/batch2_27.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_27.cpp
    title: tests/sequence_transport/official2_27.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/UniformChargeRoadRepairOrder.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformChargeRoadRepairOrder.hpp
  bundledCode: "#line 2 \"daily/algorithm/UniformChargeRoadRepairOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformChargeRoadRepairOrder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/UniformChargeRoadRepairOrder.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\nstruct UniformChargeRoadRepairOrder\
    \ {\n    static std::optional<std::vector<int>> solve(std::span<const std::uint32_t>\
    \ stock,std::span<const std::pair<int,int>> e,std::uint32_t price){\n        using\
    \ namespace transport_detail;int n=size(stock.size()),m=size(e.size());check(n>0);\n\
    \        std::vector<std::vector<std::pair<int,int>>> g(n);for(int i=0;i<m;++i){auto\
    \ [a,b]=e[i];check(0<=a&&a<n&&0<=b&&b<n);g[a].emplace_back(b,i);g[b].emplace_back(a,i);}\n\
    \        std::vector<int> p(n,-2),incoming(n),order{0};p[0]=-1;for(std::size_t\
    \ i=0;i<order.size();++i)for(auto [v,id]:g[order[i]])if(p[v]==-2){\n         \
    \   p[v]=order[i];incoming[v]=id;order.push_back(v);}\n        std::vector<U>\
    \ x(stock.begin(),stock.end());U total=0;for(U a:x)total+=a;\n        if(size(order.size())!=n||total<U(n-1)*price)return\
    \ {};\n        std::vector<int> early,late;for(auto j=order.rbegin();j!=order.rend();++j){int\
    \ u=*j;if(u==0)continue;\n            if(x[u]>=price){early.push_back(incoming[u]);x[p[u]]+=x[u]-price;}else\
    \ late.push_back(incoming[u]);}\n        early.insert(early.end(),late.rbegin(),late.rend());return\
    \ early;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformChargeRoadRepairOrder.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/UniformChargeRoadRepairOrder.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\nstruct UniformChargeRoadRepairOrder {\n    static std::optional<std::vector<int>>\
    \ solve(std::span<const std::uint32_t> stock,std::span<const std::pair<int,int>>\
    \ e,std::uint32_t price){\n        using namespace transport_detail;int n=size(stock.size()),m=size(e.size());check(n>0);\n\
    \        std::vector<std::vector<std::pair<int,int>>> g(n);for(int i=0;i<m;++i){auto\
    \ [a,b]=e[i];check(0<=a&&a<n&&0<=b&&b<n);g[a].emplace_back(b,i);g[b].emplace_back(a,i);}\n\
    \        std::vector<int> p(n,-2),incoming(n),order{0};p[0]=-1;for(std::size_t\
    \ i=0;i<order.size();++i)for(auto [v,id]:g[order[i]])if(p[v]==-2){\n         \
    \   p[v]=order[i];incoming[v]=id;order.push_back(v);}\n        std::vector<U>\
    \ x(stock.begin(),stock.end());U total=0;for(U a:x)total+=a;\n        if(size(order.size())!=n||total<U(n-1)*price)return\
    \ {};\n        std::vector<int> early,late;for(auto j=order.rbegin();j!=order.rend();++j){int\
    \ u=*j;if(u==0)continue;\n            if(x[u]>=price){early.push_back(incoming[u]);x[p[u]]+=x[u]-price;}else\
    \ late.push_back(incoming[u]);}\n        early.insert(early.end(),late.rbegin(),late.rend());return\
    \ early;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/UniformChargeRoadRepairOrder.hpp
  requiredBy:
  - tests/sequence_transport/batch2_27.cpp
  - tests/sequence_transport/official2_27.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/UniformChargeRoadRepairOrder.hpp
layout: document
title: "\u4F75\u5408\u6642\u306E\u8CC7\u6E90\u5171\u6709\u5236\u7D04\u3092\u6E80\u305F\
  \u3059\u8FBA\u8FFD\u52A0\u9806\u5E8F"
---

## 問題

各駅の在庫と単価一定の復旧候補道路がある。つながった区域の在庫を合算し、足りる区域間だけを結び、全駅を結ぶ順序を求める。

## API

`UniformChargeRoadRepairOrder::solve(stock, roads, charge)`。在庫と料金は非負 32 bit、駅と辺は 0 始まり。`optional<vector<int>>` を返す。非連結、または資材不足なら空の optional。

## 計算量

時間・空間 $O(N+M)$。

## なぜ正しいか

全域木を任意に取り、下から料金を単独で払える子成分は即座に親へ併合する。払えない子成分との辺は後回し。残った各非根成分は料金未満の在庫しか持たない。全体の在庫が残り料金の総和以上なら、根からそれらを順に接続しても、まだ接続していない成分は全て料金未満なので次の一辺を根側で補える。後回し辺を逆順に処理すればこの親先行順になる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/UniformChargeRoadRepairOrder.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    const std::vector<std::uint32_t> a{0,0,8}; const std::vector<std::pair<int,int>> e{{0,1},{1,2}};
    auto z=UniformChargeRoadRepairOrder::solve(a,e,4);
    assert(z && (*z)[0]==1 && (*z)[1]==0);
}
~~~
{% endraw %}
