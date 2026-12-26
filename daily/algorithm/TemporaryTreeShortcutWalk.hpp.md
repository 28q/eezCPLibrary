---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/sequence_transport/batch2_01.cpp
    title: tests/sequence_transport/batch2_01.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/algorithm/TemporaryTreeShortcutWalk.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TemporaryTreeShortcutWalk.hpp
  bundledCode: "#line 2 \"daily/algorithm/TemporaryTreeShortcutWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/algorithm/TemporaryTreeShortcutWalk.hpp.html\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/algorithm/TemporaryTreeShortcutWalk.hpp\"\
    \n#include <cstdint>\n\nnamespace eez::daily {\ninline bool temporary_tree_shortcut_walk(const\
    \ HeavyLightDecomposition& tree,int x,int y,int a,int b,std::uint64_t k) {\n \
    \   if(x==y) throw std::invalid_argument(\"distinct shortcut endpoints required\"\
    );\n    auto d=[&](int u,int v)->std::uint64_t {\n        int p=tree.lca(u,v);\n\
    \        return static_cast<unsigned>(tree.depth(u)-tree.depth(p))+\n        \
    \       static_cast<std::uint64_t>(tree.depth(v)-tree.depth(p));\n    };\n   \
    \ auto fits=[&](std::uint64_t z){return z<=k && (k-z)%2==0;};\n    auto direct=d(a,b),\
    \ f=d(a,x)+1+d(y,b), r=d(a,y)+1+d(x,b);\n    return fits(direct) || fits(f) ||\
    \ fits(r);\n}\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TemporaryTreeShortcutWalk.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/algorithm/TemporaryTreeShortcutWalk.hpp.html\n\
    #include \"../tree/HeavyLightDecomposition.hpp\"\n#include <cstdint>\n\nnamespace\
    \ eez::daily {\ninline bool temporary_tree_shortcut_walk(const HeavyLightDecomposition&\
    \ tree,int x,int y,int a,int b,std::uint64_t k) {\n    if(x==y) throw std::invalid_argument(\"\
    distinct shortcut endpoints required\");\n    auto d=[&](int u,int v)->std::uint64_t\
    \ {\n        int p=tree.lca(u,v);\n        return static_cast<unsigned>(tree.depth(u)-tree.depth(p))+\n\
    \               static_cast<std::uint64_t>(tree.depth(v)-tree.depth(p));\n   \
    \ };\n    auto fits=[&](std::uint64_t z){return z<=k && (k-z)%2==0;};\n    auto\
    \ direct=d(a,b), f=d(a,x)+1+d(y,b), r=d(a,y)+1+d(x,b);\n    return fits(direct)\
    \ || fits(f) || fits(r);\n}\n} // namespace eez::daily\n"
  dependsOn:
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: daily/algorithm/TemporaryTreeShortcutWalk.hpp
  requiredBy:
  - tests/sequence_transport/batch2_01.cpp
  timestamp: '2026-12-27 01:59:52+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/algorithm/TemporaryTreeShortcutWalk.hpp
layout: document
title: "\u6728\u306B1\u672C\u3060\u3051\u81E8\u6642\u9053\u8DEF\u3092\u52A0\u3048\u3066\
  \u3061\u3087\u3046\u3069\u6307\u5B9A\u6B69\u6570\u3067\u79FB\u308B"
---

## 問題

無向木に各問い合わせだけで有効な辺 $(x,y)$ を1本加える。指定の始点から終点までちょうど $K$ 回の移動が可能か判定する。

## API

`temporary_tree_shortcut_walk(tree,x,y,a,b,k)` は `HeavyLightDecomposition` で前処理済みの木を受け取る。臨時辺は両方向に何回でも使える。元の辺との平行も可。$x\ne y$。$k$ は非負64ビットで、待機はできない。

## 計算量

前処理 $O(N)$ 時間・領域、問い合わせ $O(\log N)$ 時間、補助領域 $O(1)$。

## なぜ正しいか

経路中で連続する2回の臨時辺の利用を取る。逆向きなら間は木上で同一頂点に戻る偶数長の歩道なので、その区間全体を消せる。同じ向きなら、2回の間に木上で反対側の端点まで移っている。この区間全体を端点間の木の単純路で置き換えると、長さは増えず偶奇は同じ。これを繰り返すと、木のみ・臨時辺を順向きに1回・逆向きに1回の3通りになる。それぞれの木部分は単純路で最短にできる。余分な偶数歩は辺の往復で加えられる。

## 使用例

{% raw %}
~~~cpp
#include "daily/algorithm/TemporaryTreeShortcutWalk.hpp"
#include <cassert>
int main() {
    using namespace eez::daily;
    std::vector<std::pair<int,int>> e{{0,1},{1,2}};
    HeavyLightDecomposition t(3,e);
    assert(temporary_tree_shortcut_walk(t,0,2,0,0,3));
}
~~~
{% endraw %}
