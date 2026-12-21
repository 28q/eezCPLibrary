---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/DynamicTreeMatching.hpp
    title: "\u8FBA\u91CD\u307F\u3092\u66F4\u65B0\u3067\u304D\u308B\u6728\u306E\u6700\
      \u5927\u91CD\u307F\u30DE\u30C3\u30C1\u30F3\u30B0 (DynamicTreeMatching)"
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
    \ eez::daily\n#line 2 \"tests/daily_dynamic_tree_matching.cpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    assert(DynamicTreeMatching(0,{}).maximum()==0);\n\
    \    std::mt19937 rng(86010);\n    for(int trial=0;trial<3100;++trial) {\n   \
    \     const int n=1+rng()%13;\n        std::vector<DynamicMatchingEdge> edges;\n\
    \        for(int v=1;v<n;++v) {\n            int p=trial%4?static_cast<int>(rng()%v):(v-1)/2;\n\
    \            int w=static_cast<int>(rng()%25)-12;\n            if(rng()%2)edges.push_back({p,v,w});else\
    \ edges.push_back({v,p,w});\n        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n\
    \        const int m=static_cast<int>(edges.size());\n        std::vector<unsigned>\
    \ possible;\n        for(unsigned mask=0;mask<(1u<<m);++mask) {\n            unsigned\
    \ vertices=0;bool valid=true;\n            for(int e=0;e<m;++e)if(mask>>e&1) {\n\
    \                const auto a=edges[e];const unsigned uv=(1u<<a.u)|(1u<<a.v);\n\
    \                if(vertices&uv){valid=false;break;}vertices|=uv;\n          \
    \  }\n            if(valid)possible.push_back(mask);\n        }\n        auto\
    \ exact=[&] {\n            long long best=0;\n            for(unsigned mask:possible)\
    \ {\n                long long w=0;\n                for(int e=0;e<m;++e) if(mask>>e&1)w+=edges[e].weight;\n\
    \                best=std::max(best,w);\n            }\n            return best;\n\
    \        };\n        DynamicTreeMatching x(n,edges,rng()%n);\n        assert(x.maximum()==exact());\n\
    \        for(int q=0;m && q<45;++q) {\n            int e=rng()%m,w=static_cast<int>(rng()%35)-17;\n\
    \            edges[e].weight=w;\n            x.set_edge(e,w);\n            assert(x.maximum()==exact());\n\
    \        }\n    }\n    constexpr int n=160000;\n    std::vector<DynamicMatchingEdge>\
    \ line,star;\n    for(int v=1;v<n;++v){line.push_back({v-1,v,1});star.push_back({0,v,1});}\n\
    \    DynamicTreeMatching a(n,line,n/2),b(n,star);\n    assert(a.maximum()==n/2\
    \ && b.maximum()==1);\n    a.set_edge(0,1000); b.set_edge(n-3,700);\n    assert(a.maximum()==n/2+999\
    \ && b.maximum()==700);\n    b.set_edge(n-3,-20); assert(b.maximum()==1);\n  \
    \  const auto max=std::numeric_limits<long long>::max();\n    DynamicTreeMatching\
    \ c(3,std::vector<DynamicMatchingEdge>{ {0,1,max-1},{1,2,1} },1);\n    try {c.set_edge(1,2);assert(false);}catch(const\
    \ std::overflow_error&){}\n    assert(c.maximum()==max-1);\n    c.set_edge(0,-max+1);\
    \ assert(c.maximum()==1);\n    c.set_edge(1,0); c.set_edge(0,max);\n    assert(c.maximum()==max);\n\
    }\n"
  code: "#include \"../daily/tree/DynamicTreeMatching.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    assert(DynamicTreeMatching(0,{}).maximum()==0);\n\
    \    std::mt19937 rng(86010);\n    for(int trial=0;trial<3100;++trial) {\n   \
    \     const int n=1+rng()%13;\n        std::vector<DynamicMatchingEdge> edges;\n\
    \        for(int v=1;v<n;++v) {\n            int p=trial%4?static_cast<int>(rng()%v):(v-1)/2;\n\
    \            int w=static_cast<int>(rng()%25)-12;\n            if(rng()%2)edges.push_back({p,v,w});else\
    \ edges.push_back({v,p,w});\n        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n\
    \        const int m=static_cast<int>(edges.size());\n        std::vector<unsigned>\
    \ possible;\n        for(unsigned mask=0;mask<(1u<<m);++mask) {\n            unsigned\
    \ vertices=0;bool valid=true;\n            for(int e=0;e<m;++e)if(mask>>e&1) {\n\
    \                const auto a=edges[e];const unsigned uv=(1u<<a.u)|(1u<<a.v);\n\
    \                if(vertices&uv){valid=false;break;}vertices|=uv;\n          \
    \  }\n            if(valid)possible.push_back(mask);\n        }\n        auto\
    \ exact=[&] {\n            long long best=0;\n            for(unsigned mask:possible)\
    \ {\n                long long w=0;\n                for(int e=0;e<m;++e) if(mask>>e&1)w+=edges[e].weight;\n\
    \                best=std::max(best,w);\n            }\n            return best;\n\
    \        };\n        DynamicTreeMatching x(n,edges,rng()%n);\n        assert(x.maximum()==exact());\n\
    \        for(int q=0;m && q<45;++q) {\n            int e=rng()%m,w=static_cast<int>(rng()%35)-17;\n\
    \            edges[e].weight=w;\n            x.set_edge(e,w);\n            assert(x.maximum()==exact());\n\
    \        }\n    }\n    constexpr int n=160000;\n    std::vector<DynamicMatchingEdge>\
    \ line,star;\n    for(int v=1;v<n;++v){line.push_back({v-1,v,1});star.push_back({0,v,1});}\n\
    \    DynamicTreeMatching a(n,line,n/2),b(n,star);\n    assert(a.maximum()==n/2\
    \ && b.maximum()==1);\n    a.set_edge(0,1000); b.set_edge(n-3,700);\n    assert(a.maximum()==n/2+999\
    \ && b.maximum()==700);\n    b.set_edge(n-3,-20); assert(b.maximum()==1);\n  \
    \  const auto max=std::numeric_limits<long long>::max();\n    DynamicTreeMatching\
    \ c(3,std::vector<DynamicMatchingEdge>{ {0,1,max-1},{1,2,1} },1);\n    try {c.set_edge(1,2);assert(false);}catch(const\
    \ std::overflow_error&){}\n    assert(c.maximum()==max-1);\n    c.set_edge(0,-max+1);\
    \ assert(c.maximum()==1);\n    c.set_edge(1,0); c.set_edge(0,max);\n    assert(c.maximum()==max);\n\
    }\n"
  dependsOn:
  - daily/tree/DynamicTreeMatching.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: tests/daily_dynamic_tree_matching.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dynamic_tree_matching.cpp
layout: document
redirect_from:
- /library/tests/daily_dynamic_tree_matching.cpp
- /library/tests/daily_dynamic_tree_matching.cpp.html
title: tests/daily_dynamic_tree_matching.cpp
---
