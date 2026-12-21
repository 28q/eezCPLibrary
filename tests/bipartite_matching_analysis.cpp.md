---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatchingAnalysis.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u306E\u5FC5\u9808\
      \u8FBA\u30FB\u4EFB\u610F\u8FBA\u30FB\u4E0D\u4F7F\u7528\u8FBA (BipartiteMatchingAnalysis)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/BipartiteMatchingAnalysis.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatchingAnalysis.hpp.html\n\
    \n#line 2 \"daily/graph/BipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <span>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct BipartiteMatching {\n    // Edge ID at each vertex, or -1 if it\
    \ is unmatched.\n    std::vector<int> left_edge, right_edge;\n    std::vector<int>\
    \ edge_ids, left_cover, right_cover;\n};\n\ninline BipartiteMatching bipartite_matching(\n\
    \    int nl,int nr,std::span<const std::pair<int,int>> edges) {\n    constexpr\
    \ int inf=std::numeric_limits<int>::max();\n    if(nl<0 || nr<0) throw std::invalid_argument(\"\
    negative bipartite size\");\n    if (nl==inf || edges.size()>std::size_t(inf))\n\
    \        throw std::length_error(\"bipartite graph too large\");\n    std::vector<std::vector<int>>\
    \ adj(nl);\n    for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
    \        if(u<0 || u>=nl || v<0 || v>=nr)\n            throw std::out_of_range(\"\
    invalid bipartite endpoint\");\n        adj[u].push_back(id);\n    }\n\n    std::vector<int>\
    \ left(nl,-1),right(nr,-1),dist(nl),queue,stack,path;\n    std::vector<std::size_t>\
    \ cursor(nl);\n    // Hopcroft-Karp; find the shortest augmenting length in left-vertex\
    \ layers.\n    for (;;) {\n        std::fill(dist.begin(),dist.end(),inf);\n \
    \       queue.clear();\n        for(int u=0;u<nl;++u) if(left[u]==-1) {dist[u]=0;queue.push_back(u);}\n\
    \        int limit=inf;\n        for(std::size_t i=0;i<queue.size();++i) {\n \
    \           int u=queue[i];\n            if(dist[u]>=limit) break;\n         \
    \   for(int id:adj[u]) {\n                int other=right[edges[id].second];\n\
    \                if(other==-1) limit=dist[u]+1;\n                else {\n    \
    \                int w=edges[other].first;\n                    if(dist[w]==inf)\
    \ {dist[w]=dist[u]+1;queue.push_back(w);}\n                }\n            }\n\
    \        }\n        if(limit==inf) break;\n        std::fill(cursor.begin(),cursor.end(),0);\n\
    \        for(int start=0;start<nl;++start) if(left[start]==-1 && dist[start]==0)\
    \ {\n            stack.clear(); path.clear(); stack.push_back(start);\n      \
    \      while(!stack.empty()) {\n                int u=stack.back();\n        \
    \        if(cursor[u]==adj[u].size()) {\n                    dist[u]=inf;\n  \
    \                  stack.pop_back();\n                    if(!path.empty()) path.pop_back();\n\
    \                    continue;\n                }\n                int id=adj[u][cursor[u]++],\
    \ other=right[edges[id].second];\n                if(other==-1) {\n          \
    \          if(dist[u]+1!=limit) continue;\n                    path.push_back(id);\n\
    \                    for(int e:path) {\n                        auto [a,b]=edges[e];\n\
    \                        left[a]=right[b]=e;\n                    }\n        \
    \            break;\n                }\n                const int w=edges[other].first;\n\
    \                if(dist[u]+1<limit && dist[w]==dist[u]+1) {\n               \
    \     path.push_back(id);\n                    stack.push_back(w);\n         \
    \       }\n            }\n        }\n    }\n\n    // From free left vertices,\
    \ traverse unmatched L->R and matched R->L arcs.\n    std::vector<bool> reach_l(nl),\
    \ reach_r(nr);\n    queue.clear();\n    for (int u=0;u<nl;++u) if (left[u]==-1)\
    \ {\n        reach_l[u]=true;\n        queue.push_back(u);\n    }\n    for (std::size_t\
    \ i=0;i<queue.size();++i) {\n        int u=queue[i];\n        for (int e:adj[u])\
    \ {\n            int v=edges[e].second;\n            if (e==left[u] || reach_r[v])\
    \ continue;\n            reach_r[v]=true;\n            if (right[v]!=-1) {\n \
    \               int w=edges[right[v]].first;\n                if (!reach_l[w])\
    \ { reach_l[w]=true; queue.push_back(w); }\n            }\n        }\n    }\n\
    \    BipartiteMatching result{std::move(left), std::move(right), {}, {}, {}};\n\
    \    for (int u=0;u<nl;++u) {\n        if (result.left_edge[u]!=-1) result.edge_ids.push_back(result.left_edge[u]);\n\
    \        if (!reach_l[u]) result.left_cover.push_back(u);\n    }\n    for (int\
    \ v=0;v<nr;++v) if (reach_r[v]) result.right_cover.push_back(v);\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 11 \"daily/graph/BipartiteMatchingAnalysis.hpp\"\
    \n\nnamespace eez::daily {\n\nenum class MatchingEdge { never, optional, forced\
    \ };\nstruct BipartiteMatchingAnalysis {\n    std::vector<int> matching;\n   \
    \ std::vector<MatchingEdge> status;\n};\n\n// Input edge IDs are their indices,\
    \ including parallel edges.\ninline BipartiteMatchingAnalysis analyze_bipartite_matching(\n\
    \    int nl,int nr,std::span<const std::pair<int,int>> edges) {\n    if (nl<0\
    \ || nr<0) throw std::invalid_argument(\"negative bipartite size\");\n    if (nl>std::numeric_limits<int>::max()-2-nr)\n\
    \        throw std::length_error(\"bipartite graph too large\");\n    auto match=bipartite_matching(nl,nr,edges);\n\
    \    const auto& left=match.left_edge;\n    const auto& right=match.right_edge;\n\
    \    // Residual arcs of the unit flow network. Keep source/sink arcs: they\n\
    \    // account for exchanging which vertices are left unmatched.\n    const int\
    \ s=nl+nr,t=s+1,n=t+1;\n    std::vector<std::vector<int>> forward(n),backward(n);\n\
    \    auto arc=[&](int u,int v,bool matched) {\n        if(matched) std::swap(u,v);\n\
    \        forward[u].push_back(v);\n        backward[v].push_back(u);\n    };\n\
    \    for(int u=0;u<nl;++u) arc(s,u,left[u]!=-1);\n    for(int v=0;v<nr;++v) arc(nl+v,t,right[v]!=-1);\n\
    \    for(int id=0;id<int(edges.size());++id) {\n        auto [u,v]=edges[id];\n\
    \        arc(u,nl+v,left[u]==id);\n    }\n\n    // Iterative Kosaraju SCC.\n \
    \   std::vector<bool> seen(n);\n    std::vector<int> finish,stack,component(n,-1);\n\
    \    std::vector<std::pair<int,std::size_t>> dfs;\n    for(int v=0;v<n;++v) if(!seen[v])\
    \ {\n        seen[v]=true; dfs.emplace_back(v,0);\n        while(!dfs.empty())\
    \ {\n            auto& [u,i]=dfs.back();\n            if(i==forward[u].size())\
    \ {finish.push_back(u);dfs.pop_back();continue;}\n            int w=forward[u][i++];\n\
    \            if(!seen[w]) {seen[w]=true;dfs.emplace_back(w,0);}\n        }\n \
    \   }\n    for(auto i=finish.rbegin();i!=finish.rend();++i) if(component[*i]==-1)\
    \ {\n        component[*i]=*i; stack.push_back(*i);\n        while(!stack.empty())\
    \ {\n            int u=stack.back(); stack.pop_back();\n            for(int w:backward[u])\
    \ if(component[w]==-1) {\n                component[w]=*i;\n                stack.push_back(w);\n\
    \            }\n        }\n    }\n    BipartiteMatchingAnalysis result;\n    result.matching=std::move(match.edge_ids);\n\
    \    result.status.reserve(edges.size());\n    for(int id=0;id<int(edges.size());++id)\
    \ {\n        auto [u,v]=edges[id];\n        result.status.push_back(component[u]==component[nl+v]\
    \ ? MatchingEdge::optional :\n                                left[u]==id ? MatchingEdge::forced\
    \ : MatchingEdge::never);\n    }\n    return result;\n}\n\n} // namespace eez::daily\n\
    #line 2 \"tests/bipartite_matching_analysis.cpp\"\n\n#include <cassert>\n#include\
    \ <cstdint>\n#include <random>\n\nusing eez::daily::MatchingEdge;\nusing eez::daily::analyze_bipartite_matching;\n\
    using Edges=std::vector<std::pair<int,int>>;\n\nstatic void check(int nl,int nr,const\
    \ Edges& edges) {\n    auto got=analyze_bipartite_matching(nl,nr,edges);\n   \
    \ int best=-1;\n    std::uint64_t either=0,both=0;\n    auto visit=[&](auto&&\
    \ self,int u,unsigned occupied,int n,std::uint64_t mask) -> void {\n        if(u==nl)\
    \ {\n            if(n>best) {best=n;either=both=mask;}\n            else if(n==best)\
    \ {either|=mask;both&=mask;}\n            return;\n        }\n        self(self,u+1,occupied,n,mask);\n\
    \        for(int id=0;id<int(edges.size());++id) {\n            auto [a,b]=edges[id];\n\
    \            if(a==u && ((occupied>>b)&1u)==0)\n                self(self,u+1,occupied|(1u<<b),n+1,mask|(std::uint64_t(1)<<id));\n\
    \        }\n    };\n    visit(visit,0,0,0,0);\n    assert(int(got.matching.size())==best);\n\
    \    std::vector<bool> left(nl),right(nr);\n    for(int id:got.matching) {\n \
    \       assert(0<=id && id<int(edges.size()));\n        auto [u,v]=edges[id];\n\
    \        assert(!left[u] && !right[v]);\n        left[u]=right[v]=true;\n    }\n\
    \    assert(got.status.size()==edges.size());\n    for(int id=0;id<int(edges.size());++id)\
    \ {\n        auto want=(both>>id)&1u ? MatchingEdge::forced :\n              \
    \    (either>>id)&1u ? MatchingEdge::optional : MatchingEdge::never;\n       \
    \ assert(got.status[id]==want);\n    }\n}\nint main() {\n    for(int nl=0;nl<=3;++nl)\
    \ for(int nr=0;nr<=3;++nr)\n        for(int mask=0;mask<(1<<(nl*nr));++mask) {\n\
    \            Edges edges;\n            for(int i=0;i<nl;++i) for(int j=0;j<nr;++j)\n\
    \                if((mask>>(i*nr+j))&1) edges.emplace_back(i,j);\n           \
    \ check(nl,nr,edges);\n        }\n    std::mt19937 rng(109722);\n    for(int t=0;t<9000;++t)\
    \ {\n        int nl=rng()%6,nr=rng()%6,m=nl&&nr?rng()%18:0;\n        Edges e;\n\
    \        for(int j=0;j<m;++j) e.emplace_back(rng()%nl,rng()%nr);\n        check(nl,nr,e);\n\
    \    }\n    const int n=100000;\n    Edges long_path{{0,0},{0,n-1}};\n    for(int\
    \ u=1;u<n-1;++u) {\n        long_path.emplace_back(u,u);\n        long_path.emplace_back(u,u-1);\n\
    \    }\n    long_path.emplace_back(n-1,n-2);\n    auto perfect=analyze_bipartite_matching(n,n,long_path);\n\
    \    assert(int(perfect.matching.size())==n);\n    assert(std::count(perfect.status.begin(),perfect.status.end(),MatchingEdge::forced)==n);\n\
    \    assert(std::count(perfect.status.begin(),perfect.status.end(),MatchingEdge::never)==n-1);\n\
    \    assert(std::count(perfect.status.begin(),perfect.status.end(),MatchingEdge::optional)==0);\n\
    \    bool bad=false;\n    try { const Edges e{{1,0}}; analyze_bipartite_matching(1,1,e);\
    \ }\n    catch(const std::out_of_range&) {bad=true;}\n    assert(bad);\n}\n"
  code: "#include \"../daily/graph/BipartiteMatchingAnalysis.hpp\"\n\n#include <cassert>\n\
    #include <cstdint>\n#include <random>\n\nusing eez::daily::MatchingEdge;\nusing\
    \ eez::daily::analyze_bipartite_matching;\nusing Edges=std::vector<std::pair<int,int>>;\n\
    \nstatic void check(int nl,int nr,const Edges& edges) {\n    auto got=analyze_bipartite_matching(nl,nr,edges);\n\
    \    int best=-1;\n    std::uint64_t either=0,both=0;\n    auto visit=[&](auto&&\
    \ self,int u,unsigned occupied,int n,std::uint64_t mask) -> void {\n        if(u==nl)\
    \ {\n            if(n>best) {best=n;either=both=mask;}\n            else if(n==best)\
    \ {either|=mask;both&=mask;}\n            return;\n        }\n        self(self,u+1,occupied,n,mask);\n\
    \        for(int id=0;id<int(edges.size());++id) {\n            auto [a,b]=edges[id];\n\
    \            if(a==u && ((occupied>>b)&1u)==0)\n                self(self,u+1,occupied|(1u<<b),n+1,mask|(std::uint64_t(1)<<id));\n\
    \        }\n    };\n    visit(visit,0,0,0,0);\n    assert(int(got.matching.size())==best);\n\
    \    std::vector<bool> left(nl),right(nr);\n    for(int id:got.matching) {\n \
    \       assert(0<=id && id<int(edges.size()));\n        auto [u,v]=edges[id];\n\
    \        assert(!left[u] && !right[v]);\n        left[u]=right[v]=true;\n    }\n\
    \    assert(got.status.size()==edges.size());\n    for(int id=0;id<int(edges.size());++id)\
    \ {\n        auto want=(both>>id)&1u ? MatchingEdge::forced :\n              \
    \    (either>>id)&1u ? MatchingEdge::optional : MatchingEdge::never;\n       \
    \ assert(got.status[id]==want);\n    }\n}\nint main() {\n    for(int nl=0;nl<=3;++nl)\
    \ for(int nr=0;nr<=3;++nr)\n        for(int mask=0;mask<(1<<(nl*nr));++mask) {\n\
    \            Edges edges;\n            for(int i=0;i<nl;++i) for(int j=0;j<nr;++j)\n\
    \                if((mask>>(i*nr+j))&1) edges.emplace_back(i,j);\n           \
    \ check(nl,nr,edges);\n        }\n    std::mt19937 rng(109722);\n    for(int t=0;t<9000;++t)\
    \ {\n        int nl=rng()%6,nr=rng()%6,m=nl&&nr?rng()%18:0;\n        Edges e;\n\
    \        for(int j=0;j<m;++j) e.emplace_back(rng()%nl,rng()%nr);\n        check(nl,nr,e);\n\
    \    }\n    const int n=100000;\n    Edges long_path{{0,0},{0,n-1}};\n    for(int\
    \ u=1;u<n-1;++u) {\n        long_path.emplace_back(u,u);\n        long_path.emplace_back(u,u-1);\n\
    \    }\n    long_path.emplace_back(n-1,n-2);\n    auto perfect=analyze_bipartite_matching(n,n,long_path);\n\
    \    assert(int(perfect.matching.size())==n);\n    assert(std::count(perfect.status.begin(),perfect.status.end(),MatchingEdge::forced)==n);\n\
    \    assert(std::count(perfect.status.begin(),perfect.status.end(),MatchingEdge::never)==n-1);\n\
    \    assert(std::count(perfect.status.begin(),perfect.status.end(),MatchingEdge::optional)==0);\n\
    \    bool bad=false;\n    try { const Edges e{{1,0}}; analyze_bipartite_matching(1,1,e);\
    \ }\n    catch(const std::out_of_range&) {bad=true;}\n    assert(bad);\n}\n"
  dependsOn:
  - daily/graph/BipartiteMatchingAnalysis.hpp
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: tests/bipartite_matching_analysis.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/bipartite_matching_analysis.cpp
layout: document
redirect_from:
- /library/tests/bipartite_matching_analysis.cpp
- /library/tests/bipartite_matching_analysis.cpp.html
title: tests/bipartite_matching_analysis.cpp
---
