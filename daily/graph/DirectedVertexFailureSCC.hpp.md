---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/DominatorTree.hpp
    title: "\u652F\u914D\u6728 (DominatorTree)"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/directed_vertex_failure_scc.cpp
    title: tests/directed_vertex_failure_scc.cpp
  - icon: ':warning:'
    path: verify/custom/directed_vertex_failure_scc.cpp
    title: verify/custom/directed_vertex_failure_scc.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DirectedVertexFailureSCC.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedVertexFailureSCC.hpp
  bundledCode: "#line 2 \"daily/graph/DirectedVertexFailureSCC.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedVertexFailureSCC.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n#line 2\
    \ \"daily/graph/DominatorTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DominatorTree.hpp.html\n\
    \n#include <algorithm>\n#include <cassert>\n#line 11 \"daily/graph/DominatorTree.hpp\"\
    \n\nnamespace eez::daily {\n\n// Immediate dominators in a directed graph. Root\
    \ maps to itself;\n// unreachable vertices map to -1. Vertices are indexed from\
    \ zero.\ninline std::vector<int> dominator_tree(const std::vector<std::vector<int>>&\
    \ graph,\n                                      int root) {\n    assert(graph.size()\
    \ < std::size_t(std::numeric_limits<int>::max()));\n    const int n=int(graph.size());\n\
    \    assert(0<=root && root<n);\n    std::vector<int> number(n,0), vertex{0,root},\
    \ parent{0,0};\n    number[root]=1;\n    {\n        std::vector<std::pair<int,std::size_t>>\
    \ stack;\n        stack.emplace_back(root,0);\n        while (!stack.empty())\
    \ {\n            auto& [v,i]=stack.back();\n            if (i==graph[v].size())\
    \ { stack.pop_back(); continue; }\n            const int u=graph[v][i++];\n  \
    \          assert(0<=u && u<n);\n            if (number[u]) continue;\n      \
    \      number[u]=int(vertex.size());\n            vertex.push_back(u);\n     \
    \       parent.push_back(number[v]);\n            stack.emplace_back(u,0);\n \
    \       }\n    }\n    const int size=int(vertex.size());\n    std::vector<std::vector<int>>\
    \ pred(size), bucket(size);\n    for(int i=1;i<size;++i) for(int u:graph[vertex[i]])\n\
    \        pred[number[u]].push_back(i); // every successor of a reachable vertex\
    \ is reachable\n\n    std::vector<int> semi(size),label(size),ancestor(size),idom(size),path;\n\
    \    std::iota(semi.begin(),semi.end(),0);\n    std::iota(label.begin(),label.end(),0);\n\
    \    auto eval = [&](int v) {\n        int x=v;\n        path.clear();\n     \
    \   while (ancestor[ancestor[x]] != 0) {\n            path.push_back(x);\n   \
    \         x=ancestor[x];\n        }\n        while (!path.empty()) {\n       \
    \     x=path.back();\n            path.pop_back();\n            int p=ancestor[x];\n\
    \            if (semi[label[p]]<semi[label[x]]) label[x]=label[p];\n         \
    \   ancestor[x]=ancestor[p];\n        }\n        return label[v];\n    };\n  \
    \  for (int v=size-1;v>1;--v) {\n        for (int p : pred[v]) semi[v]=std::min(semi[v],semi[eval(p)]);\n\
    \        bucket[semi[v]].push_back(v);\n        int p=parent[v];\n        ancestor[v]=p;\n\
    \        for (int u : bucket[p]) {\n            int a=eval(u);\n            idom[u]=semi[a]<semi[u]\
    \ ? a : p;\n        }\n        bucket[p].clear();\n    }\n    for (int v=2;v<size;++v)\n\
    \        if (idom[v]!=semi[v]) idom[v]=idom[idom[v]];\n    std::vector<int> result(n,-1);\n\
    \    result[root]=root;\n    for (int v=2;v<size;++v) result[vertex[v]]=vertex[idom[v]];\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/tree/HeavyLightDecomposition.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/HeavyLightDecomposition.hpp.html\n\
    \n#include <array>\n#line 11 \"daily/tree/HeavyLightDecomposition.hpp\"\n\nnamespace\
    \ eez::daily {\n\nclass HeavyLightDecomposition {\npublic:\n    struct Segment\
    \ { int l,r; bool reversed; };\n\nprivate:\n    std::vector<int> par,dep,sub,head,pos,vertex;\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 13 \"daily/graph/DirectedVertexFailureSCC.hpp\"\
    \n\nnamespace eez::daily {\nclass DirectedVertexFailureSCC {\n    using Graph=std::vector<std::vector<int>>;\n\
    \    struct DFS { std::vector<int> parent,order,tin,tout,finish; };\n    static\
    \ DFS dfs(const Graph& g) {\n        const int n=int(g.size());\n        DFS d{std::vector<int>(n,-1),{},std::vector<int>(n),std::vector<int>(n),{}};\n\
    \        std::vector<std::pair<int,std::size_t>> stack;\n        const auto enter=[&](int\
    \ v,int p){\n            d.parent[v]=p;d.tin[v]=int(d.order.size());d.order.push_back(v);stack.emplace_back(v,0);\n\
    \        };\n        for(int v=0;v<n;++v) if(d.parent[v]<0) {\n            enter(v,v);\n\
    \            while(!stack.empty()){\n                auto& [u,k]=stack.back();\n\
    \                if(k==g[u].size()){\n                    d.tout[u]=int(d.order.size());d.finish.push_back(u);stack.pop_back();continue;\n\
    \                }\n                const int w=g[u][k++];\n                if(d.parent[w]<0)enter(w,u);\n\
    \            }\n        }\n        return d;\n    }\n\n    struct Nest {\n   \
    \     std::vector<int> tin,tout;\n        std::vector<std::vector<int>> up;\n\
    \        bool proper(int u,int v) const {return tin[u]<tin[v] && tin[v]<tout[u];}\n\
    \        int highest(int f,int v) const {\n            for(auto i=up.rbegin();i!=up.rend();++i)\n\
    \                if(proper(f,(*i)[v]))v=(*i)[v];\n            return v;\n    \
    \    }\n    };\n    struct Group { std::vector<int> vertices; Nest forward,reverse;\
    \ };\n    std::vector<Group> groups_;\n    std::vector<int> group_,local_;\n\n\
    \    static Nest build(const Graph& g) {\n        const int n=int(g.size());\n\
    \        const auto immediate=dominator_tree(g,0);\n        Graph d(n);\n    \
    \    for(int v=1;v<n;++v)d[immediate[v]].push_back(v);\n        auto dom=dfs(d);\n\
    \        const auto tree=dfs(g);\n        std::vector<std::pair<int,int>> tree_edges;\n\
    \        for(int v=1;v<n;++v)tree_edges.emplace_back(tree.parent[v],v);\n    \
    \    const HeavyLightDecomposition lca(n,tree_edges);\n        using S=std::size_t;\n\
    \        constexpr S none=std::numeric_limits<S>::max();\n        struct Arc {int\
    \ from,to;S next;};\n        std::vector<Arc> arcs;\n        std::vector<S> buckets(n,none),incoming(n,none),tail(n,none);\n\
    \        for(int u=0;u<n;++u)for(int v:g[u]) {\n            const int a=lca.lca(u,v);\n\
    \            const S id=arcs.size();\n            arcs.push_back({u,v,buckets[a]});buckets[a]=id;\n\
    \        }\n        std::vector<int> parent(n),size(n,1),top(n);\n        std::iota(parent.begin(),parent.end(),0);\n\
    \        std::iota(top.begin(),top.end(),0);\n        const auto find=[&](int\
    \ x){\n            while(x!=parent[x]){parent[x]=parent[parent[x]];x=parent[x];}\n\
    \            return x;\n        };\n        std::vector<int> h(n,0);\n       \
    \ for(int u:tree.finish) {\n            for(S i=buckets[u];i!=none;){\n      \
    \          const S next=arcs[i].next;\n                const int b=find(arcs[i].to);\n\
    \                arcs[i].next=incoming[b];incoming[b]=i;\n                if(tail[b]==none)tail[b]=i;\n\
    \                i=next;\n            }\n            int a=find(u);\n        \
    \    while(incoming[a]!=none) {\n                const S i=incoming[a];\n    \
    \            incoming[a]=arcs[i].next;\n                if(incoming[a]==none)tail[a]=none;\n\
    \                int b=find(arcs[i].from);\n                if(a==b)continue;\n\
    \                h[top[b]]=u;\n                if(size[a]<size[b])std::swap(a,b);\n\
    \                parent[b]=a;size[a]+=size[b];top[a]=u;\n                if(incoming[b]!=none){\n\
    \                    if(incoming[a]==none)incoming[a]=incoming[b];\n         \
    \           else arcs[tail[a]].next=incoming[b];\n                    tail[a]=tail[b];\n\
    \                }\n            }\n        }\n\n        Nest nest{std::move(dom.tin),std::move(dom.tout),{}};\n\
    \        nest.up.push_back(std::move(h));\n        const int levels=std::bit_width(static_cast<unsigned>(n));\n\
    \        for(int j=1;j<levels;++j){\n            const auto& prev=nest.up.back();\n\
    \            std::vector<int> next(n);\n            for(int v=0;v<n;++v)next[v]=prev[prev[v]];\n\
    \            nest.up.push_back(std::move(next));\n        }\n        return nest;\n\
    \    }\n\n    void check(int v) const {\n        if(v<0 || std::size_t(v)>=group_.size())throw\
    \ std::out_of_range(\"vertex failure SCC vertex ID\");\n    }\npublic:\n    DirectedVertexFailureSCC(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n        if(n<0)throw std::invalid_argument(\"\
    negative vertex failure SCC size\");\n        if(n==std::numeric_limits<int>::max())throw\
    \ std::length_error(\"vertex failure SCC too large\");\n        group_.assign(n,-1);local_.resize(n);\n\
    \        Graph g(n),r(n);\n        for(auto [u,v]:edges){check(u);check(v);g[u].push_back(v);r[v].push_back(u);}\n\
    \        const auto order=dfs(g).finish;\n        std::vector<int> todo;\n   \
    \     for(auto j=order.rbegin();j!=order.rend();++j) if(group_[*j]<0){\n     \
    \       const int id=int(groups_.size());\n            auto& c=groups_.emplace_back();\n\
    \            todo.push_back(*j);group_[*j]=id;\n            while(!todo.empty()){\n\
    \                const int u=todo.back();todo.pop_back();\n                local_[u]=int(c.vertices.size());c.vertices.push_back(u);\n\
    \                for(int v:r[u])if(group_[v]<0){group_[v]=id;todo.push_back(v);}\n\
    \            }\n        }\n        for(int id=0;id<int(groups_.size());++id) {\n\
    \            auto& c=groups_[id];\n            const int k=int(c.vertices.size());\n\
    \            if(k==1)continue;\n            Graph a(k),b(k);\n            for(int\
    \ i=0;i<k;++i){\n                for(int v:g[c.vertices[i]])if(group_[v]==id)a[i].push_back(local_[v]);\n\
    \                for(int v:r[c.vertices[i]])if(group_[v]==id)b[i].push_back(local_[v]);\n\
    \            }\n            c.forward=build(a);c.reverse=build(b);\n        }\n\
    \    }\n    int size() const {return int(group_.size());}\n    int component_root(int\
    \ v) const {check(v);return groups_[group_[v]].vertices[0];}\n    int loop_parent(int\
    \ v,bool reversed=false) const {\n        check(v);\n        const auto& c=groups_[group_[v]];\n\
    \        if(c.vertices.size()==1)return v;\n        return c.vertices[(reversed?c.reverse:c.forward).up[0][local_[v]]];\n\
    \    }\n    // Opaque per-failure component label; the failed vertex is labelled\
    \ -1.\n    int label_without(int v,int failed) const {\n        check(v);check(failed);\n\
    \        if(v==failed)return -1;\n        const auto& c=groups_[group_[v]];\n\
    \        if(group_[v]==group_[failed]){\n            const int x=local_[v],f=local_[failed];\n\
    \            if(c.forward.proper(f,x))return c.vertices[c.forward.highest(f,x)];\n\
    \            if(c.reverse.proper(f,x))return c.vertices[c.reverse.highest(f,x)];\n\
    \        }\n        return c.vertices[0];\n    }\n    bool same_without(int u,int\
    \ v,int failed) const {\n        const int a=label_without(u,failed),b=label_without(v,failed);\n\
    \        return a>=0 && a==b;\n    }\n};\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DirectedVertexFailureSCC.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DirectedVertexFailureSCC.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <limits>\n#include <numeric>\n#include\
    \ <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n#include\
    \ \"DominatorTree.hpp\"\n#include \"../tree/HeavyLightDecomposition.hpp\"\n\n\
    namespace eez::daily {\nclass DirectedVertexFailureSCC {\n    using Graph=std::vector<std::vector<int>>;\n\
    \    struct DFS { std::vector<int> parent,order,tin,tout,finish; };\n    static\
    \ DFS dfs(const Graph& g) {\n        const int n=int(g.size());\n        DFS d{std::vector<int>(n,-1),{},std::vector<int>(n),std::vector<int>(n),{}};\n\
    \        std::vector<std::pair<int,std::size_t>> stack;\n        const auto enter=[&](int\
    \ v,int p){\n            d.parent[v]=p;d.tin[v]=int(d.order.size());d.order.push_back(v);stack.emplace_back(v,0);\n\
    \        };\n        for(int v=0;v<n;++v) if(d.parent[v]<0) {\n            enter(v,v);\n\
    \            while(!stack.empty()){\n                auto& [u,k]=stack.back();\n\
    \                if(k==g[u].size()){\n                    d.tout[u]=int(d.order.size());d.finish.push_back(u);stack.pop_back();continue;\n\
    \                }\n                const int w=g[u][k++];\n                if(d.parent[w]<0)enter(w,u);\n\
    \            }\n        }\n        return d;\n    }\n\n    struct Nest {\n   \
    \     std::vector<int> tin,tout;\n        std::vector<std::vector<int>> up;\n\
    \        bool proper(int u,int v) const {return tin[u]<tin[v] && tin[v]<tout[u];}\n\
    \        int highest(int f,int v) const {\n            for(auto i=up.rbegin();i!=up.rend();++i)\n\
    \                if(proper(f,(*i)[v]))v=(*i)[v];\n            return v;\n    \
    \    }\n    };\n    struct Group { std::vector<int> vertices; Nest forward,reverse;\
    \ };\n    std::vector<Group> groups_;\n    std::vector<int> group_,local_;\n\n\
    \    static Nest build(const Graph& g) {\n        const int n=int(g.size());\n\
    \        const auto immediate=dominator_tree(g,0);\n        Graph d(n);\n    \
    \    for(int v=1;v<n;++v)d[immediate[v]].push_back(v);\n        auto dom=dfs(d);\n\
    \        const auto tree=dfs(g);\n        std::vector<std::pair<int,int>> tree_edges;\n\
    \        for(int v=1;v<n;++v)tree_edges.emplace_back(tree.parent[v],v);\n    \
    \    const HeavyLightDecomposition lca(n,tree_edges);\n        using S=std::size_t;\n\
    \        constexpr S none=std::numeric_limits<S>::max();\n        struct Arc {int\
    \ from,to;S next;};\n        std::vector<Arc> arcs;\n        std::vector<S> buckets(n,none),incoming(n,none),tail(n,none);\n\
    \        for(int u=0;u<n;++u)for(int v:g[u]) {\n            const int a=lca.lca(u,v);\n\
    \            const S id=arcs.size();\n            arcs.push_back({u,v,buckets[a]});buckets[a]=id;\n\
    \        }\n        std::vector<int> parent(n),size(n,1),top(n);\n        std::iota(parent.begin(),parent.end(),0);\n\
    \        std::iota(top.begin(),top.end(),0);\n        const auto find=[&](int\
    \ x){\n            while(x!=parent[x]){parent[x]=parent[parent[x]];x=parent[x];}\n\
    \            return x;\n        };\n        std::vector<int> h(n,0);\n       \
    \ for(int u:tree.finish) {\n            for(S i=buckets[u];i!=none;){\n      \
    \          const S next=arcs[i].next;\n                const int b=find(arcs[i].to);\n\
    \                arcs[i].next=incoming[b];incoming[b]=i;\n                if(tail[b]==none)tail[b]=i;\n\
    \                i=next;\n            }\n            int a=find(u);\n        \
    \    while(incoming[a]!=none) {\n                const S i=incoming[a];\n    \
    \            incoming[a]=arcs[i].next;\n                if(incoming[a]==none)tail[a]=none;\n\
    \                int b=find(arcs[i].from);\n                if(a==b)continue;\n\
    \                h[top[b]]=u;\n                if(size[a]<size[b])std::swap(a,b);\n\
    \                parent[b]=a;size[a]+=size[b];top[a]=u;\n                if(incoming[b]!=none){\n\
    \                    if(incoming[a]==none)incoming[a]=incoming[b];\n         \
    \           else arcs[tail[a]].next=incoming[b];\n                    tail[a]=tail[b];\n\
    \                }\n            }\n        }\n\n        Nest nest{std::move(dom.tin),std::move(dom.tout),{}};\n\
    \        nest.up.push_back(std::move(h));\n        const int levels=std::bit_width(static_cast<unsigned>(n));\n\
    \        for(int j=1;j<levels;++j){\n            const auto& prev=nest.up.back();\n\
    \            std::vector<int> next(n);\n            for(int v=0;v<n;++v)next[v]=prev[prev[v]];\n\
    \            nest.up.push_back(std::move(next));\n        }\n        return nest;\n\
    \    }\n\n    void check(int v) const {\n        if(v<0 || std::size_t(v)>=group_.size())throw\
    \ std::out_of_range(\"vertex failure SCC vertex ID\");\n    }\npublic:\n    DirectedVertexFailureSCC(int\
    \ n,std::span<const std::pair<int,int>> edges) {\n        if(n<0)throw std::invalid_argument(\"\
    negative vertex failure SCC size\");\n        if(n==std::numeric_limits<int>::max())throw\
    \ std::length_error(\"vertex failure SCC too large\");\n        group_.assign(n,-1);local_.resize(n);\n\
    \        Graph g(n),r(n);\n        for(auto [u,v]:edges){check(u);check(v);g[u].push_back(v);r[v].push_back(u);}\n\
    \        const auto order=dfs(g).finish;\n        std::vector<int> todo;\n   \
    \     for(auto j=order.rbegin();j!=order.rend();++j) if(group_[*j]<0){\n     \
    \       const int id=int(groups_.size());\n            auto& c=groups_.emplace_back();\n\
    \            todo.push_back(*j);group_[*j]=id;\n            while(!todo.empty()){\n\
    \                const int u=todo.back();todo.pop_back();\n                local_[u]=int(c.vertices.size());c.vertices.push_back(u);\n\
    \                for(int v:r[u])if(group_[v]<0){group_[v]=id;todo.push_back(v);}\n\
    \            }\n        }\n        for(int id=0;id<int(groups_.size());++id) {\n\
    \            auto& c=groups_[id];\n            const int k=int(c.vertices.size());\n\
    \            if(k==1)continue;\n            Graph a(k),b(k);\n            for(int\
    \ i=0;i<k;++i){\n                for(int v:g[c.vertices[i]])if(group_[v]==id)a[i].push_back(local_[v]);\n\
    \                for(int v:r[c.vertices[i]])if(group_[v]==id)b[i].push_back(local_[v]);\n\
    \            }\n            c.forward=build(a);c.reverse=build(b);\n        }\n\
    \    }\n    int size() const {return int(group_.size());}\n    int component_root(int\
    \ v) const {check(v);return groups_[group_[v]].vertices[0];}\n    int loop_parent(int\
    \ v,bool reversed=false) const {\n        check(v);\n        const auto& c=groups_[group_[v]];\n\
    \        if(c.vertices.size()==1)return v;\n        return c.vertices[(reversed?c.reverse:c.forward).up[0][local_[v]]];\n\
    \    }\n    // Opaque per-failure component label; the failed vertex is labelled\
    \ -1.\n    int label_without(int v,int failed) const {\n        check(v);check(failed);\n\
    \        if(v==failed)return -1;\n        const auto& c=groups_[group_[v]];\n\
    \        if(group_[v]==group_[failed]){\n            const int x=local_[v],f=local_[failed];\n\
    \            if(c.forward.proper(f,x))return c.vertices[c.forward.highest(f,x)];\n\
    \            if(c.reverse.proper(f,x))return c.vertices[c.reverse.highest(f,x)];\n\
    \        }\n        return c.vertices[0];\n    }\n    bool same_without(int u,int\
    \ v,int failed) const {\n        const int a=label_without(u,failed),b=label_without(v,failed);\n\
    \        return a>=0 && a==b;\n    }\n};\n} // namespace eez::daily\n"
  dependsOn:
  - daily/graph/DominatorTree.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  isVerificationFile: false
  path: daily/graph/DirectedVertexFailureSCC.hpp
  requiredBy:
  - tests/directed_vertex_failure_scc.cpp
  - verify/custom/directed_vertex_failure_scc.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/graph/DirectedVertexFailureSCC.hpp
layout: document
title: "\u9802\u70B91\u3064\u3092\u9664\u3044\u305F\u5F8C\u306E\u5F37\u9023\u7D50\u6027"
---

固定された有向グラフと除去する一頂点、照会する二頂点に対して、除去後に二頂点が同じ強連結成分に属するかを求める。
問い合わせ同士は独立で、削除は蓄積しません。平行辺と自己ループを許します。

## API

- `DirectedVertexFailureSCC(n,edges)`：頂点は `[0,n)`。
  範囲外の辺端点・照会頂点は `std::out_of_range`。負の頂点数は `std::invalid_argument`、`INT_MAX` 頂点は `std::length_error`。空グラフの構築は可能だが有効な頂点照会はない。
- `label_without(v,failed)`：削除後の強連結成分を表すラベル。
  同じ `failed` に対してしか比較できません。ラベルは連番の成分番号や、除去後の成分サイズではありません。
  `v=failed` なら $-1$。その場合は同じ頂点同士を比較しても `same_without` は偽です。
- `same_without(u,v,failed)`：削除後も同じ強連結成分にあるか。
  u または v が削除される場合は false。
- `size()`：元の頂点数。
- `component_root(v)`：元の強連結成分で選ばれた根。削除後の根ではありません。
  `loop_parent(v,reversed=false)`：元の成分内でのループ入れ子木の親。
  reversed=true は全辺を反転した向きです。根の親は自身です。

強連結成分ごとに、正向き・逆向きの支配木とループ入れ子木を作ります。
ループ入れ子木は DFS の部分木を下から処理し、最小共通祖先で有効にした辺で
連結成分を後ろ向きに併合して構成します。
頂点数 $N$、辺数 $M$ として、$N\ge2$ の前処理は $O((N+M)\log N)$。構築中のピーク領域は $O(M+N\log N)$、構築後の索引は $O(N\log N)$（元の隣接リストは保持しない）。
削除付きの照会は $N\ge2$ で $O(\log N)$。$N=1$ なら構築時間 $O(M)$（辺がなければ定数時間）で、保持領域と照会時間は定数。空グラフの構築・領域は定数で、有効な照会はない。照会頂点と除去頂点の元の成分が異なれば `label_without` は定数時間。`component_root` と `loop_parent` は $O(1)$。

```cpp
#include <cassert>
#include "daily/graph/DirectedVertexFailureSCC.hpp"
int main(){
    const std::pair<int,int> edges[] = { {0,1}, {1,0}, {1,2}, {2,1} };
    const eez::daily::DirectedVertexFailureSCC scc(3,edges);
    assert(!scc.same_without(0,2,1));
    assert(scc.same_without(0,1,2));
}
```

削除後の成分の特徴づけは
[Georgiadis, Italiano, Parotsidis, Strong Connectivity in Directed Graphs under Failures, Theorem 6.7](https://arxiv.org/abs/1511.02913)
を参照してください。
