---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_dynamic_tree_matching.cpp
    title: tests/daily_dynamic_tree_matching.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeMatching.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicTreeMatching.hpp
  bundledCode: "#line 2 \"daily/tree/DynamicTreeMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeMatching.hpp.html\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/tree/DynamicTreeMatching.hpp\"\
    \n#include <algorithm>\n#line 7 \"daily/tree/DynamicTreeMatching.hpp\"\n#include\
    \ <set>\n#line 12 \"daily/tree/DynamicTreeMatching.hpp\"\n\nnamespace eez::daily\
    \ {\n\nstruct DynamicMatchingEdge { int u,v; long long weight; };\n\nclass DynamicTreeMatching\
    \ {\n    using I = long long;\n    using U = unsigned long long;\n    static constexpr\
    \ I absent = std::numeric_limits<I>::min();\n    static constexpr U limit = static_cast<U>(std::numeric_limits<I>::max());\n\
    \    struct Matrix { int chain = -1; I a = 0,b = 0,c = 0,d = 0; };\n    HeavyLightDecomposition\
    \ tree;\n    std::vector<I> weights,light_sum;\n    std::vector<int> child,incoming,head,tail,heavy;\n\
    \    std::vector<std::multiset<I>> bonus;\n    std::vector<Matrix> segment;\n\
    \    std::size_t width = 1;\n    U absolute = 0;\n    I best = 0;\n\n    static\
    \ auto endpoints(std::span<const DynamicMatchingEdge> edges) {\n        std::vector<std::pair<int,int>>\
    \ out;\n        out.reserve(edges.size());\n        for (auto [u,v,w] : edges)\
    \ out.emplace_back(u,v);\n        return out;\n    }\n    static U mag(I w) {\
    \ return w < 0 ? U{0}-static_cast<U>(w) : static_cast<U>(w); }\n    static I plus(I\
    \ x,I y) { return x == absent || y == absent ? absent : x+y; }\n    static Matrix\
    \ mul(Matrix x,Matrix y) {\n        if (x.chain == -1) return y;\n        if (y.chain\
    \ == -1) return x;\n        if (x.chain != y.chain || x.chain == -2) return {-2};\n\
    \        return {x.chain,\n            std::max(plus(x.a,y.a),plus(x.b,y.c)),std::max(plus(x.a,y.b),plus(x.b,y.d)),\n\
    \            std::max(plus(x.c,y.a),plus(x.d,y.c)),std::max(plus(x.c,y.b),plus(x.d,y.d))};\n\
    \    }\n    Matrix matrix(int v) const {\n        const I m = bonus[v].empty()\
    \ ? 0 : std::max<I>(0,*bonus[v].rbegin());\n        const I b = light_sum[v];\n\
    \        // State order: best unrestricted, best with no edge to a child at root.\n\
    \        return {head[v],b+m,heavy[v] < 0 ? absent : b+weights[heavy[v]],b,absent};\n\
    \    }\n    Matrix chain(int h) const {\n        Matrix x,y;\n        auto l =\
    \ width+tree.position(h),r = width+tail[h];\n        while (l < r) {\n       \
    \     if (l&1) x = mul(x,segment[l++]);\n            if (r&1) y = mul(segment[--r],y);\n\
    \            l /= 2; r /= 2;\n        }\n        return mul(x,y);\n    }\n   \
    \ void refresh(int v) {\n        auto i = width+tree.position(v);\n        segment[i]\
    \ = matrix(v);\n        for (i /= 2; i; i /= 2) segment[i] = mul(segment[2*i],segment[2*i+1]);\n\
    \    }\n\npublic:\n    DynamicTreeMatching(int n,std::span<const DynamicMatchingEdge>\
    \ edges,int root = 0)\n        : tree(n,endpoints(edges),root), weights(edges.size()),\
    \ light_sum(n),\n          child(edges.size()),incoming(n,-1),head(n),tail(n),heavy(n,-1),bonus(n)\
    \ {\n        for (int i = 0; i < n; ++i) {\n            const int v = tree.vertex_at(i),p\
    \ = tree.parent(v);\n            head[v] = p >= 0 && tree.position(p)+1 == i ?\
    \ head[p] : v;\n            tail[head[v]] = i+1;\n        }\n        for (std::size_t\
    \ e = 0; e < edges.size(); ++e) {\n            const auto [u,v,w] = edges[e];\n\
    \            if (mag(w) > limit-absolute) throw std::overflow_error(\"sum of absolute\
    \ matching weights\");\n            absolute += mag(w);\n            weights[e]\
    \ = w;\n            const int c = child[e] = tree.parent(u) == v ? u : v;\n  \
    \          incoming[c] = static_cast<int>(e);\n            if (head[c] != c) heavy[tree.parent(c)]\
    \ = static_cast<int>(e);\n        }\n        if (!n) return;\n        std::vector<I>\
    \ full_sum(n),full_bonus(n);\n        for (int i = n; i-- > 1;) {\n          \
    \  const int v = tree.vertex_at(i),p = tree.parent(v);\n            const I f0\
    \ = full_sum[v],f1 = f0+full_bonus[v],g = weights[incoming[v]]+(f0-f1);\n    \
    \        full_sum[p] += f1; full_bonus[p] = std::max(full_bonus[p],g);\n     \
    \       if (head[v] == v) { light_sum[p] += f1; bonus[p].insert(g); }\n      \
    \  }\n        best = full_sum[root]+full_bonus[root];\n        while (width <\
    \ static_cast<std::size_t>(n)) width *= 2;\n        if (width > segment.max_size()/2)\
    \ throw std::length_error(\"dynamic tree matching matrix\");\n        segment.resize(2*width);\n\
    \        for (int i = 0; i < n; ++i) segment[width+i] = matrix(tree.vertex_at(i));\n\
    \        for (auto i = width; i-- > 1;) segment[i] = mul(segment[2*i],segment[2*i+1]);\n\
    \    }\n    I maximum() const { return best; }\n    void set_edge(std::size_t\
    \ id,I w) {\n        const int c = child.at(id);\n        const I old_weight =\
    \ weights[id];\n        const U rest = absolute-mag(old_weight);\n        if (mag(w)\
    \ > limit-rest) throw std::overflow_error(\"sum of absolute matching weights\"\
    );\n        absolute = rest+mag(w);\n        int v = tree.parent(c);\n       \
    \ auto old = chain(head[v]);\n        if (head[c] == c) {\n            const auto\
    \ z = chain(c);\n            auto& b = bonus[v];\n            b.erase(b.find(old_weight+(z.c-z.a)));\n\
    \            b.insert(w+(z.c-z.a));\n        }\n        weights[id] = w;\n   \
    \     for (;;) {\n            const int h = head[v],p = tree.parent(h);\n    \
    \        refresh(v);\n            const auto now = chain(h);\n            if (p\
    \ < 0) { best = now.a; return; }\n            if (old.a == now.a && old.c == now.c)\
    \ return;\n            const auto save = chain(head[p]);\n            const I\
    \ e = weights[incoming[h]];\n            auto& b = bonus[p];\n            b.erase(b.find(e+(old.c-old.a)));\n\
    \            b.insert(e+(now.c-now.a));\n            light_sum[p] -= old.a; light_sum[p]\
    \ += now.a;\n            old = save; v = p;\n        }\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicTreeMatching.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeMatching.hpp.html\n\
    #include \"HeavyLightDecomposition.hpp\"\n#include <algorithm>\n#include <cstddef>\n\
    #include <limits>\n#include <set>\n#include <span>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct DynamicMatchingEdge\
    \ { int u,v; long long weight; };\n\nclass DynamicTreeMatching {\n    using I\
    \ = long long;\n    using U = unsigned long long;\n    static constexpr I absent\
    \ = std::numeric_limits<I>::min();\n    static constexpr U limit = static_cast<U>(std::numeric_limits<I>::max());\n\
    \    struct Matrix { int chain = -1; I a = 0,b = 0,c = 0,d = 0; };\n    HeavyLightDecomposition\
    \ tree;\n    std::vector<I> weights,light_sum;\n    std::vector<int> child,incoming,head,tail,heavy;\n\
    \    std::vector<std::multiset<I>> bonus;\n    std::vector<Matrix> segment;\n\
    \    std::size_t width = 1;\n    U absolute = 0;\n    I best = 0;\n\n    static\
    \ auto endpoints(std::span<const DynamicMatchingEdge> edges) {\n        std::vector<std::pair<int,int>>\
    \ out;\n        out.reserve(edges.size());\n        for (auto [u,v,w] : edges)\
    \ out.emplace_back(u,v);\n        return out;\n    }\n    static U mag(I w) {\
    \ return w < 0 ? U{0}-static_cast<U>(w) : static_cast<U>(w); }\n    static I plus(I\
    \ x,I y) { return x == absent || y == absent ? absent : x+y; }\n    static Matrix\
    \ mul(Matrix x,Matrix y) {\n        if (x.chain == -1) return y;\n        if (y.chain\
    \ == -1) return x;\n        if (x.chain != y.chain || x.chain == -2) return {-2};\n\
    \        return {x.chain,\n            std::max(plus(x.a,y.a),plus(x.b,y.c)),std::max(plus(x.a,y.b),plus(x.b,y.d)),\n\
    \            std::max(plus(x.c,y.a),plus(x.d,y.c)),std::max(plus(x.c,y.b),plus(x.d,y.d))};\n\
    \    }\n    Matrix matrix(int v) const {\n        const I m = bonus[v].empty()\
    \ ? 0 : std::max<I>(0,*bonus[v].rbegin());\n        const I b = light_sum[v];\n\
    \        // State order: best unrestricted, best with no edge to a child at root.\n\
    \        return {head[v],b+m,heavy[v] < 0 ? absent : b+weights[heavy[v]],b,absent};\n\
    \    }\n    Matrix chain(int h) const {\n        Matrix x,y;\n        auto l =\
    \ width+tree.position(h),r = width+tail[h];\n        while (l < r) {\n       \
    \     if (l&1) x = mul(x,segment[l++]);\n            if (r&1) y = mul(segment[--r],y);\n\
    \            l /= 2; r /= 2;\n        }\n        return mul(x,y);\n    }\n   \
    \ void refresh(int v) {\n        auto i = width+tree.position(v);\n        segment[i]\
    \ = matrix(v);\n        for (i /= 2; i; i /= 2) segment[i] = mul(segment[2*i],segment[2*i+1]);\n\
    \    }\n\npublic:\n    DynamicTreeMatching(int n,std::span<const DynamicMatchingEdge>\
    \ edges,int root = 0)\n        : tree(n,endpoints(edges),root), weights(edges.size()),\
    \ light_sum(n),\n          child(edges.size()),incoming(n,-1),head(n),tail(n),heavy(n,-1),bonus(n)\
    \ {\n        for (int i = 0; i < n; ++i) {\n            const int v = tree.vertex_at(i),p\
    \ = tree.parent(v);\n            head[v] = p >= 0 && tree.position(p)+1 == i ?\
    \ head[p] : v;\n            tail[head[v]] = i+1;\n        }\n        for (std::size_t\
    \ e = 0; e < edges.size(); ++e) {\n            const auto [u,v,w] = edges[e];\n\
    \            if (mag(w) > limit-absolute) throw std::overflow_error(\"sum of absolute\
    \ matching weights\");\n            absolute += mag(w);\n            weights[e]\
    \ = w;\n            const int c = child[e] = tree.parent(u) == v ? u : v;\n  \
    \          incoming[c] = static_cast<int>(e);\n            if (head[c] != c) heavy[tree.parent(c)]\
    \ = static_cast<int>(e);\n        }\n        if (!n) return;\n        std::vector<I>\
    \ full_sum(n),full_bonus(n);\n        for (int i = n; i-- > 1;) {\n          \
    \  const int v = tree.vertex_at(i),p = tree.parent(v);\n            const I f0\
    \ = full_sum[v],f1 = f0+full_bonus[v],g = weights[incoming[v]]+(f0-f1);\n    \
    \        full_sum[p] += f1; full_bonus[p] = std::max(full_bonus[p],g);\n     \
    \       if (head[v] == v) { light_sum[p] += f1; bonus[p].insert(g); }\n      \
    \  }\n        best = full_sum[root]+full_bonus[root];\n        while (width <\
    \ static_cast<std::size_t>(n)) width *= 2;\n        if (width > segment.max_size()/2)\
    \ throw std::length_error(\"dynamic tree matching matrix\");\n        segment.resize(2*width);\n\
    \        for (int i = 0; i < n; ++i) segment[width+i] = matrix(tree.vertex_at(i));\n\
    \        for (auto i = width; i-- > 1;) segment[i] = mul(segment[2*i],segment[2*i+1]);\n\
    \    }\n    I maximum() const { return best; }\n    void set_edge(std::size_t\
    \ id,I w) {\n        const int c = child.at(id);\n        const I old_weight =\
    \ weights[id];\n        const U rest = absolute-mag(old_weight);\n        if (mag(w)\
    \ > limit-rest) throw std::overflow_error(\"sum of absolute matching weights\"\
    );\n        absolute = rest+mag(w);\n        int v = tree.parent(c);\n       \
    \ auto old = chain(head[v]);\n        if (head[c] == c) {\n            const auto\
    \ z = chain(c);\n            auto& b = bonus[v];\n            b.erase(b.find(old_weight+(z.c-z.a)));\n\
    \            b.insert(w+(z.c-z.a));\n        }\n        weights[id] = w;\n   \
    \     for (;;) {\n            const int h = head[v],p = tree.parent(h);\n    \
    \        refresh(v);\n            const auto now = chain(h);\n            if (p\
    \ < 0) { best = now.a; return; }\n            if (old.a == now.a && old.c == now.c)\
    \ return;\n            const auto save = chain(head[p]);\n            const I\
    \ e = weights[incoming[h]];\n            auto& b = bonus[p];\n            b.erase(b.find(e+(old.c-old.a)));\n\
    \            b.insert(e+(now.c-now.a));\n            light_sum[p] -= old.a; light_sum[p]\
    \ += now.a;\n            old = save; v = p;\n        }\n    }\n};\n\n} // namespace\
    \ eez::daily\n"
  dependsOn:
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: daily/tree/DynamicTreeMatching.hpp
  requiredBy:
  - tests/daily_dynamic_tree_matching.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/DynamicTreeMatching.hpp
layout: document
title: "\u8FBA\u91CD\u307F\u3092\u66F4\u65B0\u3067\u304D\u308B\u6728\u306E\u6700\u5927\
  \u91CD\u307F\u30DE\u30C3\u30C1\u30F3\u30B0 (DynamicTreeMatching)"
---

固定された木と辺の重みが与えられる。辺一本の重みを更新しながら、端点を共有しない辺集合の最大重みを求める。

## 問題例

木状のネットワークで互いに端点を共有しない接続を選ぶ。接続ごとの利益が変化するたびに利益の最大値を答える。辺を選ばないこともできる。

## API

- `DynamicTreeMatching(n,edges,root=0)`: 固定した無向木を構築する。`DynamicMatchingEdge{u,v,weight}` の重みは負でもよい。$N>0$ は有効な根を持つ一つの木に限る。$N=0$ は辺なし・根 $0$ に限り、最大重みは $0$。
- `set_edge(id,w)`: 入力順の $0$ 始まり辺 ID の重みを置き換える。範囲外の ID は `std::out_of_range`（空木では全 ID が無効）。`maximum()` は現在の最大重みで、辺集合そのものは返さない。
- 空マッチングも許す。全辺の重みの絶対値合計は `LLONG_MAX` 以下で、初期重みと更新の両方で検査し、超過は `std::overflow_error`。上限を超える更新では状態を変えない。

## 計算量

非空木の構築 $O(N\log N)$、更新 $O(\log^2 N)$、取得 $O(1)$、領域 $O(N)$。空木の構築・保持領域は定数。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。
$N$ は頂点数。辺の追加・削除は扱いません。 C++20、AVX2 不要です。

子への辺を使わない場合と、使ってもよい場合を DP の二状態とする。軽い子の候補から得られる最大増分を管理し、重い鎖では二状態の遷移を max-plus 行列で合成する。

```cpp
#include "daily/tree/DynamicTreeMatching.hpp"
#include <cassert>

int main() {
    using namespace eez::daily;
        const std::vector<DynamicMatchingEdge> edges{ {0,1,4}, {1,2,3}, {2,3,5} };
        DynamicTreeMatching x(4,edges);
        assert(x.maximum()==9);
        x.set_edge(1,10);
        assert(x.maximum()==10);
}
```
