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
    - https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp
  bundledCode: "#line 2 \"daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp\"\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp.html\n\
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
    \ eez::daily::transport_detail\n#line 4 \"daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp\"\
    \n\nnamespace eez::daily {\nstruct GrowingTreeDoubleCentroidDeficit {\n    static\
    \ std::vector<int> extra(const std::vector<int>& p){\n        transport_detail::RootIndex\
    \ q(p);int n=q.tree.n;transport_detail::check(p[0]==-1);\n        std::vector<int>\
    \ bit(p.size()+1),out(n);int center=0,largest=0;\n        auto put=[&](int v){for(std::size_t\
    \ j=std::size_t(q.po.first[v])+1;j<bit.size();j+=j&-j)++bit[j];};\n        auto\
    \ pref=[&](std::size_t j){int sum=0;for(;j;j-=j&-j)sum+=bit[j];return sum;};\n\
    \        auto size=[&](int v){return pref(q.po.past[v])-pref(q.po.first[v]);};\n\
    \        put(0);out[0]=1;\n        for(int v=1;v<n;++v){transport_detail::check(p[v]>=0&&p[v]<v);put(v);int\
    \ count=v+1,next,side;\n            if(q.po.contains(center,v)){next=q.jump(v,q.tree.depth[v]-q.tree.depth[center]-1);side=size(next);}\n\
    \            else {next=p[center];side=count-size(center);}\n            largest=std::max(largest,side);if(side>count/2){center=next;largest=count-side;}out[v]=count-2*largest;}\n\
    \        return out;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp.html\n\
    #include \"detail/TransportRootIndex.hpp\"\n\nnamespace eez::daily {\nstruct GrowingTreeDoubleCentroidDeficit\
    \ {\n    static std::vector<int> extra(const std::vector<int>& p){\n        transport_detail::RootIndex\
    \ q(p);int n=q.tree.n;transport_detail::check(p[0]==-1);\n        std::vector<int>\
    \ bit(p.size()+1),out(n);int center=0,largest=0;\n        auto put=[&](int v){for(std::size_t\
    \ j=std::size_t(q.po.first[v])+1;j<bit.size();j+=j&-j)++bit[j];};\n        auto\
    \ pref=[&](std::size_t j){int sum=0;for(;j;j-=j&-j)sum+=bit[j];return sum;};\n\
    \        auto size=[&](int v){return pref(q.po.past[v])-pref(q.po.first[v]);};\n\
    \        put(0);out[0]=1;\n        for(int v=1;v<n;++v){transport_detail::check(p[v]>=0&&p[v]<v);put(v);int\
    \ count=v+1,next,side;\n            if(q.po.contains(center,v)){next=q.jump(v,q.tree.depth[v]-q.tree.depth[center]-1);side=size(next);}\n\
    \            else {next=p[center];side=count-size(center);}\n            largest=std::max(largest,side);if(side>count/2){center=next;largest=count-side;}out[v]=count-2*largest;}\n\
    \        return out;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportRootIndex.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp
  requiredBy:
  - tests/sequence_transport/official2_41.cpp
  - tests/sequence_transport/batch2_41.cpp
  timestamp: '2026-12-28 17:56:05+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp
layout: document
title: "\u8449\u8FFD\u52A0\u306E\u5404\u6642\u70B9\u3067\u6728\u304C\u4E8C\u91CD\u5FC3\
  \u3092\u6301\u3064\u305F\u3081\u306B\u5FC5\u8981\u306A\u6700\u5C11\u8FFD\u52A0\u9802\
  \u70B9\u6570"
---

## 問題

指定の親へ葉を増やして木を建築する。各段階で、重心を二つ持つ木にするための更なる最少増設数を求める。

## API

`extra(parent)`。頂点は新設順、根の番号は 0、非根の親は自身より小さい。単頂点段階も含む。

## 計算量

時間・空間 $O(N\log N)$。

## なぜ正しいか

二重心なら一本の辺で木を二等分できる。最も均等に近い辺は重心に接し、そこからの最大成分が $b$ 点なら小さい側に $n-2b$ 駅を足せばよい。葉を一つ加えた時に増えるのは一成分。そのサイズが過半数になる場合のみ、重心をその隣へ動かす。動いた直後の最大成分は元への方向。完成木上の部分木サイズを DFS 区間で追跡する。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/GrowingTreeDoubleCentroidDeficit.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    assert((GrowingTreeDoubleCentroidDeficit::extra({-1,0,0,0})==std::vector<int>{1,0,1,2}));
}
~~~
{% endraw %}
