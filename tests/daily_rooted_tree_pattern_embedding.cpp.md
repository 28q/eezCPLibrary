---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteMatching.hpp
    title: "\u4E8C\u90E8\u6700\u5927\u30DE\u30C3\u30C1\u30F3\u30B0\u30FB\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986"
  - icon: ':warning:'
    path: daily/tree/RootedTreePatternEmbedding.hpp
    title: "\u6839\u4ED8\u304D\u6728\u30D1\u30BF\u30FC\u30F3\u306E\u57CB\u3081\u8FBC\
      \u307F (RootedTreePatternEmbedding)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/RootedTreePatternEmbedding.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/RootedTreePatternEmbedding.hpp.html\n\
    #line 2 \"daily/graph/BipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteMatching.hpp.html\n\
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
    }\n\n} // namespace eez::daily\n#line 4 \"daily/tree/RootedTreePatternEmbedding.hpp\"\
    \n#include <concepts>\n#line 6 \"daily/tree/RootedTreePatternEmbedding.hpp\"\n\
    #include <functional>\n#line 8 \"daily/tree/RootedTreePatternEmbedding.hpp\"\n\
    #include <optional>\n#line 13 \"daily/tree/RootedTreePatternEmbedding.hpp\"\n\n\
    namespace eez::daily {\nstruct TreeEmbeddingAnyLabel { bool operator()(int,int)\
    \ const {return true;} };\n\ntemplate<class Compatible=TreeEmbeddingAnyLabel>\n\
    \    requires std::predicate<Compatible&,int,int>\nstd::optional<std::vector<int>>\
    \ embed_rooted_tree_pattern(\n    std::span<const int> pattern_parent,std::span<const\
    \ int> host_parent,\n    std::optional<int> host_anchor=std::nullopt,Compatible\
    \ compatible={}) {\n    using Id=std::size_t;\n    constexpr Id max_size=std::numeric_limits<int>::max()-1;\n\
    \    if(pattern_parent.size()>max_size || host_parent.size()>max_size)\n     \
    \   throw std::length_error(\"tree embedding vertex count\");\n    struct Forest\
    \ {\n        std::vector<std::vector<int>> children;\n        std::vector<int>\
    \ order,subtree;\n        int roots=0;\n    };\n    auto make_forest=[](std::span<const\
    \ int> parents) {\n        const int n=static_cast<int>(parents.size());\n   \
    \     Forest forest{std::vector<std::vector<int>>(n),{},std::vector<int>(n,1),0};\n\
    \        for(int v=0;v<n;++v) {\n            const int p=parents[v];\n       \
    \     if(p==-1) forest.order.push_back(v);\n            else {\n             \
    \   if(p<0 || p>=n) throw std::out_of_range(\"tree embedding parent ID\");\n \
    \               forest.children[p].push_back(v);\n            }\n        }\n \
    \       forest.roots=static_cast<int>(forest.order.size());\n        for(Id i=0;i<forest.order.size();++i)\
    \ {\n            const int u=forest.order[i];\n            for(int v:forest.children[u])\
    \ forest.order.push_back(v);\n        }\n        if(forest.order.size()!=parents.size())\
    \ throw std::invalid_argument(\"tree embedding cyclic parents\");\n        for(auto\
    \ it=forest.order.rbegin();it!=forest.order.rend();++it) {\n            if(parents[*it]>=0)\
    \ forest.subtree[parents[*it]]+=forest.subtree[*it];\n        }\n        return\
    \ forest;\n    };\n    const auto pattern=make_forest(pattern_parent),host=make_forest(host_parent);\n\
    \    const int p=static_cast<int>(pattern_parent.size()),h=static_cast<int>(host_parent.size());\n\
    \    if(host_anchor && (*host_anchor<0 || *host_anchor>=h)) throw std::out_of_range(\"\
    tree embedding anchor\");\n    if(p && pattern.roots!=1) throw std::invalid_argument(\"\
    pattern must be one rooted tree\");\n    if(!p) return std::vector<int>{};\n \
    \   if(p>h) return std::nullopt;\n    const int root=pattern.order.front();\n\
    \    std::vector<std::vector<bool>> ok(p,std::vector<bool>(h));\n    std::vector<std::pair<int,int>>\
    \ edges;\n    auto pair_children=[&](int u,int v) {\n        const auto& l=pattern.children[u];\n\
    \        const auto& r=host.children[v];\n        edges.clear();\n        using\
    \ Limit=std::numeric_limits<int>;\n        for(int i=0;i<static_cast<int>(l.size());++i)\n\
    \            for(int j=0;j<static_cast<int>(r.size());++j) if(ok[l[i]][r[j]])\
    \ {\n                if(edges.size()==static_cast<Id>(Limit::max())) throw std::length_error(\"\
    tree embedding matching size\");\n                edges.emplace_back(i,j);\n \
    \           }\n        return bipartite_matching(static_cast<int>(l.size()),static_cast<int>(r.size()),edges);\n\
    \    };\n    for(auto it=pattern.order.rbegin();it!=pattern.order.rend();++it)\
    \ {\n        const int u=*it;\n        for(int v=0;v<h;++v) {\n            if(u==root\
    \ && host_anchor && v!=*host_anchor) continue;\n            if(pattern.subtree[u]>host.subtree[v]\
    \ || pattern.children[u].size()>host.children[v].size() ||\n                !std::invoke(compatible,u,v))\
    \ continue;\n            if(pattern.children[u].empty()) ok[u][v]=true;\n    \
    \        else ok[u][v]=pair_children(u,v).edge_ids.size()==pattern.children[u].size();\n\
    \        }\n    }\n    int anchor=-1;\n    for(int v=0;v<h;++v) if(ok[root][v])\
    \ {anchor=v;break;}\n    if(anchor<0) return std::nullopt;\n    std::vector<int>\
    \ image(p,-1);\n    image[root]=anchor;\n    // Distinct matched host children\
    \ have disjoint subtrees, so local witnesses compose.\n    for(int u:pattern.order)\
    \ {\n        if(pattern.children[u].empty()) continue;\n        const int v=image[u];\n\
    \        const auto matching=pair_children(u,v);\n        for(int e:matching.edge_ids)\
    \ {\n            auto [a,b]=edges[e];\n            image[pattern.children[u][a]]=host.children[v][b];\n\
    \        }\n    }\n    return image;\n}\n\n}  // namespace eez::daily\n#line 3\
    \ \"tests/daily_rooted_tree_pattern_embedding.cpp\"\n#include <cassert>\n#include\
    \ <numeric>\n#line 6 \"tests/daily_rooted_tree_pattern_embedding.cpp\"\n#include\
    \ <random>\n#line 9 \"tests/daily_rooted_tree_pattern_embedding.cpp\"\nusing namespace\
    \ eez::daily;\n\nint main() {\n    std::mt19937 gen(992713);\n    auto r=[&](unsigned\
    \ n){return static_cast<int>(gen()%n);};\n    auto forest=[&](int n,bool one_root)\
    \ {\n        std::vector<int> order(n),parent(n,-1);\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::shuffle(order.begin(),order.end(),gen);\n        for(int i=1;i<n;++i)\
    \ if(one_root || r(4))\n            parent[order[i]]=order[r(i)];\n        return\
    \ std::pair{parent,order};\n    };\n    for(int it=0;it<3900;++it) {\n       \
    \ const int hn=r(10),pn=r(7);\n        auto [hp,ho]=forest(hn,false);\n      \
    \  auto [pp,po]=forest(pn,true);\n        std::vector<std::vector<bool>> match(pn,std::vector<bool>(hn));\n\
    \        for(auto& row:match) for(int v=0;v<hn;++v) row[v]=it%3?r(4)!=0:true;\n\
    \        const auto compatible=[&](int u,int v){return match[u][v];};\n      \
    \  std::optional<int> anchor=hn && r(2)?std::optional<int>{r(hn)}:std::nullopt;\n\
    \        std::vector<int> image(pn,-1);\n        std::vector<bool> used(hn);\n\
    \        // Enumerate all compatible injections respecting the parent constraint\
    \ directly.\n        auto brute=[&](auto self,int k)->bool {\n            if(k==pn)\
    \ return true;\n            const int u=po[k],parent=pp[u];\n            for(int\
    \ v=0;v<hn;++v) if(!used[v] && compatible(u,v) &&\n                (parent>=0?hp[v]==image[parent]:!anchor\
    \ || *anchor==v)) {\n                image[u]=v;used[v]=true;\n              \
    \  if(self(self,k+1)) return true;\n                used[v]=false;\n         \
    \   }\n            return false;\n        };\n        const bool expected=brute(brute,0);\n\
    \        const auto got=embed_rooted_tree_pattern(pp,hp,anchor,compatible);\n\
    \        assert(bool(got)==expected);\n        if(got) {\n            assert(got->size()==pp.size());\n\
    \            std::vector<bool> seen(hn);\n            for(int p=0;p<pn;++p) {\n\
    \                const int h=got->at(p);\n                assert(!seen.at(h) &&\
    \ compatible(p,h));seen[h]=true;\n                if(pp[p]>=0) assert(hp[h]==got->at(pp[p]));\n\
    \                else if(anchor) assert(h==*anchor);\n            }\n        }\n\
    \    }\n    const std::vector<int> single{-1},cycle{1,0},multi{-1,-1},invalid{2};\n\
    \    try { (void)embed_rooted_tree_pattern(single,cycle);assert(false); }\n  \
    \  catch(const std::invalid_argument&) {}\n    try { (void)embed_rooted_tree_pattern(multi,single);assert(false);\
    \ }\n    catch(const std::invalid_argument&) {}\n    try { (void)embed_rooted_tree_pattern(single,invalid);assert(false);\
    \ }\n    catch(const std::out_of_range&) {}\n    try { (void)embed_rooted_tree_pattern(single,single,1);assert(false);\
    \ }\n    catch(const std::out_of_range&) {}\n    // The first pattern child can\
    \ use either host child, but the second requires one.\n    const std::vector<int>\
    \ star{-1,0,0};\n    const auto inject=embed_rooted_tree_pattern(star,star,0,[](int\
    \ p,int h){return p!=2 || h==1;});\n    assert(inject && (*inject)[1]==2 && (*inject)[2]==1);\n\
    \n    std::vector<int> chain(150000);\n    std::iota(chain.begin(),chain.end(),-1);\n\
    \    const std::vector<int> path{-1,0,1,2};\n    assert(embed_rooted_tree_pattern(path,chain,149996)==std::vector<int>({149996,149997,149998,149999}));\n\
    \    assert(!embed_rooted_tree_pattern(path,chain,149997));\n}\n"
  code: "#include \"../daily/tree/RootedTreePatternEmbedding.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <numeric>\n#include <optional>\n#include <random>\n\
    #include <stdexcept>\n#include <vector>\nusing namespace eez::daily;\n\nint main()\
    \ {\n    std::mt19937 gen(992713);\n    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n\
    \    auto forest=[&](int n,bool one_root) {\n        std::vector<int> order(n),parent(n,-1);\n\
    \        std::iota(order.begin(),order.end(),0);\n        std::shuffle(order.begin(),order.end(),gen);\n\
    \        for(int i=1;i<n;++i) if(one_root || r(4))\n            parent[order[i]]=order[r(i)];\n\
    \        return std::pair{parent,order};\n    };\n    for(int it=0;it<3900;++it)\
    \ {\n        const int hn=r(10),pn=r(7);\n        auto [hp,ho]=forest(hn,false);\n\
    \        auto [pp,po]=forest(pn,true);\n        std::vector<std::vector<bool>>\
    \ match(pn,std::vector<bool>(hn));\n        for(auto& row:match) for(int v=0;v<hn;++v)\
    \ row[v]=it%3?r(4)!=0:true;\n        const auto compatible=[&](int u,int v){return\
    \ match[u][v];};\n        std::optional<int> anchor=hn && r(2)?std::optional<int>{r(hn)}:std::nullopt;\n\
    \        std::vector<int> image(pn,-1);\n        std::vector<bool> used(hn);\n\
    \        // Enumerate all compatible injections respecting the parent constraint\
    \ directly.\n        auto brute=[&](auto self,int k)->bool {\n            if(k==pn)\
    \ return true;\n            const int u=po[k],parent=pp[u];\n            for(int\
    \ v=0;v<hn;++v) if(!used[v] && compatible(u,v) &&\n                (parent>=0?hp[v]==image[parent]:!anchor\
    \ || *anchor==v)) {\n                image[u]=v;used[v]=true;\n              \
    \  if(self(self,k+1)) return true;\n                used[v]=false;\n         \
    \   }\n            return false;\n        };\n        const bool expected=brute(brute,0);\n\
    \        const auto got=embed_rooted_tree_pattern(pp,hp,anchor,compatible);\n\
    \        assert(bool(got)==expected);\n        if(got) {\n            assert(got->size()==pp.size());\n\
    \            std::vector<bool> seen(hn);\n            for(int p=0;p<pn;++p) {\n\
    \                const int h=got->at(p);\n                assert(!seen.at(h) &&\
    \ compatible(p,h));seen[h]=true;\n                if(pp[p]>=0) assert(hp[h]==got->at(pp[p]));\n\
    \                else if(anchor) assert(h==*anchor);\n            }\n        }\n\
    \    }\n    const std::vector<int> single{-1},cycle{1,0},multi{-1,-1},invalid{2};\n\
    \    try { (void)embed_rooted_tree_pattern(single,cycle);assert(false); }\n  \
    \  catch(const std::invalid_argument&) {}\n    try { (void)embed_rooted_tree_pattern(multi,single);assert(false);\
    \ }\n    catch(const std::invalid_argument&) {}\n    try { (void)embed_rooted_tree_pattern(single,invalid);assert(false);\
    \ }\n    catch(const std::out_of_range&) {}\n    try { (void)embed_rooted_tree_pattern(single,single,1);assert(false);\
    \ }\n    catch(const std::out_of_range&) {}\n    // The first pattern child can\
    \ use either host child, but the second requires one.\n    const std::vector<int>\
    \ star{-1,0,0};\n    const auto inject=embed_rooted_tree_pattern(star,star,0,[](int\
    \ p,int h){return p!=2 || h==1;});\n    assert(inject && (*inject)[1]==2 && (*inject)[2]==1);\n\
    \n    std::vector<int> chain(150000);\n    std::iota(chain.begin(),chain.end(),-1);\n\
    \    const std::vector<int> path{-1,0,1,2};\n    assert(embed_rooted_tree_pattern(path,chain,149996)==std::vector<int>({149996,149997,149998,149999}));\n\
    \    assert(!embed_rooted_tree_pattern(path,chain,149997));\n}\n"
  dependsOn:
  - daily/tree/RootedTreePatternEmbedding.hpp
  - daily/graph/BipartiteMatching.hpp
  isVerificationFile: false
  path: tests/daily_rooted_tree_pattern_embedding.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_rooted_tree_pattern_embedding.cpp
layout: document
redirect_from:
- /library/tests/daily_rooted_tree_pattern_embedding.cpp
- /library/tests/daily_rooted_tree_pattern_embedding.cpp.html
title: tests/daily_rooted_tree_pattern_embedding.cpp
---
