---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/KCoreDecomposition.hpp
    title: "k-core \u3068\u9000\u5316\u9806\u5E8F"
  - icon: ':warning:'
    path: fast/graph/EdgeTrussness.hpp
    title: "k-truss \u5206\u89E3\uFF1A\u5404\u8FBA\u3092\u652F\u3048\u308B\u4E09\u89D2\
      \u5F62"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/EdgeTrussness.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/EdgeTrussness.hpp.html\n\
    #line 2 \"daily/graph/KCoreDecomposition.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KCoreDecomposition.hpp.html\n\
    #include <algorithm>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct KCoreDecomposition\
    \ {\n    std::vector<int> core,order;\n    int degeneracy=0;\n};\n\ninline KCoreDecomposition\
    \ k_core_decomposition(\n    int n,std::span<const std::pair<int,int>> edges)\
    \ {\n    if (n<0) throw std::invalid_argument(\"negative graph size\");\n    if\
    \ (edges.size()>std::size_t(std::numeric_limits<int>::max()/2))\n        throw\
    \ std::length_error(\"too many core decomposition edges\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (auto [u,v]:edges) {\n        if (u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"core decomposition vertex\");\n        if (u==v) throw\
    \ std::invalid_argument(\"core decomposition self-loop\");\n        adj[u].push_back(v);\
    \ adj[v].push_back(u);\n    }\n    KCoreDecomposition r{std::vector<int>(n),std::vector<int>(n)};\n\
    \    auto& d=r.core; auto& order=r.order;\n    int max_deg=0;\n    for (int u=0;u<n;++u)\
    \ { d[u]=int(adj[u].size()); max_deg=std::max(max_deg,d[u]); }\n    std::vector<int>\
    \ first(std::size_t(max_deg)+1),pos(n);\n    for (int x:d) ++first[x];\n    for\
    \ (int x=0,i=0;x<=max_deg;++x) { int count=first[x]; first[x]=i; i+=count; }\n\
    \    auto next=first;\n    for (int u=0;u<n;++u) { pos[u]=next[d[u]]++; order[pos[u]]=u;\
    \ }\n    for (int u:order) {\n        for (int v:adj[u]) if (d[v]>d[u]) {\n  \
    \          const int j=first[d[v]]++, w=order[j];\n            std::swap(order[pos[v]],order[j]);\
    \ std::swap(pos[v],pos[w]);\n            --d[v];\n        }\n        r.degeneracy=std::max(r.degeneracy,d[u]);\n\
    \    }\n    return r;\n}\n\n} // namespace eez::daily\n#line 5 \"fast/graph/EdgeTrussness.hpp\"\
    \n#include <cstddef>\n#line 10 \"fast/graph/EdgeTrussness.hpp\"\n\nnamespace eez::fast\
    \ {\n\n// Per input edge, the largest k such that it survives (k-2)-triangle-support\
    \ peeling.\ninline std::vector<int> edge_trussness(int n, std::span<const std::pair<int,int>>\
    \ edges) {\n    using Arc = std::pair<int,int>; // (vertex, original edge id)\n\
    \    std::vector<std::vector<Arc>> out;\n    {\n        const auto kcore = eez::daily::k_core_decomposition(n,edges);\
    \ // also validates endpoints\n        std::vector<int> rank(n);\n        for\
    \ (int i=0; i<n; ++i) rank[kcore.order[i]]=i;\n        out.resize(n);\n      \
    \  for (int i=0; i<static_cast<int>(edges.size()); ++i) {\n            auto [u,v]\
    \ = edges[i];\n            if (rank[u]>rank[v]) std::swap(u,v);\n            out[u].push_back({v,i});\n\
    \        }\n    }\n    std::vector<int> mark(n,-1);\n    for (int u=0; u<n; ++u)\
    \ for (auto [v,id] : out[u]) {\n        (void)id;\n        if (mark[v]==u) throw\
    \ std::invalid_argument(\"parallel truss edges\");\n        mark[v]=u;\n    }\n\
    \    std::fill(mark.begin(),mark.end(),-1);\n    // Every triangle has a unique\
    \ first, middle and last vertex in degeneracy order.\n    auto triangles = [&](auto\
    \ emit) {\n        for (const auto& a : out) if (a.size()>1) {\n            for\
    \ (auto [v,id] : a) mark[v]=id;\n            for (auto [v,uv] : a) for (auto [w,vw]\
    \ : out[v])\n                if (mark[w]!=-1) emit(uv,vw,mark[w]);\n         \
    \   for (auto [v,id] : a) { (void)id; mark[v]=-1; }\n        }\n    };\n    const\
    \ int m=static_cast<int>(edges.size());\n    std::vector<int> support(m);\n  \
    \  triangles([&](int a,int b,int c) { ++support[a]; ++support[b]; ++support[c];\
    \ });\n    const int high = m ? *std::max_element(support.begin(),support.end())\
    \ : 0;\n    if (!high) return std::vector<int>(m,2);\n\n    using Partners = std::pair<int,int>;\n\
    \    std::vector<Partners> partner;\n    std::vector<std::size_t> start(edges.size()+1);\n\
    \    for (int i=0;i<m;++i) {\n        if (static_cast<std::size_t>(support[i])>partner.max_size()-start[i])\n\
    \            throw std::length_error(\"too many triangle incidences\");\n    \
    \    start[i+1]=start[i]+static_cast<std::size_t>(support[i]);\n    }\n    partner.resize(start.back());\n\
    \    {\n        auto at=start;\n        triangles([&](int a,int b,int c) {\n \
    \           partner[at[a]++]={b,c}; partner[at[b]++]={a,c}; partner[at[c]++]={a,b};\n\
    \        });\n    }\n\n    // The array order consists of buckets of nondecreasing\
    \ (clamped) support.\n    std::vector<int> first(static_cast<std::size_t>(high)+1),pos(m),order(m);\n\
    \    for (int s : support) ++first[s];\n    int prefix=0;\n    for (int& count\
    \ : first) { int size=count; count=prefix; prefix+=size; }\n    {\n        auto\
    \ at=first;\n        for (int e=0; e<m; ++e) { pos[e]=at[support[e]]++; order[pos[e]]=e;\
    \ }\n    }\n    for (int i=0;i<m;++i) {\n        const int e=order[i], level=support[e];\n\
    \        pos[e]=-1;\n        auto drop = [&](int a) {\n            const int s=support[a];\n\
    \            if (s<=level) return;\n            const int dst=first[s]++, old=pos[a],\
    \ b=order[dst];\n            std::swap(order[old],order[dst]);\n            pos[a]=dst;\
    \ pos[b]=old;\n            --support[a];\n        };\n        for (auto j=start[e];\
    \ j<start[e+1]; ++j) {\n            const auto [a,b]=partner[j];\n           \
    \ if (pos[a]!=-1 && pos[b]!=-1) { drop(a); drop(b); }\n        }\n    }\n    for\
    \ (int& s:support) s+=2;\n    return support;\n}\n\n} // namespace eez::fast\n\
    #line 3 \"tests/edge_trussness.cpp\"\n#include <cassert>\n#include <numeric>\n\
    #include <random>\n#line 9 \"tests/edge_trussness.cpp\"\n\nusing Edge=std::pair<int,int>;\n\
    using Edges=std::vector<Edge>;\nusing eez::fast::edge_trussness;\n\n// For every\
    \ k, repeatedly recount supports from a separate adjacency matrix\n// and discard,\
    \ simultaneously, all edges that fail the current threshold.\nstatic std::vector<int>\
    \ oracle(int n,const Edges& e) {\n    const int m=static_cast<int>(e.size());\n\
    \    std::vector<int> ret(m,2);\n    for (int k=3;k<=n;++k) {\n        std::vector<std::vector<bool>>\
    \ adj(n,std::vector<bool>(n));\n        for (auto [u,v]:e) adj[u][v]=adj[v][u]=true;\n\
    \        bool changed;\n        do {\n            changed=false;\n           \
    \ std::vector<int> del;\n            for (int i=0;i<m;++i) {\n               \
    \ auto [u,v]=e[i];\n                if (!adj[u][v]) continue;\n              \
    \  int c=0;\n                for (int w=0;w<n;++w) c+=adj[u][w]&&adj[v][w];\n\
    \                if (c<k-2) del.push_back(i);\n            }\n            for\
    \ (int i:del) {\n                auto [u,v]=e[i]; adj[u][v]=adj[v][u]=false; changed=true;\n\
    \            }\n        } while (changed);\n        for (int i=0;i<m;++i) {\n\
    \            auto [u,v]=e[i];\n            if (adj[u][v]) ret[i]=k;\n        }\n\
    \    }\n    return ret;\n}\nstatic void same(int n,const Edges& edges,int want)\
    \ {\n    auto r=edge_trussness(n,edges);\n    assert(r==std::vector<int>(edges.size(),want));\n\
    }\n\nint main(){\n    assert(edge_trussness(0,{}).empty());\n    bool neg=false,\
    \ vertex=false, loop=false, parallel=false;\n    try { edge_trussness(-1,{});\
    \ } catch (const std::invalid_argument&) { neg=true; }\n    try { edge_trussness(5,Edges{\
    \ {5,0} }); } catch (const std::out_of_range&) { vertex=true; }\n    try { edge_trussness(4,Edges{\
    \ {0,1},{3,3} }); } catch (const std::invalid_argument&) { loop=true; }\n    try\
    \ { edge_trussness(4,Edges{ {1,2},{2,0},{2,1} }); } catch (const std::invalid_argument&)\
    \ { parallel=true; }\n    assert(neg&&vertex&&loop&&parallel);\n    Edges diamond{\
    \ {0,1},{1,2},{2,0},{0,3},{1,3},{3,4} };\n    assert(edge_trussness(5,diamond)==std::vector<int>({3,3,3,3,3,2}));\n\
    \    std::mt19937 g(712367);\n    for(int t=0;t<800;++t){\n        int n=1+int(g()%19),p=int(g()%101);\n\
    \        Edges e;\n        for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) if(int(g()%100)<p)\n\
    \            e.push_back((g()&1)?Edge{i,j}:Edge{j,i});\n        std::shuffle(e.begin(),e.end(),g);\n\
    \        assert(edge_trussness(n,e)==oracle(n,e));\n    }\n    Edges clique,bipartite,book{\
    \ {0,1} },path;\n    for(int i=0;i<105;++i) for(int j=i+1;j<105;++j) clique.push_back({i,j});\n\
    \    same(105,clique,105);\n    for(int i=0;i<160;++i) for(int j=0;j<160;++j)\
    \ bipartite.push_back({i,160+j});\n    same(320,bipartite,2);\n    for(int i=2;i<30002;++i)\
    \ {book.push_back({0,i}); book.push_back({1,i});}\n    same(30002,book,3);\n \
    \   for(int i=0;i<100000;++i) path.push_back({i,i+1});\n    same(100001,path,2);\n\
    \    // Chain of K4s sharing edges, with one bridge and an isolated triangle.\n\
    \    Edges chain;\n    const int cliques=4100;\n    for(int i=0;i<cliques;++i)\
    \ {\n        int u=2*i;\n        for(int a=0;a<4;++a) for(int b=a+1;b<4;++b)\n\
    \            if(i==0 || !(a==0 && b==1)) chain.push_back({u+a,u+b});\n    }\n\
    \    const int x=2*cliques+2;\n    const auto count=chain.size();\n    chain.insert(chain.end(),{Edge{x-1,x},Edge{x,x+1},Edge{x+1,x+2},Edge{x+2,x}});\n\
    \    auto c=edge_trussness(x+3,chain);\n    assert(std::all_of(c.begin(),c.begin()+count,[](int\
    \ z){return z==4;}));\n    assert(c[count]==2 && c[count+1]==3 && c[count+2]==3\
    \ && c[count+3]==3);\n}\n"
  code: "#include \"../fast/graph/EdgeTrussness.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nusing Edge=std::pair<int,int>;\nusing Edges=std::vector<Edge>;\n\
    using eez::fast::edge_trussness;\n\n// For every k, repeatedly recount supports\
    \ from a separate adjacency matrix\n// and discard, simultaneously, all edges\
    \ that fail the current threshold.\nstatic std::vector<int> oracle(int n,const\
    \ Edges& e) {\n    const int m=static_cast<int>(e.size());\n    std::vector<int>\
    \ ret(m,2);\n    for (int k=3;k<=n;++k) {\n        std::vector<std::vector<bool>>\
    \ adj(n,std::vector<bool>(n));\n        for (auto [u,v]:e) adj[u][v]=adj[v][u]=true;\n\
    \        bool changed;\n        do {\n            changed=false;\n           \
    \ std::vector<int> del;\n            for (int i=0;i<m;++i) {\n               \
    \ auto [u,v]=e[i];\n                if (!adj[u][v]) continue;\n              \
    \  int c=0;\n                for (int w=0;w<n;++w) c+=adj[u][w]&&adj[v][w];\n\
    \                if (c<k-2) del.push_back(i);\n            }\n            for\
    \ (int i:del) {\n                auto [u,v]=e[i]; adj[u][v]=adj[v][u]=false; changed=true;\n\
    \            }\n        } while (changed);\n        for (int i=0;i<m;++i) {\n\
    \            auto [u,v]=e[i];\n            if (adj[u][v]) ret[i]=k;\n        }\n\
    \    }\n    return ret;\n}\nstatic void same(int n,const Edges& edges,int want)\
    \ {\n    auto r=edge_trussness(n,edges);\n    assert(r==std::vector<int>(edges.size(),want));\n\
    }\n\nint main(){\n    assert(edge_trussness(0,{}).empty());\n    bool neg=false,\
    \ vertex=false, loop=false, parallel=false;\n    try { edge_trussness(-1,{});\
    \ } catch (const std::invalid_argument&) { neg=true; }\n    try { edge_trussness(5,Edges{\
    \ {5,0} }); } catch (const std::out_of_range&) { vertex=true; }\n    try { edge_trussness(4,Edges{\
    \ {0,1},{3,3} }); } catch (const std::invalid_argument&) { loop=true; }\n    try\
    \ { edge_trussness(4,Edges{ {1,2},{2,0},{2,1} }); } catch (const std::invalid_argument&)\
    \ { parallel=true; }\n    assert(neg&&vertex&&loop&&parallel);\n    Edges diamond{\
    \ {0,1},{1,2},{2,0},{0,3},{1,3},{3,4} };\n    assert(edge_trussness(5,diamond)==std::vector<int>({3,3,3,3,3,2}));\n\
    \    std::mt19937 g(712367);\n    for(int t=0;t<800;++t){\n        int n=1+int(g()%19),p=int(g()%101);\n\
    \        Edges e;\n        for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) if(int(g()%100)<p)\n\
    \            e.push_back((g()&1)?Edge{i,j}:Edge{j,i});\n        std::shuffle(e.begin(),e.end(),g);\n\
    \        assert(edge_trussness(n,e)==oracle(n,e));\n    }\n    Edges clique,bipartite,book{\
    \ {0,1} },path;\n    for(int i=0;i<105;++i) for(int j=i+1;j<105;++j) clique.push_back({i,j});\n\
    \    same(105,clique,105);\n    for(int i=0;i<160;++i) for(int j=0;j<160;++j)\
    \ bipartite.push_back({i,160+j});\n    same(320,bipartite,2);\n    for(int i=2;i<30002;++i)\
    \ {book.push_back({0,i}); book.push_back({1,i});}\n    same(30002,book,3);\n \
    \   for(int i=0;i<100000;++i) path.push_back({i,i+1});\n    same(100001,path,2);\n\
    \    // Chain of K4s sharing edges, with one bridge and an isolated triangle.\n\
    \    Edges chain;\n    const int cliques=4100;\n    for(int i=0;i<cliques;++i)\
    \ {\n        int u=2*i;\n        for(int a=0;a<4;++a) for(int b=a+1;b<4;++b)\n\
    \            if(i==0 || !(a==0 && b==1)) chain.push_back({u+a,u+b});\n    }\n\
    \    const int x=2*cliques+2;\n    const auto count=chain.size();\n    chain.insert(chain.end(),{Edge{x-1,x},Edge{x,x+1},Edge{x+1,x+2},Edge{x+2,x}});\n\
    \    auto c=edge_trussness(x+3,chain);\n    assert(std::all_of(c.begin(),c.begin()+count,[](int\
    \ z){return z==4;}));\n    assert(c[count]==2 && c[count+1]==3 && c[count+2]==3\
    \ && c[count+3]==3);\n}\n"
  dependsOn:
  - fast/graph/EdgeTrussness.hpp
  - daily/graph/KCoreDecomposition.hpp
  isVerificationFile: false
  path: tests/edge_trussness.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/edge_trussness.cpp
layout: document
redirect_from:
- /library/tests/edge_trussness.cpp
- /library/tests/edge_trussness.cpp.html
title: tests/edge_trussness.cpp
---
