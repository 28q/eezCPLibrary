---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/DynamicTreeIndependentSet.hpp
    title: "\u9802\u70B9\u91CD\u307F\u3092\u66F4\u65B0\u3067\u304D\u308B\u6728\u306E\
      \u6700\u5927\u72EC\u7ACB\u96C6\u5408 (DynamicTreeIndependentSet)"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/DynamicTreeIndependentSet.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeIndependentSet.hpp.html\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 4 \"daily/tree/DynamicTreeIndependentSet.hpp\"\
    \n#include <algorithm>\n#line 11 \"daily/tree/DynamicTreeIndependentSet.hpp\"\n\
    \nnamespace eez::daily {\n\nclass DynamicTreeIndependentSet {\n    using I = long\
    \ long;\n    using U = unsigned long long;\n    static constexpr I absent = std::numeric_limits<I>::min();\n\
    \    static constexpr U bound = static_cast<U>(std::numeric_limits<I>::max());\n\
    \    struct Node {\n        int chain = -1; // -1: empty, -2: spans multiple chains\n\
    \        I a = 0, b = 0, c = 0, d = 0;\n    };\n    HeavyLightDecomposition tree;\n\
    \    std::vector<I> weight, skip, take;\n    std::vector<int> head, end;\n   \
    \ std::vector<Node> data;\n    std::size_t width = 1;\n    U absolute = 0;\n \
    \   I best = 0;\n\n    static int count(std::size_t n) {\n        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"dynamic tree independent set too large\"\
    );\n        return static_cast<int>(n);\n    }\n    static U mag(I x) { return\
    \ x >= 0 ? static_cast<U>(x) : U{0}-static_cast<U>(x); }\n    static I sum(I x,I\
    \ y) { return x == absent || y == absent ? absent : x+y; }\n    static Node mul(Node\
    \ x,Node y) {\n        if (x.chain == -1) return y;\n        if (y.chain == -1)\
    \ return x;\n        if (x.chain != y.chain || x.chain == -2) return Node{-2};\n\
    \        return {x.chain,\n            std::max(sum(x.a,y.a),sum(x.b,y.c)), std::max(sum(x.a,y.b),sum(x.b,y.d)),\n\
    \            std::max(sum(x.c,y.a),sum(x.d,y.c)), std::max(sum(x.c,y.b),sum(x.d,y.d))};\n\
    \    }\n    Node matrix(int v) const { return {head[v],skip[v],skip[v],take[v],absent};\
    \ }\n    Node chain(int h) const {\n        Node left,right;\n        auto l =\
    \ width+tree.position(h), r = width+end[h];\n        while (l < r) {\n       \
    \     if (l&1) left = mul(left,data[l++]);\n            if (r&1) right = mul(data[--r],right);\n\
    \            l /= 2; r /= 2;\n        }\n        return mul(left,right);\n   \
    \ }\n    void refresh(int v) {\n        auto i = width+tree.position(v);\n   \
    \     data[i] = matrix(v);\n        for (i /= 2; i; i /= 2) data[i] = mul(data[2*i],data[2*i+1]);\n\
    \    }\n\npublic:\n    DynamicTreeIndependentSet(std::span<const I> values,\n\
    \                              std::span<const std::pair<int,int>> edges,int root\
    \ = 0)\n        : tree(count(values.size()),edges,root), weight(values.begin(),values.end()),\n\
    \          skip(values.size()), take(weight), head(values.size()), end(values.size())\
    \ {\n        for (I x : values) {\n            if (mag(x) > bound-absolute) throw\
    \ std::overflow_error(\"sum of absolute vertex weights\");\n            absolute\
    \ += mag(x);\n        }\n        const int n = tree.size();\n        if (!n) return;\n\
    \        for (int i = 0; i < n; ++i) {\n            const int v = tree.vertex_at(i),\
    \ p = tree.parent(v);\n            head[v] = p >= 0 && tree.position(p)+1 == i\
    \ ? head[p] : v;\n            end[head[v]] = i+1;\n        }\n        std::vector<I>\
    \ f0(n), f1(weight);\n        for (int i = n; i-- > 0;) {\n            const int\
    \ v = tree.vertex_at(i), p = tree.parent(v);\n            if (p < 0) continue;\n\
    \            const I m = std::max(f0[v],f1[v]);\n            f0[p] += m; f1[p]\
    \ += f0[v];\n            if (head[v] == v) { skip[p] += m; take[p] += f0[v]; }\n\
    \        }\n        best = std::max(f0[root],f1[root]);\n        while (width\
    \ < values.size()) width *= 2;\n        if (width > data.max_size()/2) throw std::length_error(\"\
    dynamic tree independent set table\");\n        data.resize(2*width);\n      \
    \  for (int i = 0; i < n; ++i) data[width+i] = matrix(tree.vertex_at(i));\n  \
    \      for (std::size_t p = width; p-- > 1;) data[p] = mul(data[2*p],data[2*p+1]);\n\
    \    }\n\n    int size() const { return tree.size(); }\n    I maximum() const\
    \ { return best; }\n    void set(int v,I x) {\n        if (v < 0 || v >= size())\
    \ throw std::out_of_range(\"dynamic tree independent set vertex\");\n        const\
    \ U rest = absolute-mag(weight[v]);\n        if (mag(x) > bound-rest) throw std::overflow_error(\"\
    sum of absolute vertex weights\");\n        absolute = rest+mag(x);\n        auto\
    \ old = chain(head[v]);\n        take[v] -= weight[v];\n        take[v] += x;\n\
    \        weight[v] = x;\n        while (true) {\n            const int h = head[v],\
    \ p = tree.parent(h);\n            refresh(v);\n            const auto now = chain(h);\n\
    \            if (p < 0) { best = std::max(now.a,now.c); return; }\n          \
    \  if (old.a == now.a && old.c == now.c) return;\n            const auto parent_old\
    \ = chain(head[p]);\n            skip[p] -= std::max(old.a,old.c);\n         \
    \   skip[p] += std::max(now.a,now.c);\n            take[p] -= old.a;\n       \
    \     take[p] += now.a;\n            old = parent_old;\n            v = p;\n \
    \       }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_dynamic_tree_independent_set.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\n\nint\
    \ main() {\n    using E=std::pair<int,int>;\n    using I=long long;\n    std::mt19937\
    \ rng(4527889);\n    assert(DynamicTreeIndependentSet({},{}).maximum()==0);\n\
    \    for (int trial=0;trial<1800;++trial) {\n        int n=1+rng()%13;\n     \
    \   std::vector<E> edges;\n        std::vector<I> weights(n);\n        for (int\
    \ v=0;v<n;++v) {\n            weights[v]=static_cast<int>(rng()%41)-20;\n    \
    \        if (v) edges.emplace_back(v,trial%3==0?((v-1)/2):static_cast<int>(rng()%v));\n\
    \        }\n        std::vector<unsigned> independent;\n        for (unsigned\
    \ s=0;s<(1u<<n);++s) {\n            bool ok=true;\n            for (auto [u,v]:edges)\
    \ if ((s>>u&1)&&(s>>v&1)) {ok=false;break;}\n            if (ok) independent.push_back(s);\n\
    \        }\n        auto exact=[&] {\n            I best=0;\n            for (auto\
    \ mask:independent) {\n                I x=0;\n                for (int v=0;v<n;++v)\
    \ if (mask>>v&1) x+=weights[v];\n                best=std::max(best,x);\n    \
    \        }\n            return best;\n        };\n        DynamicTreeIndependentSet\
    \ d(weights,edges,rng()%n);\n        assert(d.maximum()==exact());\n        for\
    \ (int q=0;q<36;++q) {\n            const int u=rng()%n;\n            weights[u]=static_cast<int>(rng()%71)-35;\n\
    \            d.set(u,weights[u]);\n            assert(d.maximum()==exact());\n\
    \        }\n    }\n    const I max=std::numeric_limits<I>::max();\n    const std::vector<E>\
    \ path{ {0,1}, {1,2} };\n    const std::vector<I> extreme{-max+10,0,10};\n   \
    \ DynamicTreeIndependentSet e(extreme,path);\n    assert(e.maximum()==10);\n \
    \   try { e.set(1,1); assert(false); } catch (const std::overflow_error&) {}\n\
    \    assert(e.maximum()==10);\n    e.set(0,max-10);\n    assert(e.maximum()==max);\n\
    \    e.set(2,0);\n    e.set(1,10);\n    assert(e.maximum()==max-10);\n    constexpr\
    \ int n=160000;\n    std::vector<I> w(n,1);\n    std::vector<E> star, line;\n\
    \    for (int v=1;v<n;++v) {star.emplace_back(0,v); line.emplace_back(v-1,v);}\n\
    \    DynamicTreeIndependentSet a(w,star);\n    assert(a.maximum()==n-1);\n   \
    \ a.set(0,n);\n    assert(a.maximum()==n);\n    DynamicTreeIndependentSet b(w,line);\n\
    \    assert(b.maximum()==n/2);\n    b.set(n-1,n);\n    assert(b.maximum()==n+(n-2)/2);\n\
    }\n"
  code: "#include \"../daily/tree/DynamicTreeIndependentSet.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\n\nint main() {\n    using E=std::pair<int,int>;\n\
    \    using I=long long;\n    std::mt19937 rng(4527889);\n    assert(DynamicTreeIndependentSet({},{}).maximum()==0);\n\
    \    for (int trial=0;trial<1800;++trial) {\n        int n=1+rng()%13;\n     \
    \   std::vector<E> edges;\n        std::vector<I> weights(n);\n        for (int\
    \ v=0;v<n;++v) {\n            weights[v]=static_cast<int>(rng()%41)-20;\n    \
    \        if (v) edges.emplace_back(v,trial%3==0?((v-1)/2):static_cast<int>(rng()%v));\n\
    \        }\n        std::vector<unsigned> independent;\n        for (unsigned\
    \ s=0;s<(1u<<n);++s) {\n            bool ok=true;\n            for (auto [u,v]:edges)\
    \ if ((s>>u&1)&&(s>>v&1)) {ok=false;break;}\n            if (ok) independent.push_back(s);\n\
    \        }\n        auto exact=[&] {\n            I best=0;\n            for (auto\
    \ mask:independent) {\n                I x=0;\n                for (int v=0;v<n;++v)\
    \ if (mask>>v&1) x+=weights[v];\n                best=std::max(best,x);\n    \
    \        }\n            return best;\n        };\n        DynamicTreeIndependentSet\
    \ d(weights,edges,rng()%n);\n        assert(d.maximum()==exact());\n        for\
    \ (int q=0;q<36;++q) {\n            const int u=rng()%n;\n            weights[u]=static_cast<int>(rng()%71)-35;\n\
    \            d.set(u,weights[u]);\n            assert(d.maximum()==exact());\n\
    \        }\n    }\n    const I max=std::numeric_limits<I>::max();\n    const std::vector<E>\
    \ path{ {0,1}, {1,2} };\n    const std::vector<I> extreme{-max+10,0,10};\n   \
    \ DynamicTreeIndependentSet e(extreme,path);\n    assert(e.maximum()==10);\n \
    \   try { e.set(1,1); assert(false); } catch (const std::overflow_error&) {}\n\
    \    assert(e.maximum()==10);\n    e.set(0,max-10);\n    assert(e.maximum()==max);\n\
    \    e.set(2,0);\n    e.set(1,10);\n    assert(e.maximum()==max-10);\n    constexpr\
    \ int n=160000;\n    std::vector<I> w(n,1);\n    std::vector<E> star, line;\n\
    \    for (int v=1;v<n;++v) {star.emplace_back(0,v); line.emplace_back(v-1,v);}\n\
    \    DynamicTreeIndependentSet a(w,star);\n    assert(a.maximum()==n-1);\n   \
    \ a.set(0,n);\n    assert(a.maximum()==n);\n    DynamicTreeIndependentSet b(w,line);\n\
    \    assert(b.maximum()==n/2);\n    b.set(n-1,n);\n    assert(b.maximum()==n+(n-2)/2);\n\
    }\n"
  dependsOn:
  - daily/tree/DynamicTreeIndependentSet.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_tree_independent_set.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_tree_independent_set.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_tree_independent_set.cpp
- /library/tests/daily_dynamic_tree_independent_set.cpp.html
title: tests/daily_dynamic_tree_independent_set.cpp
---
