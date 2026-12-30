---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportPreorder.hpp
    title: daily/algorithm/detail/TransportPreorder.hpp
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportRootIndex.hpp
    title: daily/algorithm/detail/TransportRootIndex.hpp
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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/ConditionalTreeCycleLength.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConditionalTreeCycleLength.hpp
  bundledCode: "#line 2 \"daily/algorithm/ConditionalTreeCycleLength.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/ConditionalTreeCycleLength.hpp.html\n\
    #line 2 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportRootIndex.hpp.html\n\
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
    };\n}\n#line 4 \"daily/algorithm/detail/TransportRootIndex.hpp\"\n#include <bit>\n\
    \nnamespace eez::daily::transport_detail {\n// Rooted order, subtree intervals,\
    \ LCA and upward jumps in a single index.\nstruct RootIndex {\n    Tree tree;Preorder\
    \ po;std::vector<std::vector<int>> up;\n    explicit RootIndex(std::span<const\
    \ int> p):tree(p),po(tree){\n        up.emplace_back(p.begin(),p.end());up[0][tree.root]=tree.root;\n\
    \        for(int j=1;j<static_cast<int>(std::bit_width(unsigned(tree.n)));++j){\n\
    \            const auto& prev=up.back();std::vector<int> a(tree.n);\n        \
    \    for(int i=0;i<tree.n;++i)a[i]=prev[prev[i]];\n            up.push_back(std::move(a));\n\
    \        }\n    }\n    int jump(int u,int k)const{for(int j=0;k;++j,k>>=1)if(k&1)u=up[j][u];return\
    \ u;}\n    int lca(int a,int b)const{if(po.contains(a,b))return a;if(po.contains(b,a))return\
    \ b;\n        for(int i=size(up.size());i-->0;)if(!po.contains(up[i][a],b))a=up[i][a];\n\
    \        return up[0][a];}\n    int distance(int a,int b)const{int p=lca(a,b);return\
    \ (tree.depth[a]-tree.depth[p])+(tree.depth[b]-tree.depth[p]);}\n};\n} // namespace\
    \ eez::daily::transport_detail\n#line 4 \"daily/algorithm/ConditionalTreeCycleLength.hpp\"\
    \n\nnamespace eez::daily {\nclass ConditionalTreeCycleLength {\n    transport_detail::RootIndex\
    \ t_;std::vector<int> size_;std::vector<std::int64_t> down_,all_;\n    long double\
    \ side(int u,int v)const{int n=t_.tree.n;if(!t_.po.contains(u,v))return static_cast<long\
    \ double>(down_[u])/size_[u];\n        int c=t_.jump(v,t_.tree.depth[v]-t_.tree.depth[u]-1);return\
    \ static_cast<long double>(all_[u]-down_[c]-size_[c])/(n-size_[c]);}\npublic:\n\
    \    explicit ConditionalTreeCycleLength(std::span<const int> p):t_(p),size_(p.size(),1),down_(p.size()),all_(p.size()){\n\
    \        for(auto it=t_.tree.order.rbegin();it!=t_.tree.order.rend();++it){int\
    \ u=*it;if(p[u]>=0){size_[p[u]]+=size_[u];down_[p[u]]+=down_[u]+size_[u];}}\n\
    \        all_[t_.tree.root]=down_[t_.tree.root];for(int u:t_.tree.order)if(p[u]>=0)all_[u]=all_[p[u]]+t_.tree.n-2LL*size_[u];}\n\
    \    long double expected(int u,int v)const{int n=t_.tree.n;transport_detail::check(u>=0&&u<n&&v>=0&&v<n&&u!=v);\n\
    \        return 1.0L+t_.distance(u,v)+side(u,v)+side(v,u);}\n};\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConditionalTreeCycleLength.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/ConditionalTreeCycleLength.hpp.html\n\
    #include \"detail/TransportRootIndex.hpp\"\n\nnamespace eez::daily {\nclass ConditionalTreeCycleLength\
    \ {\n    transport_detail::RootIndex t_;std::vector<int> size_;std::vector<std::int64_t>\
    \ down_,all_;\n    long double side(int u,int v)const{int n=t_.tree.n;if(!t_.po.contains(u,v))return\
    \ static_cast<long double>(down_[u])/size_[u];\n        int c=t_.jump(v,t_.tree.depth[v]-t_.tree.depth[u]-1);return\
    \ static_cast<long double>(all_[u]-down_[c]-size_[c])/(n-size_[c]);}\npublic:\n\
    \    explicit ConditionalTreeCycleLength(std::span<const int> p):t_(p),size_(p.size(),1),down_(p.size()),all_(p.size()){\n\
    \        for(auto it=t_.tree.order.rbegin();it!=t_.tree.order.rend();++it){int\
    \ u=*it;if(p[u]>=0){size_[p[u]]+=size_[u];down_[p[u]]+=down_[u]+size_[u];}}\n\
    \        all_[t_.tree.root]=down_[t_.tree.root];for(int u:t_.tree.order)if(p[u]>=0)all_[u]=all_[p[u]]+t_.tree.n-2LL*size_[u];}\n\
    \    long double expected(int u,int v)const{int n=t_.tree.n;transport_detail::check(u>=0&&u<n&&v>=0&&v<n&&u!=v);\n\
    \        return 1.0L+t_.distance(u,v)+side(u,v)+side(v,u);}\n};\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportRootIndex.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/ConditionalTreeCycleLength.hpp
  requiredBy:
  - tests/sequence_transport/official2_35.cpp
  - tests/sequence_transport/batch2_35.cpp
  timestamp: '2026-12-28 17:18:14+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/ConditionalTreeCycleLength.hpp
layout: document
title: "\u6728\u3078\u306E\u4E00\u69D8\u8FBA\u8FFD\u52A0\u3067\u6307\u5B9A\u4E8C\u9802\
  \u70B9\u3092\u542B\u3080\u6761\u4EF6\u4ED8\u304D\u9589\u8DEF\u9577\u671F\u5F85\u5024"
---

## 問題

木に異なる二駅を一様に選んで一辺を追加する。指定した二駅が新しい閉路の両方に含まれると分かっているとき、その閉路長の期待値を求める。

## API

`ConditionalTreeCycleLength(parent)` で構築。`expected(u,v)` は相異なる二駅についての `long double` の平均。追加辺は元の辺と平行でも可（長さ二の閉路と数える）。

## 計算量

構築時間・空間 $O(N\log N)$、一照会 $O(\log N)$。

## なぜ正しいか

$u,v$ が同時に閉路上にあるには、新辺の両端が $u\to v$ パスの両端の外側に一つずつあることが必要十分。条件付きでは両側の候補は独立一様。閉路長は $1+d(u,v)$ と両端から候補までの距離の和になる。部分木サイズ・距離和と全方向の距離和を前計算し、最初の一辺側を引いて両側の平均を得る。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/ConditionalTreeCycleLength.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<int> p{-1,0,1};ConditionalTreeCycleLength t(p);
    assert(t.expected(0,2)==3.0L && t.expected(0,1)==2.5L);
}
~~~
{% endraw %}
