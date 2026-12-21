---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DegreeTwoKernel.hpp
    title: "\u7121\u5411\u30B0\u30E9\u30D5\u306E\u6B21\u6570 2 \u306E\u9396\u5727\u7E2E\
      \ (DegreeTwoKernel)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/DegreeTwoKernel.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DegreeTwoKernel.hpp.html\n\
    #include <cstddef>\n#include <optional>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct KernelChainLocation\
    \ { std::size_t chain,offset; };\nstruct DegreeTwoChain {\n    int from,to; //\
    \ kernel vertex IDs\n    std::vector<int> vertices; // original vertices in traversal\
    \ order\n    std::vector<std::size_t> edges; // original edge IDs in the same\
    \ order\n};\nstruct DegreeTwoKernel {\n    std::vector<int> kernel_to_original,original_to_kernel;\n\
    \    std::vector<DegreeTwoChain> chains;\n    std::vector<std::optional<KernelChainLocation>>\
    \ suppressed_vertex;\n    std::vector<KernelChainLocation> edge_location;\n};\n\
    \n// Suppress every nonprotected degree-two vertex; loops contribute two to degree.\n\
    inline DegreeTwoKernel degree_two_kernel(int n,std::span<const std::pair<int,int>>\
    \ edges,\n                                         std::span<const int> protected_vertices\
    \ = {}) {\n    using Id = std::size_t;\n    if (n < 0) throw std::invalid_argument(\"\
    negative degree-two kernel size\");\n    auto check = [&](int v) {\n        if\
    \ (v < 0 || v >= n) throw std::out_of_range(\"degree-two kernel vertex\");\n \
    \   };\n    std::vector<std::vector<Id>> graph(n);\n    for (Id e = 0; e < edges.size();\
    \ ++e) {\n        const auto [u,v] = edges[e];\n        check(u); check(v);\n\
    \        graph[u].push_back(e); graph[v].push_back(e);\n    }\n    std::vector<bool>\
    \ protect(n),used(edges.size());\n    for (int v : protected_vertices) { check(v);\
    \ protect[v] = true; }\n    DegreeTwoKernel result;\n    result.original_to_kernel.assign(n,-1);\n\
    \    result.suppressed_vertex.resize(n);\n    result.edge_location.resize(edges.size());\n\
    \    auto keep = [&](int v) {\n        result.original_to_kernel[v] = static_cast<int>(result.kernel_to_original.size());\n\
    \        result.kernel_to_original.push_back(v);\n    };\n    for (int v = 0;\
    \ v < n; ++v)\n        if (graph[v].size() != 2 || protect[v]) keep(v);\n    auto\
    \ walk = [&](int start,Id e) {\n        const Id id = result.chains.size();\n\
    \        DegreeTwoChain chain{result.original_to_kernel[start],-1,{start},{}};\n\
    \        int v = start;\n        for (;;) {\n            used[e] = true;\n   \
    \         result.edge_location[e] = {id,chain.edges.size()};\n            chain.edges.push_back(e);\n\
    \            const auto [a,b] = edges[e];\n            v = v == a ? b : a;\n \
    \           chain.vertices.push_back(v);\n            if (result.original_to_kernel[v]\
    \ >= 0) {\n                chain.to = result.original_to_kernel[v];\n        \
    \        break;\n            }\n            result.suppressed_vertex[v] = KernelChainLocation{id,chain.vertices.size()-1};\n\
    \            e = graph[v][graph[v][0] == e];\n        }\n        result.chains.push_back(std::move(chain));\n\
    \    };\n    for (int u : result.kernel_to_original)\n        for (Id e : graph[u])\
    \ if (!used[e]) walk(u,e);\n    // A component made exclusively of unprotected\
    \ degree-two vertices is\n    // a cycle. Keep its smallest original vertex and\
    \ emit one closed chain.\n    for (int v = 0; v < n; ++v) if (result.original_to_kernel[v]\
    \ < 0 && !used[graph[v][0]]) {\n        keep(v);\n        walk(v,graph[v][0]);\n\
    \    }\n    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/daily_degree_two_kernel.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#include <random>\n#include <tuple>\n\
    \nusing namespace eez::daily;\nint main() {\n    using E=std::pair<int,int>;\n\
    \    std::mt19937 rng(617320);\n    for(int trial=0;trial<7200;++trial) {\n  \
    \      const int core=1+rng()%10;\n        int n=core;\n        std::vector<E>\
    \ input;\n        for(int e=rng()%24;e;--e) {\n            int u=rng()%core,v=rng()%core;\n\
    \            for(int chain=rng()%5;chain;--chain) {\n                input.emplace_back(u,n);\n\
    \                u=n++;\n            }\n            input.emplace_back(u,v);\n\
    \        }\n        std::shuffle(input.begin(),input.end(),rng);\n        std::vector<int>\
    \ pins,degree(n);\n        std::vector<bool> protected_vertex(n);\n        for(int\
    \ v=0;v<n;++v)if(rng()%11==0){pins.push_back(v);protected_vertex[v]=true;}\n \
    \       std::vector<std::tuple<int,int,int>> weighted;\n        std::vector<int>\
    \ weights;\n        std::vector<std::vector<int>> adj(n);\n        for(auto [u,v]:input){\n\
    \            ++degree[u];++degree[v];adj[u].push_back(v);adj[v].push_back(u);\n\
    \            const int w=rng()%31;weights.push_back(w);weighted.emplace_back(u,v,w);\n\
    \        }\n        auto result=degree_two_kernel(n,input,pins);\n        std::vector<bool>\
    \ keep(n),seen(n);\n        for(int u=0;u<n;++u)keep[u]=degree[u]!=2||protected_vertex[u];\n\
    \        for(int u=0;u<n;++u)if(!seen[u]){\n            std::vector<int> q{u};seen[u]=true;bool\
    \ has=false;\n            for(std::size_t i=0;i<q.size();++i) {\n            \
    \    has|=keep[q[i]];\n                for(int v:adj[q[i]])if(!seen[v]){q.push_back(v);seen[v]=true;}\n\
    \            }\n            if(!has)keep[u]=true;\n        }\n        std::vector<int>\
    \ appearances(n),used(input.size());\n        std::vector<std::tuple<int,int,int>>\
    \ reduced;\n        for(std::size_t k=0;k<result.chains.size();++k) {\n      \
    \      const auto& r=result.chains[k];\n            assert(r.vertices.size()==r.edges.size()+1);\n\
    \            assert(result.kernel_to_original[r.from]==r.vertices.front());\n\
    \            assert(result.kernel_to_original[r.to]==r.vertices.back());\n   \
    \         int w=0;\n            for(std::size_t i=0;i<r.edges.size();++i) {\n\
    \                auto e=r.edges[i];assert(e<input.size() && !used[e]++);\n   \
    \             const auto [u,v]=input[e];\n                const int a=r.vertices[i],b=r.vertices[i+1];\n\
    \                assert((u==a&&v==b)||(u==b&&v==a));\n                const auto\
    \ loc=result.edge_location[e];\n                assert(loc.chain==k&&loc.offset==i);\n\
    \                w+=weights[e];\n                if(i){++appearances[a];assert(result.suppressed_vertex[a]->chain==k&&result.suppressed_vertex[a]->offset==i);}\n\
    \            }\n            reduced.emplace_back(r.from,r.to,w);\n        }\n\
    \        for(int u=0;u<n;++u) {\n            const int x=result.original_to_kernel[u];\n\
    \            assert((x>=0)==keep[u]);\n            if(x>=0)assert(result.kernel_to_original[x]==u&&!result.suppressed_vertex[u]&&appearances[u]==0);\n\
    \            else assert(appearances[u]==1);\n        }\n        for(int x:used)assert(x==1);\n\
    \        auto distances=[](int size,const auto& e) {\n            std::vector<std::vector<int>>\
    \ d(size,std::vector<int>(size,999999));\n            for(int u=0;u<size;++u)d[u][u]=0;\n\
    \            for(auto [u,v,w]:e)d[u][v]=d[v][u]=std::min(d[u][v],w);\n       \
    \     for(int k=0;k<size;++k)for(int u=0;u<size;++u)for(int v=0;v<size;++v)\n\
    \                d[u][v]=std::min(d[u][v],d[u][k]+d[k][v]);\n            return\
    \ d;\n        };\n        if(trial%6==0) {\n            const auto orig=distances(n,weighted),comp=distances(result.kernel_to_original.size(),reduced);\n\
    \            for(std::size_t a=0;a<comp.size();++a)for(std::size_t b=0;b<comp.size();++b)\n\
    \                assert(comp[a][b]==orig[result.kernel_to_original[a]][result.kernel_to_original[b]]);\n\
    \        }\n    }\n    constexpr int n=215000;\n    std::vector<E> cycle;\n  \
    \  for(int v=0;v<n;++v)cycle.emplace_back(v,(v+1)%n);\n    const auto pure=degree_two_kernel(n,cycle);\n\
    \    assert(pure.chains.size()==1&&pure.chains[0].from==pure.chains[0].to&&pure.chains[0].edges.size()==n);\n\
    \    const auto pinned=degree_two_kernel(n,cycle,std::vector<int>{10,n-2});\n\
    \    assert(pinned.kernel_to_original.size()==2&&pinned.chains.size()==2);\n}\n"
  code: "#include \"../daily/graph/DegreeTwoKernel.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <random>\n#include <tuple>\n\nusing namespace eez::daily;\n\
    int main() {\n    using E=std::pair<int,int>;\n    std::mt19937 rng(617320);\n\
    \    for(int trial=0;trial<7200;++trial) {\n        const int core=1+rng()%10;\n\
    \        int n=core;\n        std::vector<E> input;\n        for(int e=rng()%24;e;--e)\
    \ {\n            int u=rng()%core,v=rng()%core;\n            for(int chain=rng()%5;chain;--chain)\
    \ {\n                input.emplace_back(u,n);\n                u=n++;\n      \
    \      }\n            input.emplace_back(u,v);\n        }\n        std::shuffle(input.begin(),input.end(),rng);\n\
    \        std::vector<int> pins,degree(n);\n        std::vector<bool> protected_vertex(n);\n\
    \        for(int v=0;v<n;++v)if(rng()%11==0){pins.push_back(v);protected_vertex[v]=true;}\n\
    \        std::vector<std::tuple<int,int,int>> weighted;\n        std::vector<int>\
    \ weights;\n        std::vector<std::vector<int>> adj(n);\n        for(auto [u,v]:input){\n\
    \            ++degree[u];++degree[v];adj[u].push_back(v);adj[v].push_back(u);\n\
    \            const int w=rng()%31;weights.push_back(w);weighted.emplace_back(u,v,w);\n\
    \        }\n        auto result=degree_two_kernel(n,input,pins);\n        std::vector<bool>\
    \ keep(n),seen(n);\n        for(int u=0;u<n;++u)keep[u]=degree[u]!=2||protected_vertex[u];\n\
    \        for(int u=0;u<n;++u)if(!seen[u]){\n            std::vector<int> q{u};seen[u]=true;bool\
    \ has=false;\n            for(std::size_t i=0;i<q.size();++i) {\n            \
    \    has|=keep[q[i]];\n                for(int v:adj[q[i]])if(!seen[v]){q.push_back(v);seen[v]=true;}\n\
    \            }\n            if(!has)keep[u]=true;\n        }\n        std::vector<int>\
    \ appearances(n),used(input.size());\n        std::vector<std::tuple<int,int,int>>\
    \ reduced;\n        for(std::size_t k=0;k<result.chains.size();++k) {\n      \
    \      const auto& r=result.chains[k];\n            assert(r.vertices.size()==r.edges.size()+1);\n\
    \            assert(result.kernel_to_original[r.from]==r.vertices.front());\n\
    \            assert(result.kernel_to_original[r.to]==r.vertices.back());\n   \
    \         int w=0;\n            for(std::size_t i=0;i<r.edges.size();++i) {\n\
    \                auto e=r.edges[i];assert(e<input.size() && !used[e]++);\n   \
    \             const auto [u,v]=input[e];\n                const int a=r.vertices[i],b=r.vertices[i+1];\n\
    \                assert((u==a&&v==b)||(u==b&&v==a));\n                const auto\
    \ loc=result.edge_location[e];\n                assert(loc.chain==k&&loc.offset==i);\n\
    \                w+=weights[e];\n                if(i){++appearances[a];assert(result.suppressed_vertex[a]->chain==k&&result.suppressed_vertex[a]->offset==i);}\n\
    \            }\n            reduced.emplace_back(r.from,r.to,w);\n        }\n\
    \        for(int u=0;u<n;++u) {\n            const int x=result.original_to_kernel[u];\n\
    \            assert((x>=0)==keep[u]);\n            if(x>=0)assert(result.kernel_to_original[x]==u&&!result.suppressed_vertex[u]&&appearances[u]==0);\n\
    \            else assert(appearances[u]==1);\n        }\n        for(int x:used)assert(x==1);\n\
    \        auto distances=[](int size,const auto& e) {\n            std::vector<std::vector<int>>\
    \ d(size,std::vector<int>(size,999999));\n            for(int u=0;u<size;++u)d[u][u]=0;\n\
    \            for(auto [u,v,w]:e)d[u][v]=d[v][u]=std::min(d[u][v],w);\n       \
    \     for(int k=0;k<size;++k)for(int u=0;u<size;++u)for(int v=0;v<size;++v)\n\
    \                d[u][v]=std::min(d[u][v],d[u][k]+d[k][v]);\n            return\
    \ d;\n        };\n        if(trial%6==0) {\n            const auto orig=distances(n,weighted),comp=distances(result.kernel_to_original.size(),reduced);\n\
    \            for(std::size_t a=0;a<comp.size();++a)for(std::size_t b=0;b<comp.size();++b)\n\
    \                assert(comp[a][b]==orig[result.kernel_to_original[a]][result.kernel_to_original[b]]);\n\
    \        }\n    }\n    constexpr int n=215000;\n    std::vector<E> cycle;\n  \
    \  for(int v=0;v<n;++v)cycle.emplace_back(v,(v+1)%n);\n    const auto pure=degree_two_kernel(n,cycle);\n\
    \    assert(pure.chains.size()==1&&pure.chains[0].from==pure.chains[0].to&&pure.chains[0].edges.size()==n);\n\
    \    const auto pinned=degree_two_kernel(n,cycle,std::vector<int>{10,n-2});\n\
    \    assert(pinned.kernel_to_original.size()==2&&pinned.chains.size()==2);\n}\n"
  dependsOn:
  - daily/graph/DegreeTwoKernel.hpp
  isVerificationFile: false
  path: tests/daily_degree_two_kernel.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_degree_two_kernel.cpp
layout: document
redirect_from:
- /library/tests/daily_degree_two_kernel.cpp
- /library/tests/daily_degree_two_kernel.cpp.html
title: tests/daily_degree_two_kernel.cpp
---
