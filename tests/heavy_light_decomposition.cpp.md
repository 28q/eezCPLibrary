---
data:
  _extendedDependsOn:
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
  bundledCode: "#line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/heavy_light_decomposition.cpp\"\
    \n\n#include <algorithm>\n#include <cassert>\n#include <queue>\n#include <random>\n\
    \nusing H=eez::daily::HeavyLightDecomposition;\nusing E=std::vector<std::pair<int,int>>;\n\
    static std::vector<int> bfs(const std::vector<std::vector<int>>& g,int s) {\n\
    \    std::vector<int> parent(g.size(),-2);\n    std::queue<int> q;\n    parent[s]=-1;\
    \ q.push(s);\n    while(!q.empty()) {\n        int u=q.front();q.pop();\n    \
    \    for(int v:g[u]) if(parent[v]==-2) {parent[v]=u;q.push(v);}\n    }\n    return\
    \ parent;\n}\nstatic bool desc(const std::vector<int>& parent,int v,int u) {\n\
    \    for(;v>=0;v=parent[v]) if(v==u) return true;\n    return false;\n}\nint main()\
    \ {\n    std::mt19937 rng(703031);\n    for(int t=0;t<1150;++t) {\n        int\
    \ n=1+rng()%65,root=rng()%n;\n        E edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for(int i=1;i<n;++i) {\n            int u=rng()%i;\n        \
    \    edges.emplace_back(i,u);\n            g[u].push_back(i);g[i].push_back(u);\n\
    \        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n        H h(n,edges,root);\n\
    \        auto canonical=bfs(g,root);\n        for(int v=0;v<n;++v) {\n       \
    \     assert(h.vertex_at(h.position(v))==v && h.parent(v)==canonical[v]);\n  \
    \          auto [l,r]=h.subtree(v);\n            for(int u=0;u<n;++u)\n      \
    \          assert((l<=h.position(u) && h.position(u)<r)==desc(canonical,u,v));\n\
    \            int k=0;\n            for(int u=v;u!=-1;u=canonical[u]) assert(h.ancestor(v,k++)==u);\n\
    \            assert(h.depth(v)==k-1 && h.ancestor(v,k)==-1);\n        }\n    \
    \    for(int q=0;q<75;++q) {\n            int u=rng()%n,v=rng()%n;\n         \
    \   auto p=bfs(g,u);\n            std::vector<int> path;\n            for(int\
    \ w=v;w!=-1;w=p[w]) path.push_back(w);\n            std::reverse(path.begin(),path.end());\n\
    \            int common=u;\n            while(!desc(canonical,v,common)) common=canonical[common];\n\
    \            assert(h.lca(u,v)==common);\n            for(int k=0;k<int(path.size());++k)\
    \ assert(h.kth_on_path(u,v,k)==path[k]);\n            assert(h.kth_on_path(u,v,int(path.size()))==-1);\n\
    \            for(bool edge:{false,true}) {\n                std::vector<int> got,expect=path;\n\
    \                if(edge)expect.erase(std::find(expect.begin(),expect.end(),common));\n\
    \                h.for_each_path(u,v,[&](H::Segment s){\n                    if(s.reversed)\
    \ for(int i=s.r;i-- > s.l;) got.push_back(h.vertex_at(i));\n                 \
    \   else for(int i=s.l;i<s.r;++i) got.push_back(h.vertex_at(i));\n           \
    \     },edge);\n                assert(got==expect);\n            }\n        \
    \    auto reroot=bfs(g,v);\n            std::vector<int> seen(n);\n          \
    \  int ranges=0;\n            h.for_each_rerooted_subtree(u,v,[&](int l,int r){\n\
    \                ++ranges;\n                for(int i=l;i<r;++i) ++seen[h.vertex_at(i)];\n\
    \            });\n            assert(1<=ranges && ranges<=2);\n            for(int\
    \ i=0;i<n;++i) assert(seen[i]==desc(reroot,i,u));\n        }\n    }\n    for(bool\
    \ star:{false,true}) {\n        const int n=200000;\n        E edges;\n      \
    \  for(int i=1;i<n;++i) edges.emplace_back(i,star?0:i-1);\n        H h(n,edges,n-1);\n\
    \        assert(h.ancestor(0,h.depth(0))==n-1);\n        assert(h.kth_on_path(n-1,0,star?1:n-1)==0);\n\
    \        int count=0;\n        h.for_each_path(n-1,0,[&](H::Segment s){count+=s.r-s.l;},true);\n\
    \        assert(count==(star?1:n-1));\n    }\n    H empty(0,{});\n    assert(empty.size()==0);\n\
    \    {\n        H one(1,{});\n        bool invalid=false;\n        try { one.ancestor(0,-1);\
    \ } catch(const std::out_of_range&) {invalid=true;}\n        assert(invalid);\n\
    \        invalid=false;\n        try { one.vertex_at(-1); } catch(const std::out_of_range&)\
    \ {invalid=true;}\n        assert(invalid);\n        invalid=false;\n        try\
    \ { H bad(1,{},1); } catch(const std::invalid_argument&) {invalid=true;}\n   \
    \     assert(invalid);\n    }\n    for(const E& e:{E{{0,1},{0,1}},E{{0,1},{1,3}},E{{0,0},{1,2}}})\
    \ {\n        bool invalid=false;\n        try { H bad(3,e); } catch(const std::invalid_argument&)\
    \ {invalid=true;}\n        assert(invalid);\n    }\n}\n"
  code: "#include \"../daily/tree/HeavyLightDecomposition.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <queue>\n#include <random>\n\nusing H=eez::daily::HeavyLightDecomposition;\n\
    using E=std::vector<std::pair<int,int>>;\nstatic std::vector<int> bfs(const std::vector<std::vector<int>>&\
    \ g,int s) {\n    std::vector<int> parent(g.size(),-2);\n    std::queue<int> q;\n\
    \    parent[s]=-1; q.push(s);\n    while(!q.empty()) {\n        int u=q.front();q.pop();\n\
    \        for(int v:g[u]) if(parent[v]==-2) {parent[v]=u;q.push(v);}\n    }\n \
    \   return parent;\n}\nstatic bool desc(const std::vector<int>& parent,int v,int\
    \ u) {\n    for(;v>=0;v=parent[v]) if(v==u) return true;\n    return false;\n\
    }\nint main() {\n    std::mt19937 rng(703031);\n    for(int t=0;t<1150;++t) {\n\
    \        int n=1+rng()%65,root=rng()%n;\n        E edges;\n        std::vector<std::vector<int>>\
    \ g(n);\n        for(int i=1;i<n;++i) {\n            int u=rng()%i;\n        \
    \    edges.emplace_back(i,u);\n            g[u].push_back(i);g[i].push_back(u);\n\
    \        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n        H h(n,edges,root);\n\
    \        auto canonical=bfs(g,root);\n        for(int v=0;v<n;++v) {\n       \
    \     assert(h.vertex_at(h.position(v))==v && h.parent(v)==canonical[v]);\n  \
    \          auto [l,r]=h.subtree(v);\n            for(int u=0;u<n;++u)\n      \
    \          assert((l<=h.position(u) && h.position(u)<r)==desc(canonical,u,v));\n\
    \            int k=0;\n            for(int u=v;u!=-1;u=canonical[u]) assert(h.ancestor(v,k++)==u);\n\
    \            assert(h.depth(v)==k-1 && h.ancestor(v,k)==-1);\n        }\n    \
    \    for(int q=0;q<75;++q) {\n            int u=rng()%n,v=rng()%n;\n         \
    \   auto p=bfs(g,u);\n            std::vector<int> path;\n            for(int\
    \ w=v;w!=-1;w=p[w]) path.push_back(w);\n            std::reverse(path.begin(),path.end());\n\
    \            int common=u;\n            while(!desc(canonical,v,common)) common=canonical[common];\n\
    \            assert(h.lca(u,v)==common);\n            for(int k=0;k<int(path.size());++k)\
    \ assert(h.kth_on_path(u,v,k)==path[k]);\n            assert(h.kth_on_path(u,v,int(path.size()))==-1);\n\
    \            for(bool edge:{false,true}) {\n                std::vector<int> got,expect=path;\n\
    \                if(edge)expect.erase(std::find(expect.begin(),expect.end(),common));\n\
    \                h.for_each_path(u,v,[&](H::Segment s){\n                    if(s.reversed)\
    \ for(int i=s.r;i-- > s.l;) got.push_back(h.vertex_at(i));\n                 \
    \   else for(int i=s.l;i<s.r;++i) got.push_back(h.vertex_at(i));\n           \
    \     },edge);\n                assert(got==expect);\n            }\n        \
    \    auto reroot=bfs(g,v);\n            std::vector<int> seen(n);\n          \
    \  int ranges=0;\n            h.for_each_rerooted_subtree(u,v,[&](int l,int r){\n\
    \                ++ranges;\n                for(int i=l;i<r;++i) ++seen[h.vertex_at(i)];\n\
    \            });\n            assert(1<=ranges && ranges<=2);\n            for(int\
    \ i=0;i<n;++i) assert(seen[i]==desc(reroot,i,u));\n        }\n    }\n    for(bool\
    \ star:{false,true}) {\n        const int n=200000;\n        E edges;\n      \
    \  for(int i=1;i<n;++i) edges.emplace_back(i,star?0:i-1);\n        H h(n,edges,n-1);\n\
    \        assert(h.ancestor(0,h.depth(0))==n-1);\n        assert(h.kth_on_path(n-1,0,star?1:n-1)==0);\n\
    \        int count=0;\n        h.for_each_path(n-1,0,[&](H::Segment s){count+=s.r-s.l;},true);\n\
    \        assert(count==(star?1:n-1));\n    }\n    H empty(0,{});\n    assert(empty.size()==0);\n\
    \    {\n        H one(1,{});\n        bool invalid=false;\n        try { one.ancestor(0,-1);\
    \ } catch(const std::out_of_range&) {invalid=true;}\n        assert(invalid);\n\
    \        invalid=false;\n        try { one.vertex_at(-1); } catch(const std::out_of_range&)\
    \ {invalid=true;}\n        assert(invalid);\n        invalid=false;\n        try\
    \ { H bad(1,{},1); } catch(const std::invalid_argument&) {invalid=true;}\n   \
    \     assert(invalid);\n    }\n    for(const E& e:{E{{0,1},{0,1}},E{{0,1},{1,3}},E{{0,0},{1,2}}})\
    \ {\n        bool invalid=false;\n        try { H bad(3,e); } catch(const std::invalid_argument&)\
    \ {invalid=true;}\n        assert(invalid);\n    }\n}\n"
  dependsOn:
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: tests/heavy_light_decomposition.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/heavy_light_decomposition.cpp
layout: document
redirect_from:
- /library/tests/heavy_light_decomposition.cpp
- /library/tests/heavy_light_decomposition.cpp.html
title: tests/heavy_light_decomposition.cpp
---
