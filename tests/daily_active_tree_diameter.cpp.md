---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/ActiveTreeDiameter.hpp
    title: "\u6709\u52B9\u306A\u9802\u70B9\u96C6\u5408\u306E\u6728\u4E0A\u76F4\u5F84\
      \ (ActiveTreeDiameter)"
  - icon: ':heavy_check_mark:'
    path: daily/tree/HeavyLightDecomposition.hpp
    title: "\u30D1\u30B9\u306E\u9806\u5E8F\u3068\u6839\u5909\u66F4\u306B\u5BFE\u5FDC\
      \u3059\u308B Heavy-Light \u5206\u89E3"
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreeDiameter.hpp
    title: "\u6728\u306E\u76F4\u5F84\u30FB\u5404\u9802\u70B9\u306E\u6700\u9060\u8DDD\
      \u96E2"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/ActiveTreeDiameter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/ActiveTreeDiameter.hpp.html\n\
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
    \      }\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"daily/tree/TreeDiameter.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/tree/TreeDiameter.hpp.html\n#include\
    \ <algorithm>\n#include <cstdint>\n#line 10 \"daily/tree/TreeDiameter.hpp\"\n\n\
    namespace eez::daily {\n\nstruct TreeLengthEdge { int u, v; std::int64_t length\
    \ = 1; };\nstruct TreeDiameter {\n    std::int64_t length = 0, radius = 0;\n \
    \   std::vector<int> path, centers;\n    std::vector<std::int64_t> eccentricity;\n\
    };\n\n// Nonnegative lengths. A zero-edge path is allowed; centers are vertices.\n\
    inline TreeDiameter tree_diameter(int n, std::span<const TreeLengthEdge> edges)\
    \ {\n    if (n < 0 || edges.size() != (n ? std::size_t(n - 1) : 0))\n        throw\
    \ std::invalid_argument(\"expected a tree\");\n    if (!n) return {};\n    std::vector<std::vector<std::pair<int,\
    \ std::int64_t>>> adj(n);\n    for (auto [u, v, w] : edges) {\n        if (u <\
    \ 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"tree endpoint\");\n\
    \        if (w < 0) throw std::invalid_argument(\"negative tree length\");\n \
    \       adj[u].push_back({v, w}); adj[v].push_back({u, w});\n    }\n    std::vector<int>\
    \ parent(n), order;\n    auto sweep = [&](int s, std::vector<std::int64_t>& d)\
    \ {\n        std::fill(parent.begin(), parent.end(), -2);\n        parent[s] =\
    \ -1; d[s] = 0; order.assign(1, s);\n        int far = s;\n        for (std::size_t\
    \ i = 0; i < order.size(); ++i) {\n            int u = order[i];\n           \
    \ if (d[u] > d[far]) far = u;\n            for (auto [v, w] : adj[u]) if (parent[v]\
    \ == -2) {\n                if (d[u] > std::numeric_limits<std::int64_t>::max()\
    \ - w)\n                    throw std::overflow_error(\"tree distance exceeds\
    \ int64\");\n                parent[v] = u; d[v] = d[u] + w; order.push_back(v);\n\
    \            }\n        }\n        if (int(order.size()) != n) throw std::invalid_argument(\"\
    tree disconnected\");\n        return far;\n    };\n    TreeDiameter ans;\n  \
    \  auto& da = ans.eccentricity;\n    da.resize(n);\n    int a = sweep(0, da),\
    \ b = sweep(a, da);\n    ans.length = da[b];\n    for (int u = b; u != -1; u =\
    \ parent[u]) ans.path.push_back(u);\n    std::reverse(ans.path.begin(), ans.path.end());\n\
    \    std::vector<std::int64_t> db(n);\n    sweep(b, db);\n    for (int u = 0;\
    \ u < n; ++u) da[u] = std::max(da[u], db[u]);\n    ans.radius = *std::min_element(da.begin(),\
    \ da.end());\n    for (int u = 0; u < n; ++u) if (da[u] == ans.radius) ans.centers.push_back(u);\n\
    \    return ans;\n}\n\n} // namespace eez::daily\n#line 7 \"daily/tree/ActiveTreeDiameter.hpp\"\
    \n#include <initializer_list>\n#line 9 \"daily/tree/ActiveTreeDiameter.hpp\"\n\
    #include <optional>\n#line 14 \"daily/tree/ActiveTreeDiameter.hpp\"\n\nnamespace\
    \ eez::daily {\n\nstruct ActiveTreeDiameterResult { int u,v; std::int64_t distance;\
    \ };\nstruct FarthestActiveTreeVertex { int vertex; std::int64_t distance; };\n\
    \nclass ActiveTreeDiameter {\n    using I = std::int64_t;\n    using Id = std::size_t;\n\
    \    using Pair = ActiveTreeDiameterResult;\n    HeavyLightDecomposition tree;\n\
    \    std::vector<I> depth;\n    std::vector<Pair> data;\n\n    static std::vector<std::pair<int,int>>\
    \ endpoints(std::span<const TreeLengthEdge> edges) {\n        std::vector<std::pair<int,int>>\
    \ out;\n        out.reserve(edges.size());\n        for (auto [u,v,w] : edges)\
    \ out.emplace_back(u,v);\n        return out;\n    }\n    void check(int u) const\
    \ {\n        if (u < 0 || u >= tree.size()) throw std::out_of_range(\"active diameter\
    \ vertex\");\n    }\n    I distance(int u,int v) const {\n        const auto d\
    \ = depth[tree.lca(u,v)];\n        return (depth[u]-d)+(depth[v]-d);\n    }\n\
    \    Pair merge(Pair a,Pair b) const {\n        if (a.u < 0) return b;\n     \
    \   if (b.u < 0) return a;\n        Pair best = a.distance >= b.distance ? a :\
    \ b;\n        // A farthest member of a vertex subset is one of its diameter endpoints.\n\
    \        for (int u : {a.u,a.v}) for (int v : {b.u,b.v}) {\n            const\
    \ I d = distance(u,v);\n            if (d > best.distance) best = {u,v,d};\n \
    \       }\n        return best;\n    }\n\npublic:\n    ActiveTreeDiameter(int\
    \ n,std::span<const TreeLengthEdge> edges,int root = 0)\n        : tree(n,endpoints(edges),root),\
    \ depth(n) {\n        if (static_cast<Id>(n) > data.max_size()/2) throw std::length_error(\"\
    active diameter table\");\n        data.assign(2*static_cast<Id>(n),Pair{-1,-1,0});\n\
    \        I total = 0;\n        std::vector<I> above(n);\n        for (auto [u,v,w]\
    \ : edges) {\n            if (w < 0) throw std::invalid_argument(\"negative active\
    \ diameter edge length\");\n            if (w > std::numeric_limits<I>::max()-total)\n\
    \                throw std::overflow_error(\"sum of active diameter edge lengths\"\
    );\n            total += w;\n            above[tree.parent(u) == v ? u : v] =\
    \ w;\n        }\n        for (int i = 1; i < n; ++i) {\n            const int\
    \ v = tree.vertex_at(i);\n            depth[v] = depth[tree.parent(v)]+above[v];\n\
    \        }\n    }\n    bool active(int v) const {\n        check(v);\n       \
    \ return data[static_cast<Id>(tree.size())+v].u >= 0;\n    }\n    bool set_active(int\
    \ v,bool enabled = true) {\n        if (active(v) == enabled) return false;\n\
    \        Id p = static_cast<Id>(tree.size())+v;\n        data[p] = enabled ? Pair{v,v,0}\
    \ : Pair{-1,-1,0};\n        for (p /= 2; p; p /= 2) data[p] = merge(data[2*p],data[2*p+1]);\n\
    \        return true;\n    }\n    std::optional<ActiveTreeDiameterResult> diameter()\
    \ const {\n        if (data.empty() || data[1].u < 0) return std::nullopt;\n \
    \       return data[1];\n    }\n    std::optional<FarthestActiveTreeVertex> farthest(int\
    \ v) const {\n        check(v);\n        const auto d = diameter();\n        if\
    \ (!d) return std::nullopt;\n        const I a = distance(v,d->u), b = distance(v,d->v);\n\
    \        return a >= b ? FarthestActiveTreeVertex{d->u,a} : FarthestActiveTreeVertex{d->v,b};\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_active_tree_diameter.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nint main()\
    \ {\n    assert(!ActiveTreeDiameter(0,{}).diameter());\n    std::mt19937 rng(601273);\n\
    \    for (int trial=0;trial<2600;++trial) {\n        int n=1+rng()%44;\n     \
    \   std::vector<TreeLengthEdge> edges;\n        std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n        for (int v=1;v<n;++v) {\n            int p=trial%4?static_cast<int>(rng()%v):v-1;\n\
    \            int w=rng()%19;\n            edges.push_back({p,v,w}); g[v].emplace_back(p,w);\
    \ g[p].emplace_back(v,w);\n        }\n        ActiveTreeDiameter a(n,edges,rng()%n);\n\
    \        std::vector<bool> active(n);\n        std::vector<std::vector<int>> dist(n,std::vector<int>(n,-1));\n\
    \        for (int s=0;s<n;++s) {\n            std::vector<int> q{s}; dist[s][s]=0;\n\
    \            for (std::size_t i=0;i<q.size();++i) for (auto [v,w]:g[q[i]]) if(dist[s][v]<0)\
    \ {\n                dist[s][v]=dist[s][q[i]]+w; q.push_back(v);\n           \
    \ }\n        }\n        for (int i=0;i<75;++i) {\n            int v=rng()%n, s=rng()%n;\n\
    \            bool on=rng()%2;\n            assert(a.set_active(v,on)==(active[v]!=on));\
    \ active[v]=on;\n            assert(a.active(v)==on);\n            int diam=-1,far=-1;\n\
    \            for (int x=0;x<n;++x) if(active[x]) {\n                far=std::max(far,dist[s][x]);\n\
    \                for(int y=0;y<n;++y) if(active[y]) diam=std::max(diam,dist[x][y]);\n\
    \            }\n            const auto best=a.diameter();\n            const auto\
    \ f=a.farthest(s);\n            if(diam<0) {assert(!best && !f); continue;}\n\
    \            assert(best && active[best->u] && active[best->v] && best->distance==diam);\n\
    \            assert(dist[best->u][best->v]==diam);\n            assert(f && active[f->vertex]\
    \ && f->distance==far && dist[s][f->vertex]==far);\n        }\n    }\n    constexpr\
    \ int n=180000;\n    std::vector<TreeLengthEdge> line;\n    for(int v=1;v<n;++v)\
    \ line.push_back({v-1,v,1});\n    ActiveTreeDiameter a(n,line,n/2);\n    for(int\
    \ v=0;v<5000;++v) {a.set_active(v);a.set_active(n-v-1);}\n    assert(a.diameter()->distance==n-1);\n\
    \    a.set_active(0,false);\n    assert(a.diameter()->distance==n-2 && a.farthest(77)->vertex==n-1);\n\
    \    const auto max=std::numeric_limits<std::int64_t>::max();\n    const std::vector<TreeLengthEdge>\
    \ big{ {0,1,max-1},{1,2,1} };\n    ActiveTreeDiameter e(3,big,1);\n    e.set_active(0);e.set_active(2);\n\
    \    assert(e.diameter()->distance==max && e.farthest(0)->distance==max);\n}\n"
  code: "#include \"../daily/tree/ActiveTreeDiameter.hpp\"\n#include <cassert>\n#include\
    \ <random>\n\nusing namespace eez::daily;\nint main() {\n    assert(!ActiveTreeDiameter(0,{}).diameter());\n\
    \    std::mt19937 rng(601273);\n    for (int trial=0;trial<2600;++trial) {\n \
    \       int n=1+rng()%44;\n        std::vector<TreeLengthEdge> edges;\n      \
    \  std::vector<std::vector<std::pair<int,int>>> g(n);\n        for (int v=1;v<n;++v)\
    \ {\n            int p=trial%4?static_cast<int>(rng()%v):v-1;\n            int\
    \ w=rng()%19;\n            edges.push_back({p,v,w}); g[v].emplace_back(p,w); g[p].emplace_back(v,w);\n\
    \        }\n        ActiveTreeDiameter a(n,edges,rng()%n);\n        std::vector<bool>\
    \ active(n);\n        std::vector<std::vector<int>> dist(n,std::vector<int>(n,-1));\n\
    \        for (int s=0;s<n;++s) {\n            std::vector<int> q{s}; dist[s][s]=0;\n\
    \            for (std::size_t i=0;i<q.size();++i) for (auto [v,w]:g[q[i]]) if(dist[s][v]<0)\
    \ {\n                dist[s][v]=dist[s][q[i]]+w; q.push_back(v);\n           \
    \ }\n        }\n        for (int i=0;i<75;++i) {\n            int v=rng()%n, s=rng()%n;\n\
    \            bool on=rng()%2;\n            assert(a.set_active(v,on)==(active[v]!=on));\
    \ active[v]=on;\n            assert(a.active(v)==on);\n            int diam=-1,far=-1;\n\
    \            for (int x=0;x<n;++x) if(active[x]) {\n                far=std::max(far,dist[s][x]);\n\
    \                for(int y=0;y<n;++y) if(active[y]) diam=std::max(diam,dist[x][y]);\n\
    \            }\n            const auto best=a.diameter();\n            const auto\
    \ f=a.farthest(s);\n            if(diam<0) {assert(!best && !f); continue;}\n\
    \            assert(best && active[best->u] && active[best->v] && best->distance==diam);\n\
    \            assert(dist[best->u][best->v]==diam);\n            assert(f && active[f->vertex]\
    \ && f->distance==far && dist[s][f->vertex]==far);\n        }\n    }\n    constexpr\
    \ int n=180000;\n    std::vector<TreeLengthEdge> line;\n    for(int v=1;v<n;++v)\
    \ line.push_back({v-1,v,1});\n    ActiveTreeDiameter a(n,line,n/2);\n    for(int\
    \ v=0;v<5000;++v) {a.set_active(v);a.set_active(n-v-1);}\n    assert(a.diameter()->distance==n-1);\n\
    \    a.set_active(0,false);\n    assert(a.diameter()->distance==n-2 && a.farthest(77)->vertex==n-1);\n\
    \    const auto max=std::numeric_limits<std::int64_t>::max();\n    const std::vector<TreeLengthEdge>\
    \ big{ {0,1,max-1},{1,2,1} };\n    ActiveTreeDiameter e(3,big,1);\n    e.set_active(0);e.set_active(2);\n\
    \    assert(e.diameter()->distance==max && e.farthest(0)->distance==max);\n}\n"
  dependsOn:
  - daily/tree/ActiveTreeDiameter.hpp
  - daily/tree/HeavyLightDecomposition.hpp
  - daily/tree/TreeDiameter.hpp
  isVerificationFile: false
  path: tests/daily_active_tree_diameter.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_active_tree_diameter.cpp
layout: document
redirect_from:
- /library/tests/daily_active_tree_diameter.cpp
- /library/tests/daily_active_tree_diameter.cpp.html
title: tests/daily_active_tree_diameter.cpp
---
