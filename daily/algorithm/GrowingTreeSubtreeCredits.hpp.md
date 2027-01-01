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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingTreeSubtreeCredits.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingTreeSubtreeCredits.hpp
  bundledCode: "#line 2 \"daily/algorithm/GrowingTreeSubtreeCredits.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingTreeSubtreeCredits.hpp.html\n\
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
    };\n}\n#line 4 \"daily/algorithm/GrowingTreeSubtreeCredits.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct GrowingTreeSubtreeCredits {\n    struct Event{int vertex;bool\
    \ birth;std::int32_t delta;\n        static Event leaf(int v){return {v,true,0};}\n\
    \        static Event add(int v,std::int32_t x){return {v,false,x};}};\n    static\
    \ std::vector<std::int64_t> balances(const std::vector<Event>& e){\n        int\
    \ q=transport_detail::size(e.size());std::vector<int> p{-1};\n        for(auto\
    \ x:e){transport_detail::check(x.vertex>=0&&std::size_t(x.vertex)<p.size());if(x.birth)p.push_back(x.vertex);}\n\
    \        transport_detail::Tree t(p);transport_detail::Preorder po(t);\n     \
    \   std::vector<std::int64_t> bit(p.size()+1),ans(p.size());int v=t.n;\n     \
    \   auto add=[&](int a,std::int64_t x){for(std::size_t j=std::size_t(a)+1;j<bit.size();j+=j&-j)bit[j]+=x;};\n\
    \        auto get=[&](int a){std::int64_t z=0;for(std::size_t j=std::size_t(po.first[a])+1;j;j-=j&-j)z+=bit[j];return\
    \ z;};\n        for(int j=q;j-->0;){auto x=e[j];if(x.birth){--v;ans[v]=get(v);}else{\n\
    \            add(po.first[x.vertex],x.delta);add(po.past[x.vertex],-std::int64_t(x.delta));}}\n\
    \        ans[0]=get(0);return ans;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingTreeSubtreeCredits.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingTreeSubtreeCredits.hpp.html\n\
    #include \"detail/TransportPreorder.hpp\"\n\nnamespace eez::daily {\nstruct GrowingTreeSubtreeCredits\
    \ {\n    struct Event{int vertex;bool birth;std::int32_t delta;\n        static\
    \ Event leaf(int v){return {v,true,0};}\n        static Event add(int v,std::int32_t\
    \ x){return {v,false,x};}};\n    static std::vector<std::int64_t> balances(const\
    \ std::vector<Event>& e){\n        int q=transport_detail::size(e.size());std::vector<int>\
    \ p{-1};\n        for(auto x:e){transport_detail::check(x.vertex>=0&&std::size_t(x.vertex)<p.size());if(x.birth)p.push_back(x.vertex);}\n\
    \        transport_detail::Tree t(p);transport_detail::Preorder po(t);\n     \
    \   std::vector<std::int64_t> bit(p.size()+1),ans(p.size());int v=t.n;\n     \
    \   auto add=[&](int a,std::int64_t x){for(std::size_t j=std::size_t(a)+1;j<bit.size();j+=j&-j)bit[j]+=x;};\n\
    \        auto get=[&](int a){std::int64_t z=0;for(std::size_t j=std::size_t(po.first[a])+1;j;j-=j&-j)z+=bit[j];return\
    \ z;};\n        for(int j=q;j-->0;){auto x=e[j];if(x.birth){--v;ans[v]=get(v);}else{\n\
    \            add(po.first[x.vertex],x.delta);add(po.past[x.vertex],-std::int64_t(x.delta));}}\n\
    \        ans[0]=get(0);return ans;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/GrowingTreeSubtreeCredits.hpp
  requiredBy:
  - tests/sequence_transport/batch2_41.cpp
  - tests/sequence_transport/official2_41.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GrowingTreeSubtreeCredits.hpp
layout: document
title: "\u6728\u306E\u8449\u8FFD\u52A0\u3068\u73FE\u6642\u70B9\u306E\u90E8\u5206\u6728\
  \u52A0\u7B97\u306E\u5168\u64CD\u4F5C\u5F8C\u306E\u9802\u70B9\u5024"
---

## 問題

初期は一駅。新駅を葉として加えるか、指定駅の現時点の部分木に得点を配る。全操作後の各駅の得点を求める。

## API

`balances(events)`。最初は駅 0。`Event::leaf(v)` は新しい子、`Event::add(v,x)` は現時点の部分木に加算。

## 計算量

時間 $O(N+Q\log N)$（$N=1$ なら $O(Q)$）、空間 $O(N+Q)$。

## なぜ正しいか

最終の木で部分木を区間に写し、逆順に操作を読む。駅の誕生を読む瞬間にその位置で加算総額を調べると、その駅の新設後に配られた分だけを含む。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GrowingTreeSubtreeCredits.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    using G=GrowingTreeSubtreeCredits;
    using E=G::Event;
    assert((G::balances({E::add(0,3),E::leaf(0),E::add(0,-1)})==std::vector<std::int64_t>{2,-1}));
}
~~~
{% endraw %}
