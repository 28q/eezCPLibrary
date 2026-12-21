---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_structured_graph.cpp
    title: tests/daily_structured_graph.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreePathDifference.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathDifference.hpp
  bundledCode: "#line 2 \"daily/tree/TreePathDifference.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathDifference.hpp.html\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 7 \"daily/tree/TreePathDifference.hpp\"\
    \n\nnamespace eez::daily {\n\n// Offline additive updates on fixed tree paths;\
    \ snapshots do not consume them.\ntemplate<class T>\nclass TreePathDifference\
    \ {\n    HeavyLightDecomposition hld_;\n    std::vector<T> dv_,de_;\n    std::vector<int>\
    \ edge_child_;\n\n    std::vector<T> collect(std::vector<T> d) const {\n     \
    \   for (int i=hld_.size();i-->0;) {\n            int u=hld_.vertex_at(i), p=hld_.parent(u);\n\
    \            if (p!=-1) d[p]+=d[u];\n        }\n        return d;\n    }\n\npublic:\n\
    \    TreePathDifference(int n,std::span<const std::pair<int,int>> edges,int root=0,T\
    \ zero=T{})\n      :hld_(n,edges,root),dv_(n,zero),de_(n,zero) {\n        edge_child_.reserve(edges.size());\n\
    \        for (auto [u,v]:edges) edge_child_.push_back(hld_.parent(u)==v ? u:v);\n\
    \    }\n\n    void add_vertices(int u,int v,const T& delta) {\n        int a=hld_.lca(u,v),p=hld_.parent(a);\n\
    \        if (u!=a) dv_[u]+=delta;\n        if (v!=a) dv_[v]+=delta;\n        if\
    \ (u==v) dv_[a]+=delta;\n        else if (u!=a && v!=a) dv_[a]-=delta;\n     \
    \   if (p!=-1) dv_[p]-=delta;\n    }\n    void add_edges(int u,int v,const T&\
    \ delta) {\n        int a=hld_.lca(u,v);\n        if (u==v) return;\n        if\
    \ (u!=a) de_[u]+=delta;\n        if (v!=a) de_[v]+=delta;\n        de_[a]-=delta;\n\
    \        if (u!=a && v!=a) de_[a]-=delta;\n    }\n    std::vector<T> vertex_values()\
    \ const { return collect(dv_); }\n    std::vector<T> edge_values() const {\n \
    \       auto d=collect(de_);\n        std::vector<T> answer;\n        answer.reserve(edge_child_.size());\n\
    \        for (int u:edge_child_) answer.push_back(std::move(d[u]));\n        return\
    \ answer;\n    }\n};\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathDifference.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreePathDifference.hpp.html\n\
    #include \"HeavyLightDecomposition.hpp\"\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Offline additive updates on\
    \ fixed tree paths; snapshots do not consume them.\ntemplate<class T>\nclass TreePathDifference\
    \ {\n    HeavyLightDecomposition hld_;\n    std::vector<T> dv_,de_;\n    std::vector<int>\
    \ edge_child_;\n\n    std::vector<T> collect(std::vector<T> d) const {\n     \
    \   for (int i=hld_.size();i-->0;) {\n            int u=hld_.vertex_at(i), p=hld_.parent(u);\n\
    \            if (p!=-1) d[p]+=d[u];\n        }\n        return d;\n    }\n\npublic:\n\
    \    TreePathDifference(int n,std::span<const std::pair<int,int>> edges,int root=0,T\
    \ zero=T{})\n      :hld_(n,edges,root),dv_(n,zero),de_(n,zero) {\n        edge_child_.reserve(edges.size());\n\
    \        for (auto [u,v]:edges) edge_child_.push_back(hld_.parent(u)==v ? u:v);\n\
    \    }\n\n    void add_vertices(int u,int v,const T& delta) {\n        int a=hld_.lca(u,v),p=hld_.parent(a);\n\
    \        if (u!=a) dv_[u]+=delta;\n        if (v!=a) dv_[v]+=delta;\n        if\
    \ (u==v) dv_[a]+=delta;\n        else if (u!=a && v!=a) dv_[a]-=delta;\n     \
    \   if (p!=-1) dv_[p]-=delta;\n    }\n    void add_edges(int u,int v,const T&\
    \ delta) {\n        int a=hld_.lca(u,v);\n        if (u==v) return;\n        if\
    \ (u!=a) de_[u]+=delta;\n        if (v!=a) de_[v]+=delta;\n        de_[a]-=delta;\n\
    \        if (u!=a && v!=a) de_[a]-=delta;\n    }\n    std::vector<T> vertex_values()\
    \ const { return collect(dv_); }\n    std::vector<T> edge_values() const {\n \
    \       auto d=collect(de_);\n        std::vector<T> answer;\n        answer.reserve(edge_child_.size());\n\
    \        for (int u:edge_child_) answer.push_back(std::move(d[u]));\n        return\
    \ answer;\n    }\n};\n\n} // namespace eez::daily\n"
  dependsOn:
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: daily/tree/TreePathDifference.hpp
  requiredBy:
  - tests/daily_structured_graph.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreePathDifference.hpp
layout: document
title: "\u6728\u306E\u30D1\u30B9\u4E00\u62EC\u52A0\u7B97\uFF08\u6728\u30A4\u30E2\u30B9\
  \uFF09"
---

木と重みつきパスの列に対し、各パスの重みを通過したすべての頂点または辺に加算し、最終値を求める。

頂点・辺番号は 0 始まり。入力は根を指定した一つの無向木です。空木なら辺なし・根 $0$ で構築でき、頂点と辺の集計はともに空です。
頂点の値と辺の値は独立に管理します。

## API

- `TreePathDifference<T>(n,edges,root=0,zero=T{})`: 初期値は加法単位元 `zero`。型 `T` はコピー可能で `+=`、`-=` を持つ加法可換群。
- `add_vertices(u,v,x)`: パス上の頂点すべてに $x$ を加算。両端も含む。
- `add_edges(u,v,x)`: パス上の辺すべてに加算。$u=v$ なら辺はない。
- `vertex_values()`、`edge_values()`: 頂点番号順・入力辺順の列を返す。呼び出しても更新を消費しません。その後にさらに更新を加えられます。

範囲外の端点は `std::out_of_range`。同じ頂点への辺加算も先に端点を検査する。
固定幅整数では、差分の中間値と集計値がその型に収まる必要がある。

## 計算量

非空の木の頂点数を $N$ とする。構築・領域・全値集計は $O(N)$、更新は最小共通祖先を求めるため $O(\log N)$。空木の構築と全値集計は定数時間。
`T` の加減算とコピーを定数時間とした計算量。

```cpp
#include "daily/tree/TreePathDifference.hpp"
int main() {
    std::vector<std::pair<int,int>> e = { {0,1}, {0,2} };
    eez::daily::TreePathDifference<long long> d(3,e);
    d.add_vertices(1,2,5);
    d.add_edges(0,2,2);
    return !(d.vertex_values()==std::vector<long long>{5,5,5} && d.edge_values()==std::vector<long long>{0,2});
}
```
