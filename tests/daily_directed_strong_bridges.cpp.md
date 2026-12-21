---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DirectedStrongBridges.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u5F37\u6A4B (DirectedStrongBridges)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/DominatorTree.hpp
    title: "\u652F\u914D\u6728 (DominatorTree)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/DirectedStrongBridges.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedStrongBridges.hpp.html\n\
    #line 2 \"daily/graph/DominatorTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DominatorTree.hpp.html\n\
    \n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Immediate dominators in a directed graph. Root maps to itself;\n// unreachable\
    \ vertices map to -1. Vertices are indexed from zero.\ninline std::vector<int>\
    \ dominator_tree(const std::vector<std::vector<int>>& graph,\n               \
    \                       int root) {\n    assert(graph.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \    const int n=int(graph.size());\n    assert(0<=root && root<n);\n    std::vector<int>\
    \ number(n,0), vertex{0,root}, parent{0,0};\n    number[root]=1;\n    {\n    \
    \    std::vector<std::pair<int,std::size_t>> stack;\n        stack.emplace_back(root,0);\n\
    \        while (!stack.empty()) {\n            auto& [v,i]=stack.back();\n   \
    \         if (i==graph[v].size()) { stack.pop_back(); continue; }\n          \
    \  const int u=graph[v][i++];\n            assert(0<=u && u<n);\n            if\
    \ (number[u]) continue;\n            number[u]=int(vertex.size());\n         \
    \   vertex.push_back(u);\n            parent.push_back(number[v]);\n         \
    \   stack.emplace_back(u,0);\n        }\n    }\n    const int size=int(vertex.size());\n\
    \    std::vector<std::vector<int>> pred(size), bucket(size);\n    for(int i=1;i<size;++i)\
    \ for(int u:graph[vertex[i]])\n        pred[number[u]].push_back(i); // every\
    \ successor of a reachable vertex is reachable\n\n    std::vector<int> semi(size),label(size),ancestor(size),idom(size),path;\n\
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
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\
    \n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #line 7 \"daily/graph/StronglyConnectedComponents.hpp\"\n\nnamespace eez::daily\
    \ {\n// Vertices are 0..n-1. IDs increase along every edge between distinct SCCs.\n\
    struct SCCIds { int count; std::vector<int> id; };\n\ninline SCCIds scc_ids(const\
    \ std::vector<std::vector<int>>& g) {\n    const int n = static_cast<int>(g.size());\n\
    \    std::vector<std::vector<int>> rev(n);\n    for (int v = 0; v < n; ++v) for\
    \ (int u : g[v]) rev.at(u).push_back(v);\n    std::vector<int> order, stack, id(n,\
    \ -1);\n    std::vector<unsigned char> seen(n);\n    std::vector<std::size_t>\
    \ next(n);\n    for (int s = 0; s < n; ++s) if (!seen[s]) {\n        seen[s] =\
    \ 1; stack.push_back(s);\n        while (!stack.empty()) {\n            int v\
    \ = stack.back();\n            if (next[v] == g[v].size()) { order.push_back(v);\
    \ stack.pop_back(); }\n            else if (int u = g[v][next[v]++]; !seen[u])\
    \ {\n                seen[u] = 1; stack.push_back(u);\n            }\n       \
    \ }\n    }\n    int k = 0;\n    std::reverse(order.begin(), order.end());\n  \
    \  for (int s : order) if (id[s] < 0) {\n        id[s] = k; stack.push_back(s);\n\
    \        while (!stack.empty()) {\n            int v = stack.back(); stack.pop_back();\n\
    \            for (int u : rev[v]) if (id[u] < 0) { id[u] = k; stack.push_back(u);\
    \ }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n}\n\nstruct\
    \ SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 7 \"daily/graph/DirectedStrongBridges.hpp\"\
    \n#include <span>\n#include <stdexcept>\n#line 11 \"daily/graph/DirectedStrongBridges.hpp\"\
    \n\nnamespace eez::daily {\nstruct DirectedStrongBridge {\n    std::size_t edge;\n\
    \    int root;\n    bool disconnects_from_root,disconnects_to_root;\n};\n\ninline\
    \ std::vector<DirectedStrongBridge> directed_strong_bridges(\n    int n,std::span<const\
    \ std::pair<int,int>> edges) {\n    using Id=std::size_t;\n    if(n<0) throw std::invalid_argument(\"\
    negative strong-bridge graph size\");\n    if(n==std::numeric_limits<int>::max())\
    \ throw std::length_error(\"strong-bridge graph size\");\n    std::vector<std::vector<int>>\
    \ g(n);\n    for(auto [u,v]:edges) {\n        if(u<0 || u>=n || v<0 || v>=n) throw\
    \ std::out_of_range(\"strong-bridge graph endpoint\");\n        g[u].push_back(v);\n\
    \    }\n    const auto scc=scc_ids(g);\n    std::vector<int> root(scc.count,-1),size(scc.count),local(n);\n\
    \    for(int v=0;v<n;++v) {\n        const int c=scc.id[v];\n        if(root[c]<0)\
    \ root[c]=v;\n        local[v]=size[c]++;\n    }\n    std::vector<std::vector<Id>>\
    \ inside(scc.count);\n    for(Id i=0;i<edges.size();++i) {\n        auto [u,v]=edges[i];\n\
    \        if(u!=v && scc.id[u]==scc.id[v]) inside[scc.id[u]].push_back(i);\n  \
    \  }\n    std::vector<unsigned char> flags(edges.size());\n    for(int c=0;c<scc.count;++c)\
    \ if(size[c]>1) {\n        const int k=size[c];\n        for(unsigned dir=0;dir<2;++dir)\
    \ {\n            std::vector<std::vector<int>> subgraph(k);\n            auto\
    \ local_arc=[&](Id i) {\n                auto [u,v]=edges[i];\n              \
    \  if(dir) std::swap(u,v);\n                return std::pair{local[u],local[v]};\n\
    \            };\n            for(Id i:inside[c]) {\n                const auto\
    \ [u,v]=local_arc(i);\n                subgraph[u].push_back(v);\n           \
    \ }\n            const auto parent=dominator_tree(subgraph,0);\n            std::vector<std::vector<int>>\
    \ child(k);\n            for(int v=1;v<k;++v) child[parent[v]].push_back(v);\n\
    \            std::vector<int> entry(k),exit(k);\n            std::vector<std::pair<int,Id>>\
    \ stack{{0,0}};\n            int timer=1;\n            while(!stack.empty()) {\n\
    \                auto& [v,i]=stack.back();\n                if(i==child[v].size())\
    \ {exit[v]=timer;stack.pop_back();}\n                else {\n                \
    \    const int u=child[v][i++];\n                    entry[u]=timer++;stack.emplace_back(u,0);\n\
    \                }\n            }\n            std::vector<unsigned char> count(k);\n\
    \            std::vector<Id> unique(k);\n            // If u is outside v's dominator\
    \ subtree, the root can reach u without\n            // visiting v. Each such\
    \ u->v is a distinct possible final edge.\n            for(Id i:inside[c]) {\n\
    \                const auto [u,v]=local_arc(i);\n                if(entry[v]<=entry[u]\
    \ && entry[u]<exit[v]) continue;\n                if(count[v]<2) {++count[v];unique[v]=i;}\n\
    \            }\n            for(int v=1;v<k;++v) if(count[v]==1) flags[unique[v]]|=1U<<dir;\n\
    \        }\n    }\n    std::vector<DirectedStrongBridge> result;\n    for(Id i=0;i<edges.size();++i)\
    \ if(flags[i])\n        result.push_back({i,root[scc.id[edges[i].first]],bool(flags[i]&1U),bool(flags[i]&2U)});\n\
    \    return result;\n}\n}  // namespace eez::daily\n#line 4 \"tests/daily_directed_strong_bridges.cpp\"\
    \n#include <random>\n#line 7 \"tests/daily_directed_strong_bridges.cpp\"\nusing\
    \ namespace eez::daily;\n\nint main() {\n    std::mt19937 gen(746928);\n    auto\
    \ r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<4900;++it)\
    \ {\n        const int n=1+r(9),m=r(30);\n        std::vector<std::pair<int,int>>\
    \ edges;\n        for(int i=0;i<m;++i) edges.emplace_back(r(n),r(n));\n      \
    \  auto reachable=[&](int src,int removed) {\n            std::vector<bool> seen(n);\n\
    \            std::vector<int> q{src};seen[src]=true;\n            for(std::size_t\
    \ i=0;i<q.size();++i) for(int e=0;e<m;++e) {\n                auto [u,v]=edges[e];\n\
    \                if(e!=removed && u==q[i] && !seen[v]) {seen[v]=true;q.push_back(v);}\n\
    \            }\n            return seen;\n        };\n        std::vector<std::vector<bool>>\
    \ old(n);\n        for(int u=0;u<n;++u) old[u]=reachable(u,-1);\n        const\
    \ auto got=directed_strong_bridges(n,edges);\n        std::size_t i=0;\n     \
    \   for(int e=0;e<m;++e) {\n            bool split=false;\n            std::vector<std::vector<bool>>\
    \ next(n);\n            for(int u=0;u<n;++u) next[u]=reachable(u,e);\n       \
    \     for(int u=0;u<n;++u) for(int v=0;v<n;++v)\n                if(old[u][v]\
    \ && old[v][u] && (!next[u][v] || !next[v][u])) split=true;\n            if(!split)\
    \ continue;\n            const auto [u,v]=edges[e];\n            int s=0;\n  \
    \          while(!old[u][s] || !old[s][u]) ++s;\n            assert(old[u][v]\
    \ && old[v][u]);\n            const auto x=got.at(i++);\n            assert(x.edge==static_cast<std::size_t>(e)\
    \ && x.root==s);\n            assert(x.disconnects_from_root==!next[s][v] && x.disconnects_to_root==!next[u][s]);\n\
    \            assert(x.disconnects_from_root || x.disconnects_to_root);\n     \
    \   }\n        assert(i==got.size());\n    }\n    const std::vector<std::pair<int,int>>\
    \ parallel{ {0,1}, {0,1}, {1,0}, {0,0}, {1,2} };\n    const auto a=directed_strong_bridges(3,parallel);\n\
    \    assert(a.size()==1 && a[0].edge==2 && !a[0].disconnects_from_root && a[0].disconnects_to_root);\n\
    \    constexpr int n=165000;\n    std::vector<std::pair<int,int>> cycle;\n   \
    \ for(int u=0;u<n;++u) cycle.emplace_back(u,(u+1)%n);\n    const auto all=directed_strong_bridges(n,cycle);\n\
    \    assert(all.size()==cycle.size());\n    for(int u=0;u<n;++u)\n        assert(all[u].disconnects_from_root==(u+1!=n)\
    \ && all[u].disconnects_to_root==(u!=0));\n}\n"
  code: "#include \"../daily/graph/DirectedStrongBridges.hpp\"\n#include <cassert>\n\
    #include <cstddef>\n#include <random>\n#include <utility>\n#include <vector>\n\
    using namespace eez::daily;\n\nint main() {\n    std::mt19937 gen(746928);\n \
    \   auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<4900;++it)\
    \ {\n        const int n=1+r(9),m=r(30);\n        std::vector<std::pair<int,int>>\
    \ edges;\n        for(int i=0;i<m;++i) edges.emplace_back(r(n),r(n));\n      \
    \  auto reachable=[&](int src,int removed) {\n            std::vector<bool> seen(n);\n\
    \            std::vector<int> q{src};seen[src]=true;\n            for(std::size_t\
    \ i=0;i<q.size();++i) for(int e=0;e<m;++e) {\n                auto [u,v]=edges[e];\n\
    \                if(e!=removed && u==q[i] && !seen[v]) {seen[v]=true;q.push_back(v);}\n\
    \            }\n            return seen;\n        };\n        std::vector<std::vector<bool>>\
    \ old(n);\n        for(int u=0;u<n;++u) old[u]=reachable(u,-1);\n        const\
    \ auto got=directed_strong_bridges(n,edges);\n        std::size_t i=0;\n     \
    \   for(int e=0;e<m;++e) {\n            bool split=false;\n            std::vector<std::vector<bool>>\
    \ next(n);\n            for(int u=0;u<n;++u) next[u]=reachable(u,e);\n       \
    \     for(int u=0;u<n;++u) for(int v=0;v<n;++v)\n                if(old[u][v]\
    \ && old[v][u] && (!next[u][v] || !next[v][u])) split=true;\n            if(!split)\
    \ continue;\n            const auto [u,v]=edges[e];\n            int s=0;\n  \
    \          while(!old[u][s] || !old[s][u]) ++s;\n            assert(old[u][v]\
    \ && old[v][u]);\n            const auto x=got.at(i++);\n            assert(x.edge==static_cast<std::size_t>(e)\
    \ && x.root==s);\n            assert(x.disconnects_from_root==!next[s][v] && x.disconnects_to_root==!next[u][s]);\n\
    \            assert(x.disconnects_from_root || x.disconnects_to_root);\n     \
    \   }\n        assert(i==got.size());\n    }\n    const std::vector<std::pair<int,int>>\
    \ parallel{ {0,1}, {0,1}, {1,0}, {0,0}, {1,2} };\n    const auto a=directed_strong_bridges(3,parallel);\n\
    \    assert(a.size()==1 && a[0].edge==2 && !a[0].disconnects_from_root && a[0].disconnects_to_root);\n\
    \    constexpr int n=165000;\n    std::vector<std::pair<int,int>> cycle;\n   \
    \ for(int u=0;u<n;++u) cycle.emplace_back(u,(u+1)%n);\n    const auto all=directed_strong_bridges(n,cycle);\n\
    \    assert(all.size()==cycle.size());\n    for(int u=0;u<n;++u)\n        assert(all[u].disconnects_from_root==(u+1!=n)\
    \ && all[u].disconnects_to_root==(u!=0));\n}\n"
  dependsOn:
  - daily/graph/DirectedStrongBridges.hpp
  - daily/graph/DominatorTree.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: tests/daily_directed_strong_bridges.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_directed_strong_bridges.cpp
layout: document
redirect_from:
- /library/tests/daily_directed_strong_bridges.cpp
- /library/tests/daily_directed_strong_bridges.cpp.html
title: tests/daily_directed_strong_bridges.cpp
---
