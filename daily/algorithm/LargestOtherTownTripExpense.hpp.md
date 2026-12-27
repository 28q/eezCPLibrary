---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_24.cpp
    title: tests/sequence_transport/batch2_24.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_24.cpp
    title: tests/sequence_transport/official2_24.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/LargestOtherTownTripExpense.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestOtherTownTripExpense.hpp
  bundledCode: "#line 2 \"daily/algorithm/LargestOtherTownTripExpense.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/LargestOtherTownTripExpense.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/LargestOtherTownTripExpense.hpp\"\
    \n#include <optional>\n#include <utility>\n\nnamespace eez::daily {\ninline std::vector<std::optional<std::pair<std::uint64_t,int>>>\
    \ largest_other_town_trip_expense(const std::vector<int>& p,const std::vector<std::uint32_t>&\
    \ length,const std::vector<std::uint32_t>& fee){\n    using namespace transport_detail;Tree\
    \ t(p);check(p.size()==length.size() && p.size()==fee.size());using Val=std::pair<U,int>;\n\
    \    std::vector<Val> down(t.n);std::vector<std::optional<Val>> up(t.n),out(t.n);\n\
    \    auto append=[](Val x,U d){x.first+=d;return x;};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;down[v]={fee[v],v};for(int u:t.child[v])down[v]=std::max(down[v],append(down[u],length[u]));}\n\
    \    for(int v:t.order){std::optional<Val> first,second;int source=-1;\n     \
    \   auto offer=[&](Val x,int id){if(!first || x>*first){second=first;first=x;source=id;}else\
    \ if(!second || x>*second)second=x;};\n        if(up[v])offer(*up[v],-1);\n  \
    \      for(int u:t.child[v])offer(append(down[u],length[u]),u);\n        out[v]=first;offer({fee[v],v},-1);\n\
    \        for(int u:t.child[v])up[u]=append(source==u?*second:*first,length[u]);}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LargestOtherTownTripExpense.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/LargestOtherTownTripExpense.hpp.html\n\
    #include \"detail/TransportTree.hpp\"\n#include <optional>\n#include <utility>\n\
    \nnamespace eez::daily {\ninline std::vector<std::optional<std::pair<std::uint64_t,int>>>\
    \ largest_other_town_trip_expense(const std::vector<int>& p,const std::vector<std::uint32_t>&\
    \ length,const std::vector<std::uint32_t>& fee){\n    using namespace transport_detail;Tree\
    \ t(p);check(p.size()==length.size() && p.size()==fee.size());using Val=std::pair<U,int>;\n\
    \    std::vector<Val> down(t.n);std::vector<std::optional<Val>> up(t.n),out(t.n);\n\
    \    auto append=[](Val x,U d){x.first+=d;return x;};\n    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int\
    \ v=*it;down[v]={fee[v],v};for(int u:t.child[v])down[v]=std::max(down[v],append(down[u],length[u]));}\n\
    \    for(int v:t.order){std::optional<Val> first,second;int source=-1;\n     \
    \   auto offer=[&](Val x,int id){if(!first || x>*first){second=first;first=x;source=id;}else\
    \ if(!second || x>*second)second=x;};\n        if(up[v])offer(*up[v],-1);\n  \
    \      for(int u:t.child[v])offer(append(down[u],length[u]),u);\n        out[v]=first;offer({fee[v],v},-1);\n\
    \        for(int u:t.child[v])up[u]=append(source==u?*second:*first,length[u]);}\n\
    \    return out;\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/LargestOtherTownTripExpense.hpp
  requiredBy:
  - tests/sequence_transport/batch2_24.cpp
  - tests/sequence_transport/official2_24.cpp
  timestamp: '2026-12-27 17:29:11+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/LargestOtherTownTripExpense.hpp
layout: document
title: "\u81EA\u99C5\u4EE5\u5916\u3092\u76EE\u7684\u5730\u3068\u3057\u305F\u6700\u5927\
  \u65C5\u884C\u8CBB\u3092\u5168\u99C5\u304B\u3089\u6C42\u3081\u308B"
---

## 問題

距離付き木と駅別の訪問料に対し、各駅から別の駅を一つ訪ねるとき、行程距離と目的駅の訪問料を足した最大値とその駅を求める。

## API

`largest_other_town_trip_expense(parent,length,fee)`。`length[v]` は親からの非負辺長（根は無視）、`fee[v]` は訪問時だけ加わる非負料金。両者は 32 bit。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

まず各部分木で最も高い「下り距離 + 訪問料」を子から計算する。親からは、その子の枝を除く最良候補を渡す。同じ子に戻らないよう所属枝の異なる上位二候補を保持する。出発駅自身は最終回答に含めず、別の駅への引継ぎには含める。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/LargestOtherTownTripExpense.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto q=largest_other_town_trip_expense({-1,0,0},{0,2,5},{20,1,1});
    assert(q[0]->first==6 && q[1]->first==22 && q[2]->second==0);
}
~~~
{% endraw %}
