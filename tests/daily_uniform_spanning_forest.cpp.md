---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/UniformSpanningForest.hpp
    title: "\u4E00\u69D8\u5168\u57DF\u68EE\u306E\u4E71\u629E\u751F\u6210 (UniformSpanningForest)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/UniformSpanningForest.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/UniformSpanningForest.hpp.html\n\
    #include <cstddef>\n#include <random>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\nstruct UniformSpanningForest\
    \ {\n    std::vector<int> roots,parent;\n    std::vector<std::size_t> parent_edge,edges;\n\
    };\n\ntemplate<std::uniform_random_bit_generator RNG>\nUniformSpanningForest sample_uniform_spanning_forest(\n\
    \    int n,std::span<const std::pair<int,int>> edges,RNG& rng) {\n    using Id=std::size_t;\n\
    \    if(n<0) throw std::invalid_argument(\"negative spanning forest size\");\n\
    \    const Id nil=edges.size();\n    std::vector<std::vector<Id>> adjacency(n);\n\
    \    for(Id i=0;i<edges.size();++i) {\n        auto [u,v]=edges[i];\n        if(u<0\
    \ || u>=n || v<0 || v>=n) throw std::out_of_range(\"spanning forest edge\");\n\
    \        if(u!=v) {adjacency[u].push_back(i);adjacency[v].push_back(i);}\n   \
    \ }\n    auto other=[&](Id e,int u){return edges[e].first==u?edges[e].second:edges[e].first;};\n\
    \    UniformSpanningForest result{{},std::vector<int>(n,-1),std::vector<Id>(n,nil),{}};\n\
    \    std::vector<bool> seen(n),fixed(n);\n    std::vector<int> queue;\n    for(int\
    \ s=0;s<n;++s) if(!seen[s]) {\n        queue.assign(1,s);seen[s]=fixed[s]=true;result.roots.push_back(s);\n\
    \        Id nonloop_edges=0;\n        for(Id j=0;j<queue.size();++j) {\n     \
    \       const int u=queue[j];\n            for(Id e:adjacency[u]) {\n        \
    \        const int v=other(e,u);\n                if(u<v) ++nonloop_edges;\n \
    \               if(!seen[v]) {seen[v]=true;queue.push_back(v);result.parent_edge[v]=e;}\n\
    \            }\n        }\n        // A tree component has only one possible outcome;\
    \ no walk is needed.\n        if(nonloop_edges==queue.size()-1) for(Id j=1;j<queue.size();++j)\
    \ {\n            const int v=queue[j];\n            const Id e=result.parent_edge[v];\n\
    \            result.parent[v]=other(e,v);result.edges.push_back(e);fixed[v]=true;\n\
    \        }\n    }\n    for(int s=0;s<n;++s) if(!fixed[s]) {\n        int u=s;\n\
    \        while(!fixed[u]) {\n            const auto& choices=adjacency[u];\n \
    \           const Id at=std::uniform_int_distribution<Id>(0,choices.size()-1)(rng);\n\
    \            const Id e=choices[at];\n            result.parent_edge[u]=e;\n \
    \           u=other(e,u);\n        }\n        // Following last departures from\
    \ s gives chronological loop erasure.\n        for(u=s;!fixed[u];u=result.parent[u])\
    \ {\n            const Id e=result.parent_edge[u];\n            result.parent[u]=other(e,u);\n\
    \            result.edges.push_back(e);fixed[u]=true;\n        }\n    }\n    return\
    \ result;\n}\n}  // namespace eez::daily\n#line 2 \"tests/daily_uniform_spanning_forest.cpp\"\
    \n#include <algorithm>\n#include <bit>\n#include <cassert>\n#line 6 \"tests/daily_uniform_spanning_forest.cpp\"\
    \n#include <numeric>\n#line 8 \"tests/daily_uniform_spanning_forest.cpp\"\n#include\
    \ <set>\n#line 11 \"tests/daily_uniform_spanning_forest.cpp\"\nusing namespace\
    \ eez::daily;\n\nstatic void validate(int n,const std::vector<std::pair<int,int>>&\
    \ e,const UniformSpanningForest& x) {\n    std::vector<int> labels(n);\n    std::iota(labels.begin(),labels.end(),0);\n\
    \    auto join=[&](int a,int b) {\n        const auto c=labels[a],d=labels[b];\n\
    \        for(int& z:labels) if(z==c) z=d;\n    };\n    for(auto [u,v]:e) join(u,v);\n\
    \    const std::vector<int> oracle=labels;\n    std::iota(labels.begin(),labels.end(),0);\n\
    \    std::set<std::size_t> used;\n    for(auto i:x.edges) {\n        auto [u,v]=e.at(i);\n\
    \        assert(labels[u]!=labels[v] && used.insert(i).second);\n        join(u,v);\n\
    \    }\n    assert(x.parent.size()==static_cast<std::size_t>(n) && x.parent_edge.size()==x.parent.size());\n\
    \    std::vector<int> roots;\n    for(int u=0;u<n;++u) {\n        for(int v=0;v<n;++v)\
    \ assert((labels[u]==labels[v])==(oracle[u]==oracle[v]));\n        if(x.parent[u]<0)\
    \ {roots.push_back(u);assert(x.parent_edge[u]==e.size());}\n        else {\n \
    \           const auto id=x.parent_edge[u];\n            const auto [a,b]=e.at(id);\n\
    \            assert(used.contains(id));\n            assert((a==u && b==x.parent[u])\
    \ || (b==u && a==x.parent[u]));\n        }\n        int v=u,steps=0;\n       \
    \ while(x.parent[v]>=0) {v=x.parent[v];assert(++steps<n);}\n        for(int w=0;w<v;++w)\
    \ assert(labels[w]!=labels[u]); // smallest-ID root\n    }\n    assert(roots==x.roots);\n\
    \    assert(x.edges.size()+roots.size()==static_cast<std::size_t>(n));\n}\n\n\
    template<class RNG>\nstatic void distribution(RNG& rng) {\n    // Two independent\
    \ components: a triangle with a duplicated edge, and one parallel pair.\n    constexpr\
    \ int n=5;\n    const std::vector<std::pair<int,int>> e{ {0,1}, {0,1}, {1,2},\
    \ {2,0}, {0,0}, {3,4}, {3,4} };\n    std::vector<int> histogram(1U<<e.size(),-1);\n\
    \    int options=0;\n    for(unsigned subset=0;subset<(1U<<e.size());++subset)\
    \ if(std::popcount(subset)==3) {\n        std::vector<int> labels(n);\n      \
    \  std::iota(labels.begin(),labels.end(),0);\n        bool valid=true;\n     \
    \   for(std::size_t i=0;i<e.size();++i) if(subset>>i&1U) {\n            auto [u,v]=e[i];\n\
    \            const int a=labels[u],b=labels[v];\n            if(a==b) {valid=false;break;}\n\
    \            for(int& z:labels) if(z==a) z=b;\n        }\n        if(valid) {histogram[subset]=0;++options;}\n\
    \    }\n    assert(options==10);\n    constexpr int repetitions=41000;\n    for(int\
    \ it=0;it<repetitions;++it) {\n        const auto x=sample_uniform_spanning_forest(n,e,rng);\n\
    \        unsigned mask=0;\n        for(auto id:x.edges) { assert(!(mask>>id&1U));mask|=1U<<id;\
    \ }\n        assert(histogram[mask]>=0);\n        ++histogram[mask];\n       \
    \ if(it%100==0) validate(n,e,x);\n    }\n    for(int a:histogram) if(a>=0) assert(a>=3700\
    \ && a<=4500);\n}\n\nint main() {\n    std::mt19937_64 rng(124895);\n    std::minstd_rand\
    \ rng2(5611);\n    distribution(rng);\n    distribution(rng2);\n    for(int it=0;it<3400;++it)\
    \ {\n        const int n=rng()%22,m=n?rng()%70:0;\n        std::vector<std::pair<int,int>>\
    \ e;\n        for(int i=0;i<m;++i) e.emplace_back(rng()%n,rng()%n);\n        validate(n,e,sample_uniform_spanning_forest(n,e,rng));\n\
    \    }\n    constexpr int n=170000;\n    std::vector<std::pair<int,int>> chain;\n\
    \    for(int i=0;i+1<n;++i) chain.emplace_back(i,i+1);\n    auto snapshot=rng;\n\
    \    const auto path=sample_uniform_spanning_forest(n,chain,rng);\n    assert(rng==snapshot\
    \ && path.edges.size()==chain.size() && path.roots==std::vector<int>{0});\n  \
    \  for(int i=1;i<n;++i) assert(path.parent[i]==i-1 && path.parent_edge[i]==static_cast<std::size_t>(i-1));\n\
    }\n"
  code: "#include \"../daily/graph/UniformSpanningForest.hpp\"\n#include <algorithm>\n\
    #include <bit>\n#include <cassert>\n#include <cstddef>\n#include <numeric>\n#include\
    \ <random>\n#include <set>\n#include <utility>\n#include <vector>\nusing namespace\
    \ eez::daily;\n\nstatic void validate(int n,const std::vector<std::pair<int,int>>&\
    \ e,const UniformSpanningForest& x) {\n    std::vector<int> labels(n);\n    std::iota(labels.begin(),labels.end(),0);\n\
    \    auto join=[&](int a,int b) {\n        const auto c=labels[a],d=labels[b];\n\
    \        for(int& z:labels) if(z==c) z=d;\n    };\n    for(auto [u,v]:e) join(u,v);\n\
    \    const std::vector<int> oracle=labels;\n    std::iota(labels.begin(),labels.end(),0);\n\
    \    std::set<std::size_t> used;\n    for(auto i:x.edges) {\n        auto [u,v]=e.at(i);\n\
    \        assert(labels[u]!=labels[v] && used.insert(i).second);\n        join(u,v);\n\
    \    }\n    assert(x.parent.size()==static_cast<std::size_t>(n) && x.parent_edge.size()==x.parent.size());\n\
    \    std::vector<int> roots;\n    for(int u=0;u<n;++u) {\n        for(int v=0;v<n;++v)\
    \ assert((labels[u]==labels[v])==(oracle[u]==oracle[v]));\n        if(x.parent[u]<0)\
    \ {roots.push_back(u);assert(x.parent_edge[u]==e.size());}\n        else {\n \
    \           const auto id=x.parent_edge[u];\n            const auto [a,b]=e.at(id);\n\
    \            assert(used.contains(id));\n            assert((a==u && b==x.parent[u])\
    \ || (b==u && a==x.parent[u]));\n        }\n        int v=u,steps=0;\n       \
    \ while(x.parent[v]>=0) {v=x.parent[v];assert(++steps<n);}\n        for(int w=0;w<v;++w)\
    \ assert(labels[w]!=labels[u]); // smallest-ID root\n    }\n    assert(roots==x.roots);\n\
    \    assert(x.edges.size()+roots.size()==static_cast<std::size_t>(n));\n}\n\n\
    template<class RNG>\nstatic void distribution(RNG& rng) {\n    // Two independent\
    \ components: a triangle with a duplicated edge, and one parallel pair.\n    constexpr\
    \ int n=5;\n    const std::vector<std::pair<int,int>> e{ {0,1}, {0,1}, {1,2},\
    \ {2,0}, {0,0}, {3,4}, {3,4} };\n    std::vector<int> histogram(1U<<e.size(),-1);\n\
    \    int options=0;\n    for(unsigned subset=0;subset<(1U<<e.size());++subset)\
    \ if(std::popcount(subset)==3) {\n        std::vector<int> labels(n);\n      \
    \  std::iota(labels.begin(),labels.end(),0);\n        bool valid=true;\n     \
    \   for(std::size_t i=0;i<e.size();++i) if(subset>>i&1U) {\n            auto [u,v]=e[i];\n\
    \            const int a=labels[u],b=labels[v];\n            if(a==b) {valid=false;break;}\n\
    \            for(int& z:labels) if(z==a) z=b;\n        }\n        if(valid) {histogram[subset]=0;++options;}\n\
    \    }\n    assert(options==10);\n    constexpr int repetitions=41000;\n    for(int\
    \ it=0;it<repetitions;++it) {\n        const auto x=sample_uniform_spanning_forest(n,e,rng);\n\
    \        unsigned mask=0;\n        for(auto id:x.edges) { assert(!(mask>>id&1U));mask|=1U<<id;\
    \ }\n        assert(histogram[mask]>=0);\n        ++histogram[mask];\n       \
    \ if(it%100==0) validate(n,e,x);\n    }\n    for(int a:histogram) if(a>=0) assert(a>=3700\
    \ && a<=4500);\n}\n\nint main() {\n    std::mt19937_64 rng(124895);\n    std::minstd_rand\
    \ rng2(5611);\n    distribution(rng);\n    distribution(rng2);\n    for(int it=0;it<3400;++it)\
    \ {\n        const int n=rng()%22,m=n?rng()%70:0;\n        std::vector<std::pair<int,int>>\
    \ e;\n        for(int i=0;i<m;++i) e.emplace_back(rng()%n,rng()%n);\n        validate(n,e,sample_uniform_spanning_forest(n,e,rng));\n\
    \    }\n    constexpr int n=170000;\n    std::vector<std::pair<int,int>> chain;\n\
    \    for(int i=0;i+1<n;++i) chain.emplace_back(i,i+1);\n    auto snapshot=rng;\n\
    \    const auto path=sample_uniform_spanning_forest(n,chain,rng);\n    assert(rng==snapshot\
    \ && path.edges.size()==chain.size() && path.roots==std::vector<int>{0});\n  \
    \  for(int i=1;i<n;++i) assert(path.parent[i]==i-1 && path.parent_edge[i]==static_cast<std::size_t>(i-1));\n\
    }\n"
  dependsOn:
  - daily/graph/UniformSpanningForest.hpp
  isVerificationFile: false
  path: tests/daily_uniform_spanning_forest.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_uniform_spanning_forest.cpp
layout: document
redirect_from:
- /library/tests/daily_uniform_spanning_forest.cpp
- /library/tests/daily_uniform_spanning_forest.cpp.html
title: tests/daily_uniform_spanning_forest.cpp
---
