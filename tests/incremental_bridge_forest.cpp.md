---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/IncrementalBridgeForest.hpp
    title: "\u8FBA\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B\u6A4B\u30FB\u4E8C\u8FBA\
      \u9023\u7D50\u6210\u5206 (IncrementalBridgeForest)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/IncrementalBridgeForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalBridgeForest.hpp.html\n\
    \n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\n\n// Bridges under edge insertions\
    \ in an undirected multigraph.\nclass IncrementalBridgeForest {\n    // Separate\
    \ DSUs: ordinary connectivity never depends on forest orientation.\n    std::vector<int>\
    \ cc,ecc,anchor,parent,parent_edge,retired,path_a,path_b;\n    std::vector<std::uint64_t>\
    \ seen;\n    std::vector<bool> bridge;\n    std::uint64_t epoch=0;\n    int active=0;\n\
    \n    static std::size_t checked_size(int n) {\n        if(n<0) throw std::invalid_argument(\"\
    negative bridge forest size\");\n        return std::size_t(n);\n    }\n    void\
    \ check(int u) const {\n        if(u<0 || u>=int(cc.size())) throw std::out_of_range(\"\
    invalid vertex\");\n    }\n    static int find(std::vector<int>& rep,int u) {\n\
    \        int root=u;\n        while(rep[root]>=0) root=rep[root];\n        while(u!=root)\
    \ {\n            int p=rep[u];\n            rep[u]=root;\n            u=p;\n \
    \       }\n        return root;\n    }\n    static int unite(std::vector<int>&\
    \ rep,int a,int b) {\n        if(a==b) return a;\n        if(rep[a]>rep[b]) std::swap(a,b);\n\
    \        rep[a]+=rep[b];\n        rep[b]=a;\n        return a;\n    }\n    int\
    \ block(int v) {\n        return v==-1 ? -1 : anchor[find(ecc,v)];\n    }\n  \
    \  // Reverse both vertex and edge links on the path up the smaller forest.\n\
    \    void reroot(int v) {\n        int child=-1,child_edge=-1;\n        while(v!=-1)\
    \ {\n            const int above=block(parent[v]),edge=parent_edge[v];\n     \
    \       parent[v]=child;\n            parent_edge[v]=child_edge;\n           \
    \ child=v;\n            child_edge=edge;\n            v=above;\n        }\n  \
    \  }\n    void contract(int a,int b) {\n        ++epoch; // at most INT_MAX successful\
    \ edge insertions\n        path_a.clear(); path_b.clear();\n        int lca=-1;\n\
    \        auto step=[&](int& v,std::vector<int>& path) {\n            if(v==-1)\
    \ return false;\n            v=block(v);\n            path.push_back(v);\n   \
    \         if(seen[v]==epoch) {lca=v;return true;}\n            seen[v]=epoch;\n\
    \            v=parent[v];\n            return false;\n        };\n        while(!step(a,path_a)\
    \ && !step(b,path_b)) {}\n        int root=find(ecc,lca);\n        auto erase_path=[&](const\
    \ std::vector<int>& path) {\n            for(int v:path) {\n                if(v==lca)\
    \ break;\n                int id=parent_edge[v];\n                assert(id>=0\
    \ && bridge[id]);\n                bridge[id]=false;\n                --active;\n\
    \                retired.push_back(id);\n                root=unite(ecc,root,find(ecc,v));\n\
    \            }\n        };\n        erase_path(path_a);\n        erase_path(path_b);\n\
    \        // The DSU root is chosen by size; the physical forest node stays LCA.\n\
    \        anchor[root]=lca;\n    }\n\npublic:\n    explicit IncrementalBridgeForest(int\
    \ n)\n        : cc(checked_size(n),-1),ecc(cc.size(),-1),anchor(cc.size()),\n\
    \          parent(cc.size(),-1),parent_edge(cc.size(),-1),seen(cc.size()) {\n\
    \        std::iota(anchor.begin(),anchor.end(),0);\n    }\n    int connected_component(int\
    \ v) { check(v); return find(cc,v); }\n    int two_edge_component(int v) { check(v);\
    \ return block(v); }\n    bool connected(int u,int v) { return connected_component(u)==connected_component(v);\
    \ }\n    bool two_edge_connected(int u,int v) { return two_edge_component(u)==two_edge_component(v);\
    \ }\n    int bridge_count() const { return active; }\n    bool is_bridge(int id)\
    \ const { return bridge.at(id); }\n\n    // Retired IDs from the latest successful\
    \ add_edge, in unspecified order.\n    std::span<const int> last_retired() const\
    \ { return retired; }\n\n    int add_edge(int u,int v) {\n        check(u); check(v);\n\
    \        if(bridge.size()>=std::size_t(std::numeric_limits<int>::max()))\n   \
    \         throw std::length_error(\"too many bridge forest edges\");\n       \
    \ const int id=int(bridge.size());\n        bridge.push_back(false);\n       \
    \ retired.clear();\n        int a=block(u),b=block(v);\n        if(a==b) return\
    \ id;\n        int ca=find(cc,a),cb=find(cc,b);\n        if(ca==cb) contract(a,b);\n\
    \        else {\n            if(cc[ca]<cc[cb]) { std::swap(a,b); std::swap(ca,cb);\
    \ }\n            reroot(a);\n            parent[a]=b;\n            parent_edge[a]=id;\n\
    \            unite(cc,ca,cb);\n            bridge[id]=true;\n            ++active;\n\
    \        }\n        return id;\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"tests/incremental_bridge_forest.cpp\"\n\n#include <algorithm>\n#line 5 \"\
    tests/incremental_bridge_forest.cpp\"\n#include <queue>\n#include <random>\n\n\
    using eez::daily::IncrementalBridgeForest;\nusing Edges=std::vector<std::pair<int,int>>;\n\
    static std::vector<int> components(int n,const Edges& edges,\n               \
    \                   const std::vector<bool>& skip) {\n    std::vector<std::vector<int>>\
    \ g(n);\n    for(int i=0;i<int(edges.size());++i) if(!skip[i]) {\n        auto\
    \ [u,v]=edges[i]; g[u].push_back(v); g[v].push_back(u);\n    }\n    std::vector<int>\
    \ c(n,-1);\n    for(int s=0;s<n;++s) if(c[s]==-1) {\n        std::queue<int> q;\n\
    \        c[s]=s; q.push(s);\n        while(!q.empty()) {\n            int u=q.front();\
    \ q.pop();\n            for(int v:g[u]) if(c[v]==-1) {c[v]=s;q.push(v);}\n   \
    \     }\n    }\n    return c;\n}\nint main() {\n    std::mt19937 rng(73617);\n\
    \    for(int t=0;t<800;++t) {\n        int n=1+rng()%12;\n        IncrementalBridgeForest\
    \ g(n);\n        Edges edges;\n        std::vector<bool> previous;\n        for(int\
    \ q=0;q<70;++q) {\n            int u=rng()%n,v=rng()%n;\n            assert(g.add_edge(u,v)==q);\n\
    \            edges.emplace_back(u,v);\n            std::vector<bool> skip(edges.size()),actual(edges.size());\n\
    \            auto cc=components(n,edges,skip);\n            int count=0;\n   \
    \         std::vector<int> retired;\n            for(int i=0;i<int(edges.size());++i)\
    \ {\n                skip[i]=true;\n                auto cut=components(n,edges,skip);\n\
    \                skip[i]=false;\n                auto [a,b]=edges[i];\n      \
    \          bool bridge=cut[a]!=cut[b];\n                actual[i]=bridge;\n  \
    \              count+=int(bridge);\n                assert(g.is_bridge(i)==bridge);\n\
    \                if(i<q && previous[i] && !bridge) retired.push_back(i);\n   \
    \         }\n            assert(count==g.bridge_count());\n            std::vector<int>\
    \ reported(g.last_retired().begin(),g.last_retired().end());\n            std::sort(reported.begin(),reported.end());\n\
    \            assert(reported==retired);\n            auto block=components(n,edges,actual);\n\
    \            for(int a=0;a<n;++a) for(int b=0;b<n;++b) {\n                assert(g.connected(a,b)==(cc[a]==cc[b]));\n\
    \                assert(g.two_edge_connected(a,b)==(block[a]==block[b]));\n  \
    \          }\n            previous=std::move(actual);\n        }\n    }\n    const\
    \ int n=200000;\n    IncrementalBridgeForest line(n);\n    for(int v=1;v<n;++v)\
    \ assert(line.add_edge(v-1,v)==v-1);\n    assert(line.bridge_count()==n-1);\n\
    \    assert(line.add_edge(0,n-1)==n-1);\n    assert(line.bridge_count()==0 &&\
    \ line.last_retired().size()==std::size_t(n-1));\n    std::vector<bool> once(n-1);\n\
    \    for(int i:line.last_retired()) {\n        assert(0<=i && i<n-1 && !once[i]\
    \ && !line.is_bridge(i));\n        once[i]=true;\n    }\n    assert(line.add_edge(0,1)==n\
    \ && line.last_retired().empty());\n    assert(line.two_edge_connected(0,n-1));\n\
    \    // Join two equal-size paths at their ends opposite the chosen root\n   \
    \ // of the first path. This reverses a deep bridge-parent and edge chain.\n \
    \   IncrementalBridgeForest rerooted(n);\n    rerooted.add_edge(1,0);\n    for(int\
    \ v=2;v<n/2;++v) rerooted.add_edge(v-1,v);\n    for(int v=n/2+1;v<n;++v) rerooted.add_edge(v-1,v);\n\
    \    int joining=rerooted.add_edge(n/2-1,n/2);\n    assert(rerooted.is_bridge(joining)\
    \ && rerooted.bridge_count()==n-1);\n    rerooted.add_edge(0,n-1);\n    assert(rerooted.bridge_count()==0\
    \ && rerooted.last_retired().size()==std::size_t(n-1));\n    for(int i=0;i<n-1;++i)\
    \ assert(!rerooted.is_bridge(i));\n    IncrementalBridgeForest parallel(2);\n\
    \    assert(parallel.add_edge(0,1)==0 && parallel.is_bridge(0));\n    assert(parallel.add_edge(1,0)==1\
    \ && !parallel.is_bridge(0));\n    assert(parallel.last_retired().size()==1 &&\
    \ parallel.last_retired()[0]==0);\n    bool invalid=false;\n    try {parallel.add_edge(2,1);}\
    \ catch(const std::out_of_range&) {invalid=true;}\n    assert(invalid);\n    IncrementalBridgeForest\
    \ empty(0);\n    assert(empty.bridge_count()==0 && empty.last_retired().empty());\n\
    }\n"
  code: "#include \"../daily/graph/IncrementalBridgeForest.hpp\"\n\n#include <algorithm>\n\
    #include <cassert>\n#include <queue>\n#include <random>\n\nusing eez::daily::IncrementalBridgeForest;\n\
    using Edges=std::vector<std::pair<int,int>>;\nstatic std::vector<int> components(int\
    \ n,const Edges& edges,\n                                  const std::vector<bool>&\
    \ skip) {\n    std::vector<std::vector<int>> g(n);\n    for(int i=0;i<int(edges.size());++i)\
    \ if(!skip[i]) {\n        auto [u,v]=edges[i]; g[u].push_back(v); g[v].push_back(u);\n\
    \    }\n    std::vector<int> c(n,-1);\n    for(int s=0;s<n;++s) if(c[s]==-1) {\n\
    \        std::queue<int> q;\n        c[s]=s; q.push(s);\n        while(!q.empty())\
    \ {\n            int u=q.front(); q.pop();\n            for(int v:g[u]) if(c[v]==-1)\
    \ {c[v]=s;q.push(v);}\n        }\n    }\n    return c;\n}\nint main() {\n    std::mt19937\
    \ rng(73617);\n    for(int t=0;t<800;++t) {\n        int n=1+rng()%12;\n     \
    \   IncrementalBridgeForest g(n);\n        Edges edges;\n        std::vector<bool>\
    \ previous;\n        for(int q=0;q<70;++q) {\n            int u=rng()%n,v=rng()%n;\n\
    \            assert(g.add_edge(u,v)==q);\n            edges.emplace_back(u,v);\n\
    \            std::vector<bool> skip(edges.size()),actual(edges.size());\n    \
    \        auto cc=components(n,edges,skip);\n            int count=0;\n       \
    \     std::vector<int> retired;\n            for(int i=0;i<int(edges.size());++i)\
    \ {\n                skip[i]=true;\n                auto cut=components(n,edges,skip);\n\
    \                skip[i]=false;\n                auto [a,b]=edges[i];\n      \
    \          bool bridge=cut[a]!=cut[b];\n                actual[i]=bridge;\n  \
    \              count+=int(bridge);\n                assert(g.is_bridge(i)==bridge);\n\
    \                if(i<q && previous[i] && !bridge) retired.push_back(i);\n   \
    \         }\n            assert(count==g.bridge_count());\n            std::vector<int>\
    \ reported(g.last_retired().begin(),g.last_retired().end());\n            std::sort(reported.begin(),reported.end());\n\
    \            assert(reported==retired);\n            auto block=components(n,edges,actual);\n\
    \            for(int a=0;a<n;++a) for(int b=0;b<n;++b) {\n                assert(g.connected(a,b)==(cc[a]==cc[b]));\n\
    \                assert(g.two_edge_connected(a,b)==(block[a]==block[b]));\n  \
    \          }\n            previous=std::move(actual);\n        }\n    }\n    const\
    \ int n=200000;\n    IncrementalBridgeForest line(n);\n    for(int v=1;v<n;++v)\
    \ assert(line.add_edge(v-1,v)==v-1);\n    assert(line.bridge_count()==n-1);\n\
    \    assert(line.add_edge(0,n-1)==n-1);\n    assert(line.bridge_count()==0 &&\
    \ line.last_retired().size()==std::size_t(n-1));\n    std::vector<bool> once(n-1);\n\
    \    for(int i:line.last_retired()) {\n        assert(0<=i && i<n-1 && !once[i]\
    \ && !line.is_bridge(i));\n        once[i]=true;\n    }\n    assert(line.add_edge(0,1)==n\
    \ && line.last_retired().empty());\n    assert(line.two_edge_connected(0,n-1));\n\
    \    // Join two equal-size paths at their ends opposite the chosen root\n   \
    \ // of the first path. This reverses a deep bridge-parent and edge chain.\n \
    \   IncrementalBridgeForest rerooted(n);\n    rerooted.add_edge(1,0);\n    for(int\
    \ v=2;v<n/2;++v) rerooted.add_edge(v-1,v);\n    for(int v=n/2+1;v<n;++v) rerooted.add_edge(v-1,v);\n\
    \    int joining=rerooted.add_edge(n/2-1,n/2);\n    assert(rerooted.is_bridge(joining)\
    \ && rerooted.bridge_count()==n-1);\n    rerooted.add_edge(0,n-1);\n    assert(rerooted.bridge_count()==0\
    \ && rerooted.last_retired().size()==std::size_t(n-1));\n    for(int i=0;i<n-1;++i)\
    \ assert(!rerooted.is_bridge(i));\n    IncrementalBridgeForest parallel(2);\n\
    \    assert(parallel.add_edge(0,1)==0 && parallel.is_bridge(0));\n    assert(parallel.add_edge(1,0)==1\
    \ && !parallel.is_bridge(0));\n    assert(parallel.last_retired().size()==1 &&\
    \ parallel.last_retired()[0]==0);\n    bool invalid=false;\n    try {parallel.add_edge(2,1);}\
    \ catch(const std::out_of_range&) {invalid=true;}\n    assert(invalid);\n    IncrementalBridgeForest\
    \ empty(0);\n    assert(empty.bridge_count()==0 && empty.last_retired().empty());\n\
    }\n"
  dependsOn:
  - daily/graph/IncrementalBridgeForest.hpp
  isVerificationFile: false
  path: tests/incremental_bridge_forest.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/incremental_bridge_forest.cpp
layout: document
redirect_from:
- /library/tests/incremental_bridge_forest.cpp
- /library/tests/incremental_bridge_forest.cpp.html
title: tests/incremental_bridge_forest.cpp
---
