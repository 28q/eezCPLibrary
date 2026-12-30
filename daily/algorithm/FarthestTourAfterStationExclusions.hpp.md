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
    path: tests/sequence_transport/batch2_28.cpp
    title: tests/sequence_transport/batch2_28.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_28.cpp
    title: tests/sequence_transport/official2_28.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/FarthestTourAfterStationExclusions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FarthestTourAfterStationExclusions.hpp
  bundledCode: "#line 2 \"daily/algorithm/FarthestTourAfterStationExclusions.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/FarthestTourAfterStationExclusions.hpp.html\n\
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
    \ eez::daily::transport_detail\n#line 4 \"daily/algorithm/FarthestTourAfterStationExclusions.hpp\"\
    \n#include <array>\n#line 6 \"daily/algorithm/FarthestTourAfterStationExclusions.hpp\"\
    \n\nnamespace eez::daily {\nclass FarthestTourAfterStationExclusions {\n    using\
    \ End=std::pair<int,int>;transport_detail::RootIndex idx;std::size_t base=1;std::vector<End>\
    \ tree;\n    End combine(End a,End b)const{if(a.first<0)return b;if(b.first<0)return\
    \ a;End best=a;int d=idx.distance(a.first,a.second);\n        auto test=[&](int\
    \ x,int y){int h=idx.distance(x,y);if(h>d){best={x,y};d=h;}};\n        test(b.first,b.second);for(int\
    \ x:{a.first,a.second})for(int y:{b.first,b.second})test(x,y);return best;}\n\
    \    End range(int l,int r)const{End a{-1,-1};for(std::size_t x=base+l,y=base+r;x<y;x>>=1,y>>=1){\n\
    \        if(x&1)a=combine(a,tree[x++]);\n        if(y&1)a=combine(a,tree[--y]);}return\
    \ a;}\npublic:\n    struct Result{int distance,station;};\n    explicit FarthestTourAfterStationExclusions(std::span<const\
    \ int> p):idx(p){\n        while(base<p.size())base*=2;\n        tree.assign(2*base,{-1,-1});for(int\
    \ i=0;i<idx.tree.n;++i)tree[base+i]={idx.po.at[i],idx.po.at[i]};\n        for(std::size_t\
    \ i=base;i-->1;)tree[i]=combine(tree[2*i],tree[2*i+1]);}\n    Result query(int\
    \ s,std::span<const int> blocked)const{\n        using namespace transport_detail;int\
    \ n=idx.tree.n,cut=-1;check(0<=s&&s<n);\n        for(int u:blocked){check(0<=u&&u<n&&u!=s);if(idx.po.contains(u,s)&&(cut<0||idx.tree.depth[cut]<idx.tree.depth[u]))cut=u;}\n\
    \        int root=cut<0?idx.tree.root:idx.jump(s,idx.tree.depth[s]-idx.tree.depth[cut]-1),lo=idx.po.first[root],hi=idx.po.past[root];\n\
    \        std::vector<End> skip;for(int u:blocked)if(idx.po.contains(root,u))skip.emplace_back(idx.po.first[u],idx.po.past[u]);\n\
    \        std::sort(skip.begin(),skip.end());End e{-1,-1};\n        for(auto [a,b]:skip){if(a>lo)e=combine(e,range(lo,a));lo=std::max(lo,b);}\n\
    \        if(lo<hi)e=combine(e,range(lo,hi));\n        int x=idx.distance(s,e.first),y=idx.distance(s,e.second);return\
    \ x>=y?Result{x,e.first}:Result{y,e.second};\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FarthestTourAfterStationExclusions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/FarthestTourAfterStationExclusions.hpp.html\n\
    #include \"detail/TransportRootIndex.hpp\"\n#include <array>\n#include <utility>\n\
    \nnamespace eez::daily {\nclass FarthestTourAfterStationExclusions {\n    using\
    \ End=std::pair<int,int>;transport_detail::RootIndex idx;std::size_t base=1;std::vector<End>\
    \ tree;\n    End combine(End a,End b)const{if(a.first<0)return b;if(b.first<0)return\
    \ a;End best=a;int d=idx.distance(a.first,a.second);\n        auto test=[&](int\
    \ x,int y){int h=idx.distance(x,y);if(h>d){best={x,y};d=h;}};\n        test(b.first,b.second);for(int\
    \ x:{a.first,a.second})for(int y:{b.first,b.second})test(x,y);return best;}\n\
    \    End range(int l,int r)const{End a{-1,-1};for(std::size_t x=base+l,y=base+r;x<y;x>>=1,y>>=1){\n\
    \        if(x&1)a=combine(a,tree[x++]);\n        if(y&1)a=combine(a,tree[--y]);}return\
    \ a;}\npublic:\n    struct Result{int distance,station;};\n    explicit FarthestTourAfterStationExclusions(std::span<const\
    \ int> p):idx(p){\n        while(base<p.size())base*=2;\n        tree.assign(2*base,{-1,-1});for(int\
    \ i=0;i<idx.tree.n;++i)tree[base+i]={idx.po.at[i],idx.po.at[i]};\n        for(std::size_t\
    \ i=base;i-->1;)tree[i]=combine(tree[2*i],tree[2*i+1]);}\n    Result query(int\
    \ s,std::span<const int> blocked)const{\n        using namespace transport_detail;int\
    \ n=idx.tree.n,cut=-1;check(0<=s&&s<n);\n        for(int u:blocked){check(0<=u&&u<n&&u!=s);if(idx.po.contains(u,s)&&(cut<0||idx.tree.depth[cut]<idx.tree.depth[u]))cut=u;}\n\
    \        int root=cut<0?idx.tree.root:idx.jump(s,idx.tree.depth[s]-idx.tree.depth[cut]-1),lo=idx.po.first[root],hi=idx.po.past[root];\n\
    \        std::vector<End> skip;for(int u:blocked)if(idx.po.contains(root,u))skip.emplace_back(idx.po.first[u],idx.po.past[u]);\n\
    \        std::sort(skip.begin(),skip.end());End e{-1,-1};\n        for(auto [a,b]:skip){if(a>lo)e=combine(e,range(lo,a));lo=std::max(lo,b);}\n\
    \        if(lo<hi)e=combine(e,range(lo,hi));\n        int x=idx.distance(s,e.first),y=idx.distance(s,e.second);return\
    \ x>=y?Result{x,e.first}:Result{y,e.second};\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/algorithm/detail/TransportRootIndex.hpp
  - daily/algorithm/detail/TransportPreorder.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/FarthestTourAfterStationExclusions.hpp
  requiredBy:
  - tests/sequence_transport/batch2_28.cpp
  - tests/sequence_transport/official2_28.cpp
  timestamp: '2026-12-27 18:00:57+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/FarthestTourAfterStationExclusions.hpp
layout: document
title: "\u6728\u3067\u6307\u5B9A\u9802\u70B9\u96C6\u5408\u3092\u9664\u5916\u3057\u305F\
  \u6700\u9060\u9802\u70B9\u8DDD\u96E2\u30AF\u30A8\u30EA"
---

## 問題

木の各照会で指定した駅群を一時閉鎖する。閉鎖されない出発駅から到達可能な駅までの最長距離とその終点を返す。

## API

`FarthestTourAfterStationExclusions(parent)` を一度構築。`query(s, blocked)` は `Result{distance,station}` を返す。駅は 0 始まり。出発駅の閉鎖は例外、重複閉鎖は可。各照会の終了時に閉鎖は解除される。

## 計算量

構築 $O(N\log N)$ 時間・空間。閉鎖駅 $K$ 個の照会は $O((K+1)\log^2 N+K\log(K+1))$ 時間、作業空間 $O(K)$。

## なぜ正しいか

出発駅の閉鎖祖先があれば一番深いものを選び、その直下の出発駅側部分木に範囲を限る。残る閉鎖点の部分木区間を除いた DFS 区間から到達可能な駅が得られる。任意の駅集合に対してその直径の両端のどちらかが出発駅から最遠であり、集合の併合後の直径も二組の端点から求まる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/FarthestTourAfterStationExclusions.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    FarthestTourAfterStationExclusions f(std::vector<int>{-1,0,1,1,0});
    assert(f.query(2,std::vector<int>{1}).distance==0);
    assert(f.query(3,std::vector<int>{4}).distance==2);
}
~~~
{% endraw %}
