---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/AdditiveTreeReconstruction.hpp
    title: "\u8DDD\u96E2\u884C\u5217\u304B\u3089\u306E\u91CD\u307F\u4ED8\u304D\u6728\
      \u306E\u5FA9\u5143 (AdditiveTreeReconstruction)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/AdditiveTreeReconstruction.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/AdditiveTreeReconstruction.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct AdditiveTreeEdge { int u,v;\
    \ std::uint64_t twice_length; };\nstruct AdditiveTree { int vertex_count; std::vector<AdditiveTreeEdge>\
    \ edges; };\n\n// Labels 0..n-1 remain vertices; new unlabeled branch points follow\
    \ them.\ninline std::optional<AdditiveTree> reconstruct_additive_tree(\n    std::span<const\
    \ std::vector<std::int64_t>> distance) {\n    using U=std::uint64_t;\n    using\
    \ Id=std::size_t;\n    if(distance.size()>static_cast<Id>(std::numeric_limits<int>::max()/2))\n\
    \        throw std::length_error(\"additive tree vertex count\");\n    const int\
    \ n=static_cast<int>(distance.size());\n    for(const auto& row:distance) if(row.size()!=distance.size())\n\
    \        throw std::invalid_argument(\"additive tree matrix must be square\");\n\
    \    for(int i=0;i<n;++i) {\n        if(distance[i][i]!=0) return std::nullopt;\n\
    \        for(int j=0;j<i;++j) if(distance[i][j]<0 || distance[i][j]!=distance[j][i])\
    \ return std::nullopt;\n    }\n    if(!n) return AdditiveTree{0,{}};\n    std::vector<int>\
    \ parent(n,-1);\n    std::vector<U> depth(n);\n    for(int x=1;x<n;++x) {\n  \
    \      // Each candidate is twice the depth of the projection onto root->i.\n\
    \        // One old root-to-label path contains the actual attachment point.\n\
    \        const U dx=distance[0][x];\n        U at_depth=0;\n        int reference=0;\n\
    \        for(int i=0;i<x;++i) {\n            const U di=distance[0][i],dix=distance[i][x];\n\
    \            if(dx+di<dix) return std::nullopt;\n            const U candidate=dx+di-dix;\n\
    \            if(candidate>2*std::min(dx,di)) return std::nullopt;\n          \
    \  if(candidate>at_depth) {at_depth=candidate;reference=i;}\n        }\n     \
    \   int p=reference;\n        while(depth[p]>at_depth && depth[parent[p]]>=at_depth)\
    \ p=parent[p];\n        if(depth[p]>at_depth) {\n            const int split=static_cast<int>(parent.size());\n\
    \            const int above=parent[p];\n            parent.push_back(above);\n\
    \            depth.push_back(at_depth);\n            parent[p]=split;p=split;\n\
    \        }\n        parent[x]=p;depth[x]=2*dx;\n    }\n    const int count=static_cast<int>(parent.size());\n\
    \    AdditiveTree out{count,{}};\n    out.edges.reserve(count-1);\n    std::vector<std::vector<std::pair<int,U>>>\
    \ g(count);\n    for(int i=1;i<count;++i) {\n        const int p=parent[i];\n\
    \        const U w=depth[i]-depth[p];\n        out.edges.push_back({p,i,w});\n\
    \        g[p].emplace_back(i,w);g[i].emplace_back(p,w);\n    }\n    // For nonadditive\
    \ input the projection can still build a tree. Verify\n    // the reconstructed\
    \ distances, saturating above any representable target.\n    constexpr U inf=std::numeric_limits<U>::max();\n\
    \    std::vector<U> dist(count);\n    std::vector<std::pair<int,int>> queue;\n\
    \    for(int s=0;s<n;++s) {\n        queue.assign(1,{s,-1});dist[s]=0;\n     \
    \   for(Id i=0;i<queue.size();++i) {\n            const auto [u,p]=queue[i];\n\
    \            for(auto [v,w]:g[u]) if(v!=p) {\n                dist[v]=w>inf-dist[u]?inf:dist[u]+w;\n\
    \                queue.emplace_back(v,u);\n            }\n        }\n        for(int\
    \ v=0;v<s;++v) if(dist[v]!=2*U(distance[s][v])) return std::nullopt;\n    }\n\
    \    return out;\n}\n\n}  // namespace eez::daily\n#line 3 \"tests/daily_additive_tree_reconstruction.cpp\"\
    \n#include <array>\n#include <cassert>\n#line 8 \"tests/daily_additive_tree_reconstruction.cpp\"\
    \n#include <random>\n#line 12 \"tests/daily_additive_tree_reconstruction.cpp\"\
    \nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    \nstatic std::vector<U> distances(const std::vector<std::vector<std::pair<int,U>>>&\
    \ graph,int from) {\n    std::vector<U> d(graph.size());\n    std::vector<bool>\
    \ seen(graph.size());\n    std::vector<int> queue{from};seen[from]=true;\n   \
    \ for(std::size_t i=0;i<queue.size();++i) for(auto [v,w]:graph[queue[i]]) if(!seen[v])\
    \ {\n        seen[v]=true;d[v]=d[queue[i]]+w;queue.push_back(v);\n    }\n    assert(queue.size()==graph.size());\n\
    \    return d;\n}\nstatic void verify(const std::vector<std::vector<I>>& target,const\
    \ AdditiveTree& tree) {\n    const auto n=target.size();\n    assert(tree.vertex_count>=static_cast<int>(n));\n\
    \    assert(tree.edges.size()==static_cast<std::size_t>(tree.vertex_count?tree.vertex_count-1:0));\n\
    \    std::vector<std::vector<std::pair<int,U>>> g(tree.vertex_count);\n    for(auto\
    \ [a,b,w]:tree.edges) {g.at(a).emplace_back(b,w);g.at(b).emplace_back(a,w);}\n\
    \    for(std::size_t i=0;i<n;++i) {\n        const auto d=distances(g,static_cast<int>(i));\n\
    \        for(std::size_t j=0;j<n;++j) assert(d[j]==2*U(target[i][j]));\n    }\n\
    }\nstd::vector<std::vector<I>> matrix(std::size_t n) { return std::vector<std::vector<I>>(n,std::vector<I>(n));\
    \ }\n\nint main() {\n    std::mt19937 rng(973158);\n    auto r=[&](unsigned n){return\
    \ static_cast<int>(rng()%n);};\n    for(int it=0;it<4300;++it) {\n        const\
    \ int n=1+r(10);\n        auto target=matrix(n);\n        for(int i=0;i<n;++i)\
    \ for(int j=0;j<i;++j) target[i][j]=target[j][i]=r(14);\n        bool four=true;\n\
    \        for(int a=0;a<n && four;++a) for(int b=0;b<n && four;++b)\n         \
    \   for(int c=0;c<n && four;++c) for(int d=0;d<n && four;++d) {\n            \
    \    std::array<I,3> x{target[a][b]+target[c][d],target[a][c]+target[b][d],target[a][d]+target[b][c]};\n\
    \                std::sort(x.begin(),x.end());\n                four=x[1]==x[2];\n\
    \            }\n        const auto got=reconstruct_additive_tree(target);\n  \
    \      assert(bool(got)==four);\n        if(got) verify(target,*got);\n    }\n\
    \    for(int it=0;it<3600;++it) {\n        const int n=1+r(23);\n        std::vector<std::vector<std::pair<int,U>>>\
    \ g(n);\n        for(int v=1;v<n;++v) {\n            const int p=r(v);const U\
    \ w=r(15);\n            g[p].emplace_back(v,w);g[v].emplace_back(p,w);\n     \
    \   }\n        const auto zero=distances(g,0);\n        std::vector<int> selected;\n\
    \        for(int u=0;u<n;++u) if(!(zero[u]&1U) && r(4)) selected.push_back(u);\n\
    \        std::shuffle(selected.begin(),selected.end(),rng);\n        auto target=matrix(selected.size());\n\
    \        for(std::size_t i=0;i<selected.size();++i) {\n            const auto\
    \ d=distances(g,selected[i]);\n            for(std::size_t j=0;j<selected.size();++j)\
    \ {\n                assert(!(d[selected[j]]&1U));target[i][j]=static_cast<I>(d[selected[j]]/2);\n\
    \            }\n        }\n        const auto got=reconstruct_additive_tree(target);\n\
    \        assert(got);\n        verify(target,*got);\n    }\n    const std::vector<std::vector<I>>\
    \ unit{ {0,1,1}, {1,0,1}, {1,1,0} };\n    const auto star=reconstruct_additive_tree(unit);\n\
    \    assert(star && star->vertex_count==4);\n    for(auto e:star->edges) assert(e.twice_length==1);\n\
    \    constexpr I high=std::numeric_limits<I>::max();\n    const std::vector<std::vector<I>>\
    \ large{ {0,high,high}, {high,0,high}, {high,high,0} };\n    const auto x=reconstruct_additive_tree(large);\n\
    \    assert(x);verify(large,*x);\n    const std::vector<std::vector<I>> bad{ {0,high,high,1},\
    \ {high,0,1,high}, {high,1,0,1}, {1,high,1,0} };\n    assert(!reconstruct_additive_tree(bad));\n\
    \    constexpr int n=1350;\n    auto line=matrix(n);\n    for(int i=0;i<n;++i)\
    \ for(int j=0;j<i;++j) line[i][j]=line[j][i]=i-j;\n    assert(reconstruct_additive_tree(line)->vertex_count==n);\n\
    }\n"
  code: "#include \"../daily/tree/AdditiveTreeReconstruction.hpp\"\n#include <algorithm>\n\
    #include <array>\n#include <cassert>\n#include <cstddef>\n#include <cstdint>\n\
    #include <limits>\n#include <random>\n#include <stdexcept>\n#include <utility>\n\
    #include <vector>\nusing namespace eez::daily;\nusing I=std::int64_t;\nusing U=std::uint64_t;\n\
    \nstatic std::vector<U> distances(const std::vector<std::vector<std::pair<int,U>>>&\
    \ graph,int from) {\n    std::vector<U> d(graph.size());\n    std::vector<bool>\
    \ seen(graph.size());\n    std::vector<int> queue{from};seen[from]=true;\n   \
    \ for(std::size_t i=0;i<queue.size();++i) for(auto [v,w]:graph[queue[i]]) if(!seen[v])\
    \ {\n        seen[v]=true;d[v]=d[queue[i]]+w;queue.push_back(v);\n    }\n    assert(queue.size()==graph.size());\n\
    \    return d;\n}\nstatic void verify(const std::vector<std::vector<I>>& target,const\
    \ AdditiveTree& tree) {\n    const auto n=target.size();\n    assert(tree.vertex_count>=static_cast<int>(n));\n\
    \    assert(tree.edges.size()==static_cast<std::size_t>(tree.vertex_count?tree.vertex_count-1:0));\n\
    \    std::vector<std::vector<std::pair<int,U>>> g(tree.vertex_count);\n    for(auto\
    \ [a,b,w]:tree.edges) {g.at(a).emplace_back(b,w);g.at(b).emplace_back(a,w);}\n\
    \    for(std::size_t i=0;i<n;++i) {\n        const auto d=distances(g,static_cast<int>(i));\n\
    \        for(std::size_t j=0;j<n;++j) assert(d[j]==2*U(target[i][j]));\n    }\n\
    }\nstd::vector<std::vector<I>> matrix(std::size_t n) { return std::vector<std::vector<I>>(n,std::vector<I>(n));\
    \ }\n\nint main() {\n    std::mt19937 rng(973158);\n    auto r=[&](unsigned n){return\
    \ static_cast<int>(rng()%n);};\n    for(int it=0;it<4300;++it) {\n        const\
    \ int n=1+r(10);\n        auto target=matrix(n);\n        for(int i=0;i<n;++i)\
    \ for(int j=0;j<i;++j) target[i][j]=target[j][i]=r(14);\n        bool four=true;\n\
    \        for(int a=0;a<n && four;++a) for(int b=0;b<n && four;++b)\n         \
    \   for(int c=0;c<n && four;++c) for(int d=0;d<n && four;++d) {\n            \
    \    std::array<I,3> x{target[a][b]+target[c][d],target[a][c]+target[b][d],target[a][d]+target[b][c]};\n\
    \                std::sort(x.begin(),x.end());\n                four=x[1]==x[2];\n\
    \            }\n        const auto got=reconstruct_additive_tree(target);\n  \
    \      assert(bool(got)==four);\n        if(got) verify(target,*got);\n    }\n\
    \    for(int it=0;it<3600;++it) {\n        const int n=1+r(23);\n        std::vector<std::vector<std::pair<int,U>>>\
    \ g(n);\n        for(int v=1;v<n;++v) {\n            const int p=r(v);const U\
    \ w=r(15);\n            g[p].emplace_back(v,w);g[v].emplace_back(p,w);\n     \
    \   }\n        const auto zero=distances(g,0);\n        std::vector<int> selected;\n\
    \        for(int u=0;u<n;++u) if(!(zero[u]&1U) && r(4)) selected.push_back(u);\n\
    \        std::shuffle(selected.begin(),selected.end(),rng);\n        auto target=matrix(selected.size());\n\
    \        for(std::size_t i=0;i<selected.size();++i) {\n            const auto\
    \ d=distances(g,selected[i]);\n            for(std::size_t j=0;j<selected.size();++j)\
    \ {\n                assert(!(d[selected[j]]&1U));target[i][j]=static_cast<I>(d[selected[j]]/2);\n\
    \            }\n        }\n        const auto got=reconstruct_additive_tree(target);\n\
    \        assert(got);\n        verify(target,*got);\n    }\n    const std::vector<std::vector<I>>\
    \ unit{ {0,1,1}, {1,0,1}, {1,1,0} };\n    const auto star=reconstruct_additive_tree(unit);\n\
    \    assert(star && star->vertex_count==4);\n    for(auto e:star->edges) assert(e.twice_length==1);\n\
    \    constexpr I high=std::numeric_limits<I>::max();\n    const std::vector<std::vector<I>>\
    \ large{ {0,high,high}, {high,0,high}, {high,high,0} };\n    const auto x=reconstruct_additive_tree(large);\n\
    \    assert(x);verify(large,*x);\n    const std::vector<std::vector<I>> bad{ {0,high,high,1},\
    \ {high,0,1,high}, {high,1,0,1}, {1,high,1,0} };\n    assert(!reconstruct_additive_tree(bad));\n\
    \    constexpr int n=1350;\n    auto line=matrix(n);\n    for(int i=0;i<n;++i)\
    \ for(int j=0;j<i;++j) line[i][j]=line[j][i]=i-j;\n    assert(reconstruct_additive_tree(line)->vertex_count==n);\n\
    }\n"
  dependsOn:
  - daily/tree/AdditiveTreeReconstruction.hpp
  isVerificationFile: false
  path: tests/daily_additive_tree_reconstruction.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_additive_tree_reconstruction.cpp
layout: document
redirect_from:
- /library/tests/daily_additive_tree_reconstruction.cpp
- /library/tests/daily_additive_tree_reconstruction.cpp.html
title: tests/daily_additive_tree_reconstruction.cpp
---
