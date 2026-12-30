---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/algorithm/detail/TransportTree.hpp
    title: daily/algorithm/detail/TransportTree.hpp
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_02.cpp
    title: tests/sequence_transport/batch2_02.cpp
  - icon: ':warning:'
    path: tests/sequence_transport/official2_02.cpp
    title: tests/sequence_transport/official2_02.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/SignedTreeItinerary.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedTreeItinerary.hpp
  bundledCode: "#line 2 \"daily/algorithm/SignedTreeItinerary.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedTreeItinerary.hpp.html\n\
    #line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#include <cstddef>\n#include <limits>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \nclass HeavyLightDecomposition {\npublic:\n    struct Segment { int l,r; bool\
    \ reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
    \    void check(int v) const {\n        if(v<0 || v>=size()) throw std::out_of_range(\"\
    tree vertex\");\n    }\n\npublic:\n    HeavyLightDecomposition(int n,std::span<const\
    \ std::pair<int,int>> edges,int root=0) {\n        if(n<0 || edges.size()!=(n==0?0:std::size_t(n-1))\
    \ ||\n           root<0 || (n ? root>=n : root!=0))\n            throw std::invalid_argument(\"\
    invalid tree size or root\");\n        if(!n) return;\n        std::vector<std::vector<int>>\
    \ graph(n);\n        for(auto [u,v]:edges) {\n            if(u<0 || u>=n || v<0\
    \ || v>=n || u==v)\n                throw std::invalid_argument(\"invalid tree\
    \ edge\");\n            graph[u].push_back(v); graph[v].push_back(u);\n      \
    \  }\n        par.assign(n,-2);\n        dep.resize(n);\n        par[root]=-1;\n\
    \        std::vector<int> order{root};\n        for(std::size_t i=0;i<order.size();++i)\
    \ {\n            int u=order[i];\n            for(int v:graph[u]) if(v!=par[u])\
    \ {\n                if(par[v]!=-2) throw std::invalid_argument(\"tree has a cycle\"\
    );\n                par[v]=u;\n                dep[v]=dep[u]+1;\n            \
    \    order.push_back(v);\n            }\n        }\n        if(int(order.size())!=n)\
    \ throw std::invalid_argument(\"tree disconnected\");\n        sub.assign(n,1);\n\
    \        std::vector<int> heavy(n,-1);\n        for(int i=n;i-- > 0;) {\n    \
    \        int u=order[i],p=par[u];\n            if(p==-1) continue;\n         \
    \   sub[p]+=sub[u];\n            if(heavy[p]==-1 || sub[heavy[p]]<sub[u]) heavy[p]=u;\n\
    \        }\n        head.resize(n); pos.resize(n);\n        vertex.reserve(n);\n\
    \        std::vector<int> pending{root};\n        while(!pending.empty()) {\n\
    \            int h=pending.back();\n            pending.pop_back();\n        \
    \    for(int u=h;u!=-1;u=heavy[u]) {\n                head[u]=h;\n           \
    \     pos[u]=int(vertex.size());\n                vertex.push_back(u);\n     \
    \           // LIFO: deeper light subtrees must precede higher siblings.\n   \
    \             for(int v:graph[u]) if(par[v]==u && v!=heavy[u]) pending.push_back(v);\n\
    \            }\n        }\n    }\n\n    int size() const { return int(vertex.size());\
    \ }\n    int position(int v) const { check(v); return pos[v]; }\n    int vertex_at(int\
    \ i) const { return vertex.at(i); }\n    int parent(int v) const { check(v); return\
    \ par[v]; }\n    int depth(int v) const { check(v); return dep[v]; }\n\n    int\
    \ lca(int u,int v) const {\n        check(u); check(v);\n        while(head[u]!=head[v])\
    \ {\n            if(dep[head[u]]<dep[head[v]]) std::swap(u,v);\n            u=par[head[u]];\n\
    \        }\n        return dep[u]<dep[v]?u:v;\n    }\n    // k = 0 gives v; -1\
    \ if the requested ancestor doesn't exist.\n    int ancestor(int v,int k) const\
    \ {\n        check(v);\n        if(k<0) throw std::out_of_range(\"negative ancestor\
    \ level\");\n        if(k>dep[v]) return -1;\n        while(k>dep[v]-dep[head[v]])\
    \ {\n            k-=dep[v]-dep[head[v]]+1;\n            v=par[head[v]];\n    \
    \    }\n        return vertex[pos[v]-k];\n    }\n    // k = 0 gives u, -1 when\
    \ beyond v along the directed path u -> v.\n    int kth_on_path(int u,int v,int\
    \ k) const {\n        if(k<0) throw std::out_of_range(\"negative path index\"\
    );\n        const int a=lca(u,v),left=dep[u]-dep[a],right=dep[v]-dep[a];\n   \
    \     if(k>left+right) return -1;\n        return k<=left ? ancestor(u,k) : ancestor(v,left+right-k);\n\
    \    }\n    std::pair<int,int> subtree(int v) const {\n        check(v);\n   \
    \     return {pos[v],pos[v]+sub[v]};\n    }\n\n    // Emit disjoint pieces in\
    \ u -> v order. If edges=true, each position\n    // refers to the edge joining\
    \ a vertex to its canonical parent.\n    template<class Emit>\n    void for_each_path(int\
    \ u,int v,Emit emit,bool edges=false) const {\n        check(u); check(v);\n \
    \       std::array<Segment,std::numeric_limits<unsigned>::digits> tail;\n    \
    \    std::size_t count=0;\n        while(head[u]!=head[v]) {\n            if(dep[head[u]]>=dep[head[v]])\
    \ {\n                emit(Segment{pos[head[u]],pos[u]+1,true});\n            \
    \    u=par[head[u]];\n            } else {\n                tail[count++]={pos[head[v]],pos[v]+1,false};\n\
    \                v=par[head[v]];\n            }\n        }\n        if(pos[u]<=pos[v])\
    \ {\n            int l=pos[u]+int(edges);\n            if(l<=pos[v]) emit(Segment{l,pos[v]+1,false});\n\
    \        } else {\n            int l=pos[v]+int(edges);\n            if(l<=pos[u])\
    \ emit(Segment{l,pos[u]+1,true});\n        }\n        while(count) emit(tail[--count]);\n\
    \    }\n\n    // Emit at most two disjoint half-open intervals in canonical positions.\n\
    \    template<class Emit>\n    void for_each_rerooted_subtree(int v,int root,Emit\
    \ emit) const {\n        check(v); check(root);\n        auto [l,r]=subtree(v);\n\
    \        if(v==root) emit(0,size());\n        else if(pos[root]<l || pos[root]>=r)\
    \ emit(l,r);\n        else {\n            auto [a,b]=subtree(ancestor(root,dep[root]-dep[v]-1));\n\
    \            if(a>0) emit(0,a);\n            if(b<size()) emit(b,size());\n  \
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/algorithm/detail/TransportTree.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportTree.hpp.html\n\
    #include <algorithm>\n#include <cstdint>\n#line 9 \"daily/algorithm/detail/TransportTree.hpp\"\
    \n\nnamespace eez::daily::transport_detail {\nusing U = std::uint64_t;\ninline\
    \ U add(U a,U b) {\n    if (b>std::numeric_limits<U>::max()-a) throw std::overflow_error(\"\
    transport total\");\n    return a+b;\n}\ninline int size(std::size_t n) {\n  \
    \  if (n>static_cast<std::size_t>(std::numeric_limits<int>::max())) throw std::length_error(\"\
    transport size\");\n    return static_cast<int>(n);\n}\ninline void check(bool\
    \ ok) { if (!ok) throw std::invalid_argument(\"invalid transport input\"); }\n\
    inline void bits(std::span<const int> a) { for(int x:a) check(x==0 || x==1); }\n\
    struct Tree {\n    int root=-1,n;\n    std::vector<std::vector<int>> child;\n\
    \    std::vector<int> order,depth;\n    explicit Tree(std::span<const int> p):n(size(p.size())),child(n),depth(n)\
    \ {\n        for(int v=0;v<n;++v) {\n            if(p[v]==-1) {check(root==-1);root=v;}\n\
    \            else {check(0<=p[v] && p[v]<n && v!=p[v]);child[p[v]].push_back(v);}\n\
    \        }\n        check(root>=0); order.push_back(root);\n        for(std::size_t\
    \ i=0;i<order.size();++i) for(int u:child[order[i]]) {\n            depth[u]=depth[order[i]]+1;\
    \ order.push_back(u);\n        }\n        check(order.size()==p.size());\n   \
    \ }\n};\n}\n#line 5 \"daily/algorithm/SignedTreeItinerary.hpp\"\n\nnamespace eez::daily\
    \ {\ninline std::uint32_t signed_tree_itinerary(const HeavyLightDecomposition&\
    \ tree,std::span<const int> stops,\n                 std::int64_t target,std::uint32_t\
    \ mod,std::size_t max_target){\n    using namespace transport_detail;size(stops.size());check(mod!=0);\n\
    \    int n=tree.size();std::vector<std::int64_t> count(n);\n    for(int v:stops)check(v>=0&&v<n);\n\
    \    for(std::size_t i=1;i<stops.size();++i){int a=stops[i-1],b=stops[i],p=tree.lca(a,b);\n\
    \        ++count[a];++count[b];count[p]-=2;}\n    U total=0;\n    for(int j=n;j-->1;){int\
    \ v=tree.vertex_at(j);total+=static_cast<U>(count[v]);count[tree.parent(v)]+=count[v];}\n\
    \    U k=target>=0?U(target):U(-(target+1))+1;\n    if(k>total||(total-k)%2)return\
    \ 0;\n    U half=(total-k)/2;\n    if(half>max_target||half>=std::vector<std::uint32_t>().max_size())throw\
    \ std::length_error(\"tree route target\");\n    auto h=static_cast<std::size_t>(half);\n\
    \    std::vector<std::uint32_t> d(h+1);d[0]=1%mod;\n    for(int j=1;j<n;++j){\n\
    \        U w=static_cast<U>(count[tree.vertex_at(j)]);if(w>h)continue;\n     \
    \   for(std::size_t v=h+1;v-->static_cast<std::size_t>(w);)\n            d[v]=(U(d[v])+d[v-static_cast<std::size_t>(w)])%mod;\n\
    \    }return d[h];\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedTreeItinerary.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/SignedTreeItinerary.hpp.html\n\
    #include \"../tree/HeavyLightDecomposition.hpp\"\n#include \"detail/TransportTree.hpp\"\
    \n\nnamespace eez::daily {\ninline std::uint32_t signed_tree_itinerary(const HeavyLightDecomposition&\
    \ tree,std::span<const int> stops,\n                 std::int64_t target,std::uint32_t\
    \ mod,std::size_t max_target){\n    using namespace transport_detail;size(stops.size());check(mod!=0);\n\
    \    int n=tree.size();std::vector<std::int64_t> count(n);\n    for(int v:stops)check(v>=0&&v<n);\n\
    \    for(std::size_t i=1;i<stops.size();++i){int a=stops[i-1],b=stops[i],p=tree.lca(a,b);\n\
    \        ++count[a];++count[b];count[p]-=2;}\n    U total=0;\n    for(int j=n;j-->1;){int\
    \ v=tree.vertex_at(j);total+=static_cast<U>(count[v]);count[tree.parent(v)]+=count[v];}\n\
    \    U k=target>=0?U(target):U(-(target+1))+1;\n    if(k>total||(total-k)%2)return\
    \ 0;\n    U half=(total-k)/2;\n    if(half>max_target||half>=std::vector<std::uint32_t>().max_size())throw\
    \ std::length_error(\"tree route target\");\n    auto h=static_cast<std::size_t>(half);\n\
    \    std::vector<std::uint32_t> d(h+1);d[0]=1%mod;\n    for(int j=1;j<n;++j){\n\
    \        U w=static_cast<U>(count[tree.vertex_at(j)]);if(w>h)continue;\n     \
    \   for(std::size_t v=h+1;v-->static_cast<std::size_t>(w);)\n            d[v]=(U(d[v])+d[v-static_cast<std::size_t>(w)])%mod;\n\
    \    }return d[h];\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/algorithm/detail/TransportTree.hpp
  isVerificationFile: false
  path: daily/algorithm/SignedTreeItinerary.hpp
  requiredBy:
  - tests/sequence_transport/batch2_02.cpp
  - tests/sequence_transport/official2_02.cpp
  timestamp: '2026-12-27 02:25:53+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/SignedTreeItinerary.hpp
layout: document
title: "\u6728\u306E\u6307\u5B9A\u7D4C\u8DEF\u5217\u306E\u8FBA\u901A\u904E\u983B\u5EA6\
  \u306E\u7B26\u53F7\u4ED8\u304D\u7DCF\u548C\u306E\u6570\u3048\u4E0A\u3052"
---

## 問題

木の辺を赤・青に塗り、与えられた順番に地点間を木の単純路で移動する。赤辺と青辺の累積通過回数の差が目標値になる辺の彩色数を求める。

## API

`signed_tree_itinerary(tree,stops,target,mod,max_target)`。`tree` は前処理済みの `HeavyLightDecomposition`。空経路・未使用辺を許す。法は正の32ビット、DP の片側総和が `max_target` を超えれば `length_error`（不能とはしない）。

## 計算量

地点数 $Q$、頂点数 $N$、小さい側の使用回数和 $S$ として $O(Q\log N+N(S+1))$ 時間、$O(N+S)$ 領域。

## なぜ正しいか

各移動について両端に+1、LCAに−2を加え、子から合計すると、その子の親辺の通過回数になる。全使用回数を $U$ とすると、小さい側の色の使用回数和は $(U-|K|)/2$。その総和を作る辺集合を部分和 DP で数える。使用回数0の辺も独立にどちらの色にもできる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/SignedTreeItinerary.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,1},{1,2},{2,3}};
    HeavyLightDecomposition t(4,e);
    assert(signed_tree_itinerary(t,std::vector<int>{1,2,1,0,3},0,998244353,100)==2);
}
~~~
{% endraw %}
