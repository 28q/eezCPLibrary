---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/IncrementalWeightedForest.hpp
    title: "\u8FBA\u8FFD\u52A0\u3067\u6210\u9577\u3059\u308B\u68EE\u306E\u8DDD\u96E2\
      \u3068\u76F4\u5F84 (IncrementalWeightedForest)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/IncrementalWeightedForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/IncrementalWeightedForest.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct WeightedForestDiameter\
    \ { int u,v; std::int64_t distance; };\nstruct WeightedForestFarthest { int vertex;\
    \ std::int64_t distance; };\n\n// Only links between distinct components. Existing\
    \ edges never change.\nclass IncrementalWeightedForest {\n    using I = std::int64_t;\n\
    \    int columns;\n    std::vector<int> component,parent_size,level,up;\n    std::vector<I>\
    \ depth,total;\n    std::vector<WeightedForestDiameter> diam;\n    std::vector<std::vector<std::pair<int,I>>>\
    \ adj;\n\n    static std::size_t valid(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative incremental forest size\");\n        return static_cast<std::size_t>(n);\n\
    \    }\n    void check(int u) const {\n        if (u < 0 || static_cast<std::size_t>(u)\
    \ >= component.size())\n            throw std::out_of_range(\"incremental forest\
    \ vertex\");\n    }\n    int& ancestor(int u,int j) { return up[static_cast<std::size_t>(u)*columns+j];\
    \ }\n    int ancestor(int u,int j) const { return up[static_cast<std::size_t>(u)*columns+j];\
    \ }\n    int root(int u) const {\n        while (component[u] != u) u = component[u];\n\
    \        return u;\n    }\n    int climb(int u,int steps) const {\n        for\
    \ (int j = 0; steps; ++j,steps >>= 1) if (steps&1) u = ancestor(u,j);\n      \
    \  return u;\n    }\n    int lca(int u,int v) const {\n        if (level[u] <\
    \ level[v]) std::swap(u,v);\n        u = climb(u,level[u]-level[v]);\n       \
    \ if (u == v) return u;\n        for (int j = columns; j-- > 0;) if (ancestor(u,j)\
    \ != ancestor(v,j)) {\n            u = ancestor(u,j); v = ancestor(v,j);\n   \
    \     }\n        return ancestor(u,0);\n    }\n    I distance_in_tree(int u,int\
    \ v) const {\n        const I h = depth[lca(u,v)];\n        return (depth[u]-h)+(depth[v]-h);\n\
    \    }\n    WeightedForestFarthest far(int u,const WeightedForestDiameter& a)\
    \ const {\n        const auto x = distance_in_tree(u,a.u), y = distance_in_tree(u,a.v);\n\
    \        return x >= y ? WeightedForestFarthest{a.u,x} : WeightedForestFarthest{a.v,y};\n\
    \    }\n\npublic:\n    explicit IncrementalWeightedForest(int n)\n        : columns(std::max(1,static_cast<int>(std::bit_width(static_cast<unsigned>(valid(n)))))),\n\
    \          component(n),parent_size(n,1),level(n),depth(n),total(n),diam(n),adj(n)\
    \ {\n        if (static_cast<std::size_t>(n) > up.max_size()/columns)\n      \
    \      throw std::length_error(\"incremental forest lifting table\");\n      \
    \  up.resize(static_cast<std::size_t>(n)*columns);\n        std::iota(component.begin(),component.end(),0);\n\
    \        for (int v = 0; v < n; ++v) {\n            diam[v] = {v,v,0};\n     \
    \       for (int j = 0; j < columns; ++j) ancestor(v,j) = v;\n        }\n    }\n\
    \    bool connected(int u,int v) const { check(u); check(v); return root(u) ==\
    \ root(v); }\n    int component_size(int v) const { check(v); return parent_size[root(v)];\
    \ }\n    WeightedForestDiameter diameter(int v) const { check(v); return diam[root(v)];\
    \ }\n    WeightedForestFarthest farthest(int v) const { return far(v,diameter(v));\
    \ }\n\n    bool link(int u,int v,I length = 1) {\n        check(u); check(v);\n\
    \        if (length < 0) throw std::invalid_argument(\"negative forest edge length\"\
    );\n        int a = root(u), b = root(v);\n        if (a == b) return false;\n\
    \        constexpr I limit = std::numeric_limits<I>::max();\n        if (length\
    \ > limit-total[a] || total[b] > limit-total[a]-length)\n            throw std::overflow_error(\"\
    sum of component edge lengths\");\n        if (parent_size[a] < parent_size[b])\
    \ { std::swap(a,b); std::swap(u,v); }\n\n        const auto x = far(u,diam[a]),\
    \ y = far(v,diam[b]);\n        WeightedForestDiameter d{x.vertex,y.vertex,x.distance+length+y.distance};\n\
    \        if (diam[a].distance > d.distance) d = diam[a];\n        if (diam[b].distance\
    \ > d.distance) d = diam[b];\n\n        // Rebuild rooted information in the smaller\
    \ component, starting at\n        // the new attachment vertex, before adding\
    \ the bridge to adjacency.\n        struct Visit { int x,p; I edge; };\n     \
    \   std::vector<Visit> queue{ {v,u,length} };\n        queue.reserve(parent_size[b]);\n\
    \        for (std::size_t i = 0; i < queue.size(); ++i) {\n            const auto\
    \ [z,p,w] = queue[i];\n            level[z] = level[p]+1;\n            depth[z]\
    \ = depth[p]+w;\n            ancestor(z,0) = p;\n            for (int j = 1; j\
    \ < columns; ++j)\n                ancestor(z,j) = ancestor(ancestor(z,j-1),j-1);\n\
    \            for (auto [next,cost] : adj[z]) if (next != p) queue.push_back({next,z,cost});\n\
    \        }\n        adj[u].emplace_back(v,length); adj[v].emplace_back(u,length);\n\
    \        component[b] = a; parent_size[a] += parent_size[b];\n        total[a]\
    \ += total[b]+length; diam[a] = d;\n        return true;\n    }\n    std::optional<I>\
    \ distance(int u,int v) const {\n        if (!connected(u,v)) return std::nullopt;\n\
    \        return distance_in_tree(u,v);\n    }\n    std::optional<int> kth_on_path(int\
    \ u,int v,int k) const {\n        if (!connected(u,v) || k < 0) return std::nullopt;\n\
    \        const int a = lca(u,v),l = level[u]-level[a],r = level[v]-level[a];\n\
    \        if (k > l+r) return std::nullopt;\n        return k <= l ? climb(u,k)\
    \ : climb(v,l+r-k);\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_incremental_weighted_forest.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nint main()\
    \ {\n    std::mt19937 rng(624889);\n    for(int trial=0;trial<3700;++trial) {\n\
    \        const int n=1+rng()%45;\n        IncrementalWeightedForest f(n);\n  \
    \      std::vector<std::vector<std::pair<int,int>>> g(n);\n        auto bfs=[&](int\
    \ u) {\n            std::vector<int> dist(n,-1),parent(n,-1),queue{u};\n     \
    \       dist[u]=0;parent[u]=u;\n            for(std::size_t i=0;i<queue.size();++i)for(auto\
    \ [v,w]:g[queue[i]])if(dist[v]<0) {\n                dist[v]=dist[queue[i]]+w;parent[v]=queue[i];queue.push_back(v);\n\
    \            }\n            return std::pair{dist,parent};\n        };\n     \
    \   for(int q=0;q<55;++q) {\n            int u=rng()%n,v=rng()%n,w=rng()%20;\n\
    \            bool can=bfs(u).first[v]<0;\n            assert(f.link(u,v,w)==can);\n\
    \            if(can){g[u].emplace_back(v,w);g[v].emplace_back(u,w);}\n       \
    \     const int s=rng()%n,t=rng()%n;\n            auto [d,p]=bfs(s);\n       \
    \     assert(f.connected(s,t)==(d[t]>=0) && f.distance(s,t).value_or(-1)==d[t]);\n\
    \            if(d[t]>=0) {\n                std::vector<int> path{t};\n      \
    \          while(path.back()!=s)path.push_back(p[path.back()]);\n            \
    \    std::reverse(path.begin(),path.end());\n                int k=rng()%path.size();\n\
    \                assert(f.kth_on_path(s,t,k)==path[k] && !f.kth_on_path(s,t,path.size()));\n\
    \            }else assert(!f.kth_on_path(s,t,0));\n            const auto far=f.farthest(s);\n\
    \            assert(d[far.vertex]==far.distance && far.distance==*std::max_element(d.begin(),d.end()));\n\
    \            const auto dia=f.diameter(s);\n            assert(d[dia.u]>=0 &&\
    \ bfs(dia.u).first[dia.v]==dia.distance);\n            int best=0,c=0;\n     \
    \       for(int x=0;x<n;++x)if(d[x]>=0){\n                ++c; const auto row=bfs(x).first;\n\
    \                best=std::max(best,*std::max_element(row.begin(),row.end()));\n\
    \            }\n            assert(best==dia.distance && f.component_size(s)==c);\n\
    \        }\n    }\n    constexpr int n=131072;\n    IncrementalWeightedForest\
    \ balanced(n);\n    for(int len=1;len<n;len*=2)for(int l=0;l<n;l+=2*len)\n   \
    \     assert(balanced.link(l+len-1,l+len));\n    assert(balanced.distance(0,n-1)==n-1\
    \ && balanced.diameter(0).distance==n-1);\n    assert(balanced.kth_on_path(n-1,0,n/2)==n/2-1);\n\
    \    const auto max=std::numeric_limits<std::int64_t>::max();\n    IncrementalWeightedForest\
    \ extreme(3);\n    assert(extreme.link(0,1,max));\n    try{(void)extreme.link(1,2,1);assert(false);}catch(const\
    \ std::overflow_error&){}\n    assert(!extreme.connected(0,2));\n    assert(extreme.link(1,2,0)\
    \ && extreme.diameter(2).distance==max);\n}\n"
  code: "#include \"../daily/tree/IncrementalWeightedForest.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    std::mt19937\
    \ rng(624889);\n    for(int trial=0;trial<3700;++trial) {\n        const int n=1+rng()%45;\n\
    \        IncrementalWeightedForest f(n);\n        std::vector<std::vector<std::pair<int,int>>>\
    \ g(n);\n        auto bfs=[&](int u) {\n            std::vector<int> dist(n,-1),parent(n,-1),queue{u};\n\
    \            dist[u]=0;parent[u]=u;\n            for(std::size_t i=0;i<queue.size();++i)for(auto\
    \ [v,w]:g[queue[i]])if(dist[v]<0) {\n                dist[v]=dist[queue[i]]+w;parent[v]=queue[i];queue.push_back(v);\n\
    \            }\n            return std::pair{dist,parent};\n        };\n     \
    \   for(int q=0;q<55;++q) {\n            int u=rng()%n,v=rng()%n,w=rng()%20;\n\
    \            bool can=bfs(u).first[v]<0;\n            assert(f.link(u,v,w)==can);\n\
    \            if(can){g[u].emplace_back(v,w);g[v].emplace_back(u,w);}\n       \
    \     const int s=rng()%n,t=rng()%n;\n            auto [d,p]=bfs(s);\n       \
    \     assert(f.connected(s,t)==(d[t]>=0) && f.distance(s,t).value_or(-1)==d[t]);\n\
    \            if(d[t]>=0) {\n                std::vector<int> path{t};\n      \
    \          while(path.back()!=s)path.push_back(p[path.back()]);\n            \
    \    std::reverse(path.begin(),path.end());\n                int k=rng()%path.size();\n\
    \                assert(f.kth_on_path(s,t,k)==path[k] && !f.kth_on_path(s,t,path.size()));\n\
    \            }else assert(!f.kth_on_path(s,t,0));\n            const auto far=f.farthest(s);\n\
    \            assert(d[far.vertex]==far.distance && far.distance==*std::max_element(d.begin(),d.end()));\n\
    \            const auto dia=f.diameter(s);\n            assert(d[dia.u]>=0 &&\
    \ bfs(dia.u).first[dia.v]==dia.distance);\n            int best=0,c=0;\n     \
    \       for(int x=0;x<n;++x)if(d[x]>=0){\n                ++c; const auto row=bfs(x).first;\n\
    \                best=std::max(best,*std::max_element(row.begin(),row.end()));\n\
    \            }\n            assert(best==dia.distance && f.component_size(s)==c);\n\
    \        }\n    }\n    constexpr int n=131072;\n    IncrementalWeightedForest\
    \ balanced(n);\n    for(int len=1;len<n;len*=2)for(int l=0;l<n;l+=2*len)\n   \
    \     assert(balanced.link(l+len-1,l+len));\n    assert(balanced.distance(0,n-1)==n-1\
    \ && balanced.diameter(0).distance==n-1);\n    assert(balanced.kth_on_path(n-1,0,n/2)==n/2-1);\n\
    \    const auto max=std::numeric_limits<std::int64_t>::max();\n    IncrementalWeightedForest\
    \ extreme(3);\n    assert(extreme.link(0,1,max));\n    try{(void)extreme.link(1,2,1);assert(false);}catch(const\
    \ std::overflow_error&){}\n    assert(!extreme.connected(0,2));\n    assert(extreme.link(1,2,0)\
    \ && extreme.diameter(2).distance==max);\n}\n"
  dependsOn:
  - daily/tree/IncrementalWeightedForest.hpp
  isVerificationFile: false
  path: tests/daily_incremental_weighted_forest.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_incremental_weighted_forest.cpp
layout: document
redirect_from:
- /library/tests/daily_incremental_weighted_forest.cpp
- /library/tests/daily_incremental_weighted_forest.cpp.html
title: tests/daily_incremental_weighted_forest.cpp
---
