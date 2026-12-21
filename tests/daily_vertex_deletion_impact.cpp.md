---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/VertexDeletionImpact.hpp
    title: "\u5404\u9802\u70B9\u306E\u524A\u9664\u306B\u3088\u308B\u9023\u7D50\u6210\
      \u5206\u306E\u5909\u5316 (VertexDeletionImpact)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/VertexDeletionImpact.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/VertexDeletionImpact.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\nstruct VertexDeletionPiece { int size;std::uint64_t\
    \ mass; };\nstruct VertexDeletionImpact {\n    int remaining_components=0,largest_remaining=0;\n\
    \    std::uint64_t largest_remaining_mass=0,newly_separated_pairs=0;\n    std::vector<VertexDeletionPiece>\
    \ pieces;\n};\n\ninline std::vector<VertexDeletionImpact> vertex_deletion_impact(\n\
    \    int n,std::span<const std::pair<int,int>> edges,std::span<const std::uint64_t>\
    \ vertex_mass={}) {\n    using U=std::uint64_t;\n    using Id=std::size_t;\n \
    \   if(n<0 || (!vertex_mass.empty() && vertex_mass.size()!=static_cast<Id>(n)))\n\
    \        throw std::invalid_argument(\"invalid vertex-deletion size\");\n    U\
    \ sum=0;\n    auto mass=[&](int v){return vertex_mass.empty()?U{1}:vertex_mass[v];};\n\
    \    for(int v=0;v<n;++v) {\n        const U x=mass(v);\n        if(x>std::numeric_limits<U>::max()-sum)\
    \ throw std::overflow_error(\"vertex-deletion mass sum\");\n        sum+=x;\n\
    \    }\n    std::vector<std::vector<Id>> g(n);\n    for(Id i=0;i<edges.size();++i)\
    \ {\n        const auto [u,v]=edges[i];\n        if(u<0 || u>=n || v<0 || v>=n)\
    \ throw std::out_of_range(\"vertex-deletion edge endpoint\");\n        if(u!=v)\
    \ {g[u].push_back(i);g[v].push_back(i);}\n    }\n    struct Frame {int v;Id next;};\n\
    \    std::vector<Frame> stack;\n    std::vector<int> tin(n,-1),low(n),size(n,1),root(n),parent(n,-1);\n\
    \    std::vector<Id> incoming(n,edges.size());\n    std::vector<U> subtree_mass(n);\n\
    \    std::vector<VertexDeletionImpact> result(n);\n    int time=0,components=0,largest_size=0,second_size=0,size_root=-1,mass_root=-1;\n\
    \    U largest_mass=0,second_mass=0;\n    for(int s=0;s<n;++s) if(tin[s]<0) {\n\
    \        ++components;\n        low[s]=tin[s]=time++;root[s]=s;subtree_mass[s]=mass(s);\n\
    \        stack.push_back({s,0});\n        while(!stack.empty()) {\n          \
    \  auto& [u,j]=stack.back();\n            if(j<g[u].size()) {\n              \
    \  const Id id=g[u][j++];\n                if(id==incoming[u]) continue;\n   \
    \             const auto [a,b]=edges[id];\n                const int v=a==u?b:a;\n\
    \                if(tin[v]>=0) {low[u]=std::min(low[u],tin[v]);continue;}\n  \
    \              low[v]=tin[v]=time++;root[v]=s;parent[v]=u;incoming[v]=id;\n  \
    \              subtree_mass[v]=mass(v);stack.push_back({v,0});\n            }\
    \ else {\n                const int v=u,p=parent[v];\n                stack.pop_back();\n\
    \                if(p<0) continue;\n                if(low[v]>=tin[p]) result[p].pieces.push_back({size[v],subtree_mass[v]});\n\
    \                size[p]+=size[v];subtree_mass[p]+=subtree_mass[v];\n        \
    \        low[p]=std::min(low[p],low[v]);\n            }\n        }\n        if(size[s]>largest_size)\
    \ {second_size=largest_size;largest_size=size[s];size_root=s;}\n        else second_size=std::max(second_size,size[s]);\n\
    \        if(subtree_mass[s]>largest_mass) {\n            second_mass=largest_mass;largest_mass=subtree_mass[s];mass_root=s;\n\
    \        } else second_mass=std::max(second_mass,subtree_mass[s]);\n    }\n  \
    \  for(int v=0;v<n;++v) {\n        auto& x=result[v];\n        const int s=root[v];\n\
    \        int remainder=size[s]-1;\n        U remaining_mass=subtree_mass[s]-mass(v);\n\
    \        for(auto p:x.pieces) {remainder-=p.size;remaining_mass-=p.mass;}\n  \
    \      if(remainder) x.pieces.push_back({remainder,remaining_mass});\n       \
    \ x.remaining_components=components-1+static_cast<int>(x.pieces.size());\n   \
    \     x.largest_remaining=s==size_root?second_size:largest_size;\n        x.largest_remaining_mass=s==mass_root?second_mass:largest_mass;\n\
    \        U processed=0;\n        for(auto p:x.pieces) {\n            x.largest_remaining=std::max(x.largest_remaining,p.size);\n\
    \            x.largest_remaining_mass=std::max(x.largest_remaining_mass,p.mass);\n\
    \            x.newly_separated_pairs+=processed*static_cast<U>(p.size);\n    \
    \        processed+=p.size;\n        }\n    }\n    return result;\n}\n}  // namespace\
    \ eez::daily\n#line 3 \"tests/daily_vertex_deletion_impact.cpp\"\n#include <cassert>\n\
    #line 7 \"tests/daily_vertex_deletion_impact.cpp\"\n#include <random>\n#line 10\
    \ \"tests/daily_vertex_deletion_impact.cpp\"\nusing namespace eez::daily;\nusing\
    \ U=std::uint64_t;\n\nint main() {\n    std::mt19937 gen(752601);\n    auto r=[&](unsigned\
    \ n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<5300;++it) {\n \
    \       const int n=1+r(16),m=r(50);\n        std::vector<std::pair<int,int>>\
    \ edges;\n        std::vector<std::vector<int>> g(n);\n        for(int j=0;j<m;++j)\
    \ {\n            const int a=r(n),b=r(n);\n            edges.emplace_back(a,b);g[a].push_back(b);g[b].push_back(a);\n\
    \        }\n        std::vector<U> mass(n);\n        for(auto& x:mass) x=r(12);\n\
    \        auto labels=[&](int deleted) {\n            std::vector<int> label(n,-1),queue;\n\
    \            for(int s=0;s<n;++s) if(s!=deleted && label[s]<0) {\n           \
    \     label[s]=s;queue.assign(1,s);\n                for(std::size_t i=0;i<queue.size();++i)\
    \ for(int v:g[queue[i]]) if(v!=deleted && label[v]<0) {\n                    label[v]=s;queue.push_back(v);\n\
    \                }\n            }\n            return label;\n        };\n   \
    \     const auto initial=labels(-1);\n        const auto got=vertex_deletion_impact(n,edges,mass);\n\
    \        for(int v=0;v<n;++v) {\n            const auto after=labels(v);\n   \
    \         std::vector<std::pair<int,U>> counts(n);\n            for(int u=0;u<n;++u)\
    \ if(u!=v) {++counts[after[u]].first;counts[after[u]].second+=mass[u];}\n    \
    \        int maximum=0,components=0;\n            U max_mass=0,split=0;\n    \
    \        std::vector<std::pair<int,U>> pieces,returned;\n            for(int s=0;s<n;++s)\
    \ if(counts[s].first) {\n                ++components;maximum=std::max(maximum,counts[s].first);\n\
    \                max_mass=std::max(max_mass,counts[s].second);\n             \
    \   if(initial[s]==initial[v]) pieces.push_back(counts[s]);\n            }\n \
    \           for(int a=0;a<n;++a) if(a!=v) for(int b=0;b<a;++b)\n             \
    \   if(b!=v && initial[a]==initial[b] && after[a]!=after[b]) ++split;\n      \
    \      const auto& x=got[v];\n            for(auto p:x.pieces) returned.emplace_back(p.size,p.mass);\n\
    \            std::sort(returned.begin(),returned.end());std::sort(pieces.begin(),pieces.end());\n\
    \            assert(x.remaining_components==components && x.largest_remaining==maximum\
    \ && x.largest_remaining_mass==max_mass);\n            assert(x.newly_separated_pairs==split\
    \ && returned==pieces);\n        }\n    }\n    constexpr int n=148000;\n    std::vector<std::pair<int,int>>\
    \ line;\n    for(int u=0;u+1<n;++u) line.emplace_back(u,u+1);\n    const auto\
    \ chain=vertex_deletion_impact(n,line);\n    for(int v=0;v<n;++v)\n        assert(chain[v].newly_separated_pairs==U(v)*(n-v-1)\
    \ && chain[v].largest_remaining==std::max(v,n-v-1));\n    const std::vector<U>\
    \ heavy{std::numeric_limits<U>::max(),0};\n    assert(vertex_deletion_impact(2,{},heavy)[1].largest_remaining_mass==heavy[0]);\n\
    }\n"
  code: "#include \"../daily/graph/VertexDeletionImpact.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <random>\n#include <utility>\n#include <vector>\nusing namespace eez::daily;\n\
    using U=std::uint64_t;\n\nint main() {\n    std::mt19937 gen(752601);\n    auto\
    \ r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<5300;++it)\
    \ {\n        const int n=1+r(16),m=r(50);\n        std::vector<std::pair<int,int>>\
    \ edges;\n        std::vector<std::vector<int>> g(n);\n        for(int j=0;j<m;++j)\
    \ {\n            const int a=r(n),b=r(n);\n            edges.emplace_back(a,b);g[a].push_back(b);g[b].push_back(a);\n\
    \        }\n        std::vector<U> mass(n);\n        for(auto& x:mass) x=r(12);\n\
    \        auto labels=[&](int deleted) {\n            std::vector<int> label(n,-1),queue;\n\
    \            for(int s=0;s<n;++s) if(s!=deleted && label[s]<0) {\n           \
    \     label[s]=s;queue.assign(1,s);\n                for(std::size_t i=0;i<queue.size();++i)\
    \ for(int v:g[queue[i]]) if(v!=deleted && label[v]<0) {\n                    label[v]=s;queue.push_back(v);\n\
    \                }\n            }\n            return label;\n        };\n   \
    \     const auto initial=labels(-1);\n        const auto got=vertex_deletion_impact(n,edges,mass);\n\
    \        for(int v=0;v<n;++v) {\n            const auto after=labels(v);\n   \
    \         std::vector<std::pair<int,U>> counts(n);\n            for(int u=0;u<n;++u)\
    \ if(u!=v) {++counts[after[u]].first;counts[after[u]].second+=mass[u];}\n    \
    \        int maximum=0,components=0;\n            U max_mass=0,split=0;\n    \
    \        std::vector<std::pair<int,U>> pieces,returned;\n            for(int s=0;s<n;++s)\
    \ if(counts[s].first) {\n                ++components;maximum=std::max(maximum,counts[s].first);\n\
    \                max_mass=std::max(max_mass,counts[s].second);\n             \
    \   if(initial[s]==initial[v]) pieces.push_back(counts[s]);\n            }\n \
    \           for(int a=0;a<n;++a) if(a!=v) for(int b=0;b<a;++b)\n             \
    \   if(b!=v && initial[a]==initial[b] && after[a]!=after[b]) ++split;\n      \
    \      const auto& x=got[v];\n            for(auto p:x.pieces) returned.emplace_back(p.size,p.mass);\n\
    \            std::sort(returned.begin(),returned.end());std::sort(pieces.begin(),pieces.end());\n\
    \            assert(x.remaining_components==components && x.largest_remaining==maximum\
    \ && x.largest_remaining_mass==max_mass);\n            assert(x.newly_separated_pairs==split\
    \ && returned==pieces);\n        }\n    }\n    constexpr int n=148000;\n    std::vector<std::pair<int,int>>\
    \ line;\n    for(int u=0;u+1<n;++u) line.emplace_back(u,u+1);\n    const auto\
    \ chain=vertex_deletion_impact(n,line);\n    for(int v=0;v<n;++v)\n        assert(chain[v].newly_separated_pairs==U(v)*(n-v-1)\
    \ && chain[v].largest_remaining==std::max(v,n-v-1));\n    const std::vector<U>\
    \ heavy{std::numeric_limits<U>::max(),0};\n    assert(vertex_deletion_impact(2,{},heavy)[1].largest_remaining_mass==heavy[0]);\n\
    }\n"
  dependsOn:
  - daily/graph/VertexDeletionImpact.hpp
  isVerificationFile: false
  path: tests/daily_vertex_deletion_impact.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_vertex_deletion_impact.cpp
layout: document
redirect_from:
- /library/tests/daily_vertex_deletion_impact.cpp
- /library/tests/daily_vertex_deletion_impact.cpp.html
title: tests/daily_vertex_deletion_impact.cpp
---
