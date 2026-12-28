---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_43.cpp
    title: tests/sequence_transport/batch2_43.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_43.cpp
    title: tests/sequence_transport/official2_43.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp
  bundledCode: "#line 2 \"daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportPreorder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportPreorder.hpp.html\n\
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
    \        }\n        check(order.size()==p.size());\n    }\n};\n}\n#line 4 \"daily/algorithm/detail/TransportPreorder.hpp\"\
    \n#include <utility>\nnamespace eez::daily::transport_detail {\nstruct Preorder{\n\
    \    std::vector<int> first,past,at;\n    explicit Preorder(const Tree& t):first(t.n),past(t.n){\n\
    \        std::vector<std::pair<int,bool>> stack{{t.root,false}};while(!stack.empty()){auto[v,exit]=stack.back();stack.pop_back();\n\
    \            if(exit){past[v]=static_cast<int>(at.size());continue;}first[v]=static_cast<int>(at.size());at.push_back(v);stack.emplace_back(v,true);\n\
    \            for(auto it=t.child[v].rbegin();it!=t.child[v].rend();++it)stack.emplace_back(*it,false);}\n\
    \    }\n    bool contains(int a,int b) const{return first[a]<=first[b] && first[b]<past[a];}\n\
    };\n}\n#line 4 \"daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct MinimumWidthLeafSubtreeIntervals {\n    static std::vector<std::pair<int,int>>\
    \ assign(const std::vector<int>& p){\n        transport_detail::Tree t(p);transport_detail::Preorder\
    \ e(t);int count=0;std::vector<std::pair<int,int>> a(t.n);\n        for(int v:e.at)if(t.child[v].empty()){++count;a[v]={count,count};}\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(!t.child[v].empty())a[v]={a[t.child[v].front()].first,a[t.child[v].back()].second};}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n\nnamespace eez::daily {\nstruct MinimumWidthLeafSubtreeIntervals\
    \ {\n    static std::vector<std::pair<int,int>> assign(const std::vector<int>&\
    \ p){\n        transport_detail::Tree t(p);transport_detail::Preorder e(t);int\
    \ count=0;std::vector<std::pair<int,int>> a(t.n);\n        for(int v:e.at)if(t.child[v].empty()){++count;a[v]={count,count};}\n\
    \        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(!t.child[v].empty())a[v]={a[t.child[v].front()].first,a[t.child[v].back()].second};}\n\
    \        return a;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp
  requiredBy:
  - tests/sequence_transport/batch2_43.cpp
  - tests/sequence_transport/official2_43.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp
layout: document
title: "\u5168\u3066\u306E\u90E8\u5206\u6728\u3092\u6700\u5C0F\u306E\u5EA7\u6A19\u5E45\
  \u3067\u533A\u9593\u8868\u793A\u3059\u308B"
---

## 問題

根付き木の祖先子孫には包含、異なる枝には交わらない整数区間を割り当てる。使う最大整数を最小化した区間を構成する。

## API

`assign(parent)`。各頂点について 1 始まり整数の閉区間を返す。長さ1の鎖部では親子の区間が等しくてもよい。

## 計算量

時間・空間 $O(N)$。

## なぜ正しいか

互いに異なる葉は必ず互いに素な区間を必要とするので、少なくとも葉数個の座標が必要。DFS 順の葉に連番を付けると、各部分木の葉は連続する。最小と最大をその区間にすれば下限を達成する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/MinimumWidthLeafSubtreeIntervals.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    auto a=MinimumWidthLeafSubtreeIntervals::assign({-1,0,0,1});
    assert(a[0].first==1 && a[0].second==2 && a[1]==a[3]);
}
~~~
{% endraw %}
