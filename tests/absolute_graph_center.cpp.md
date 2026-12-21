---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/AbsoluteGraphCenter.hpp
    title: "\u8FBA\u306E\u5185\u90E8\u3092\u542B\u3080\u7121\u5411\u30B0\u30E9\u30D5\
      \u306E\u7D76\u5BFE\u4E2D\u5FC3\u3068\u6700\u5C0F\u76F4\u5F84\u5168\u57DF\u6728"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/AbsoluteGraphCenter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/AbsoluteGraphCenter.hpp.html\n\
    \n#include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <numeric>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Center of a weighted undirected graph, including\
    \ points inside edges.\nclass AbsoluteGraphCenter {\npublic:\n    using Weight=std::uint64_t;\n\
    \    using Wide=__uint128_t;\n    struct Edge { int u,v; Weight weight; };\n \
    \   struct Center {\n        Wide twice_radius;\n        int vertex,edge; // edge\
    \ == -1 at a vertex, vertex == -1 inside an edge\n        Wide twice_offset; //\
    \ measured from edges[edge].u\n    };\n    struct Tree { Center center; std::vector<int>\
    \ edges; };\n\nprivate:\n    static constexpr Wide inf=~Wide(0);\n    using Item=std::pair<Wide,int>;\n\
    \    using Adj=std::vector<std::vector<std::pair<int,int>>>;\n    std::vector<Edge>\
    \ edges;\n    Adj adj;\n    struct Search { std::vector<Wide> dist; std::vector<int>\
    \ parent; };\n\n    Search dijkstra(std::span<const Item> seeds,int scale) const\
    \ {\n        Search a{std::vector<Wide>(adj.size(),inf),std::vector<int>(adj.size(),-1)};\n\
    \        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pending;\n\
    \        for(auto [d,u]:seeds) if(d<a.dist[u]) {\n            a.dist[u]=d;\n \
    \           pending.emplace(d,u);\n        }\n        while(!pending.empty())\
    \ {\n            auto [d,u]=pending.top(); pending.pop();\n            if(d!=a.dist[u])\
    \ continue;\n            for(auto [v,id]:adj[u]) {\n                Wide next=d+Wide(edges[id].weight)*scale;\n\
    \                if(next>=a.dist[v]) continue;\n                a.dist[v]=next;\
    \ a.parent[v]=id;\n                pending.emplace(next,v);\n            }\n \
    \       }\n        return a;\n    }\n\npublic:\n    AbsoluteGraphCenter(int n,std::vector<Edge>\
    \ input) : edges(std::move(input)) {\n        if(n<=0) throw std::invalid_argument(\"\
    empty graph\");\n        if(edges.size()>std::size_t(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"too many graph edges\");\n        adj.resize(n);\n\
    \        for(int id=0;id<int(edges.size());++id) {\n            auto [u,v,w]=edges[id];\n\
    \            if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"edge endpoint\"\
    );\n            adj[u].emplace_back(v,id);\n            adj[v].emplace_back(u,id);\n\
    \        }\n    }\n\n    std::optional<Center> center(std::span<const int> terminals)\
    \ const {\n        if(terminals.empty()) throw std::invalid_argument(\"empty terminal\
    \ set\");\n        const int n=int(adj.size());\n        std::vector<int> labels(terminals.begin(),terminals.end());\n\
    \        std::sort(labels.begin(),labels.end());\n        labels.erase(std::unique(labels.begin(),labels.end()),labels.end());\n\
    \        for(int v:labels) if(v<0 || v>=n) throw std::out_of_range(\"terminal\
    \ vertex\");\n        const int k=int(labels.size());\n        std::vector<std::vector<Wide>>\
    \ dist;\n        for(int v:labels) {\n            const Item seed{0,v};\n    \
    \        auto d=dijkstra(std::span<const Item>(&seed,1),1).dist;\n           \
    \ if(d[labels.front()]==inf) return std::nullopt;\n            dist.push_back(std::move(d));\n\
    \        }\n        Center best{inf,-1,-1,0};\n        std::vector<std::vector<int>>\
    \ order(n);\n        for(int u=0;u<n;++u) if(dist[0][u]!=inf) {\n            auto&\
    \ row=order[u];\n            row.resize(k);\n            std::iota(row.begin(),row.end(),0);\n\
    \            std::sort(row.begin(),row.end(),[&](int a,int b){return dist[a][u]>dist[b][u];});\n\
    \            Wide radius=2*dist[row[0]][u];\n            if(radius<best.twice_radius)\
    \ best={radius,u,-1,0};\n        }\n\n        for(int id=0;id<int(edges.size());++id)\
    \ {\n            auto [u,v,weight]=edges[id];\n            if(u==v || !weight\
    \ || order[u].empty()) continue;\n            const Wide w=weight, end=2*w;\n\
    \            Wide prev_cut=0, prev_dv=0;\n            bool switched=false;\n \
    \           const auto& row=order[u];\n            for(int i=0;i<k;) {\n     \
    \           Wide du=dist[row[i]][u],dv=0;\n                do { dv=std::max(dv,dist[row[i++]][v]);\
    \ }\n                while(i<k && dist[row[i]][u]==du);\n                if(switched\
    \ && dv<=prev_dv) continue; // dominated terminal pair\n\n                const\
    \ Wide cut=dv+w-du;\n                Wide x=prev_cut;\n                Wide radius=2*du+x;\n\
    \                if(switched) {\n                    // Envelope on [prev_cut,cut]\
    \ is max(flat_up+x,flat_down-x).\n                    const Wide flat_up=2*du,flat_down=2*(w+prev_dv);\n\
    \                    if(flat_down>flat_up) x=std::clamp((flat_down-flat_up)/2,prev_cut,cut);\n\
    \                    radius=std::max(flat_up+x,flat_down-x);\n               \
    \ }\n                if(x && x<end && radius<best.twice_radius)\n            \
    \        best={radius,-1,id,x};\n                switched=true;\n            \
    \    prev_cut=cut; prev_dv=dv;\n            }\n            // After the last switch\
    \ all lines decrease, so the endpoint\n            // already examined among the\
    \ vertices is optimal on that tail.\n        }\n        return best;\n    }\n\n\
    \    std::optional<Tree> minimum_diameter_spanning_tree() const {\n        std::vector<int>\
    \ terminals(adj.size());\n        std::iota(terminals.begin(),terminals.end(),0);\n\
    \        auto c=center(terminals);\n        if(!c) return std::nullopt;\n    \
    \    std::vector<Item> seeds;\n        if(c->edge==-1) seeds.emplace_back(0,c->vertex);\n\
    \        else {\n            auto [u,v,w]=edges[c->edge];\n            seeds.emplace_back(c->twice_offset,u);\n\
    \            seeds.emplace_back(2*Wide(w)-c->twice_offset,v);\n        }\n   \
    \     auto search=dijkstra(seeds,2);\n        std::vector<int> result;\n     \
    \   int roots=0;\n        for(int id:search.parent) {\n            if(id==-1)\
    \ ++roots;\n            else result.push_back(id);\n        }\n        if(roots==2)\
    \ result.push_back(c->edge);\n        return Tree{*c,std::move(result)};\n   \
    \ }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/absolute_graph_center.cpp\"\
    \n\n#include <bit>\n#include <cassert>\n#include <random>\n#include <set>\n\n\
    using Index=eez::daily::AbsoluteGraphCenter;\nusing Edge=Index::Edge;\nusing Wide=Index::Wide;\n\
    constexpr Wide inf=Wide(1)<<120;\n\nstatic auto floyd(int n,const std::vector<Edge>&\
    \ edges) {\n    std::vector<std::vector<Wide>> d(n,std::vector<Wide>(n,inf));\n\
    \    for(int u=0;u<n;++u) d[u][u]=0;\n    for(auto [u,v,w]:edges) d[u][v]=d[v][u]=std::min(d[u][v],Wide(w));\n\
    \    for(int i=0;i<n;++i) for(int u=0;u<n;++u) for(int v=0;v<n;++v)\n        d[u][v]=std::min(d[u][v],d[u][i]+d[i][v]);\n\
    \    return d;\n}\nstatic Wide diameter(int n,const std::vector<Edge>& e) {\n\
    \    auto d=floyd(n,e);\n    Wide out=0;\n    for(const auto& row:d) for(Wide\
    \ x:row) out=std::max(out,x);\n    return out;\n}\nstatic void check_center(int\
    \ n,const std::vector<Edge>& edges,const std::vector<int>& t) {\n    Index index(n,edges);\n\
    \    auto result=index.center(t);\n    auto d=floyd(n,edges);\n    Wide best=inf;\n\
    \    auto value=[&](int u,int v,Wide w,Wide x) {\n        Wide r=0;\n        for(int\
    \ s:t)\n            r=std::max(r,std::min({inf,2*d[s][u]+x,2*d[s][v]+2*w-x}));\n\
    \        return r;\n    };\n    for(int u=0;u<n;++u) best=std::min(best,value(u,u,0,0));\n\
    \    for(auto [u,v,w]:edges) for(Wide x=0;x<=2*Wide(w);++x)\n        best=std::min(best,value(u,v,w,x));\n\
    \    assert(result.has_value()==(best!=inf));\n    if(result) {\n        assert(result->twice_radius==best);\n\
    \        if(result->edge==-1) {\n            int u=result->vertex;\n         \
    \   assert(0<=u && u<n && value(u,u,0,0)==best);\n        } else {\n         \
    \   auto [u,v,w]=edges.at(result->edge);\n            assert(result->vertex==-1\
    \ && result->twice_offset>0 &&\n                   result->twice_offset<2*Wide(w));\n\
    \            assert(value(u,v,w,result->twice_offset)==best);\n        }\n   \
    \ }\n}\nstatic void check_tree(int n,const std::vector<Edge>& edges) {\n    Index\
    \ index(n,edges);\n    auto got=index.minimum_diameter_spanning_tree();\n    Wide\
    \ best=inf;\n    for(unsigned mask=0;mask<(1u<<edges.size());++mask) if(std::popcount(mask)==n-1)\
    \ {\n        std::vector<Edge> subset;\n        for(unsigned i=0;i<edges.size();++i)\
    \ if((mask>>i)&1u) subset.push_back(edges[i]);\n        best=std::min(best,diameter(n,subset));\n\
    \    }\n    assert(bool(got)==(best!=inf));\n    if(got) {\n        std::vector<Edge>\
    \ certificate;\n        std::set<int> ids(got->edges.begin(),got->edges.end());\n\
    \        assert(int(got->edges.size())==n-1 && ids.size()==got->edges.size());\n\
    \        for(int i:ids) certificate.push_back(edges.at(i));\n        assert(got->center.twice_radius==best\
    \ && diameter(n,certificate)==best);\n    }\n}\nint main() {\n    std::mt19937\
    \ rng(415132);\n    for(int t=0;t<4300;++t) {\n        int n=1+rng()%7,m=rng()%12;\n\
    \        std::vector<Edge> edges;\n        for(int i=0;i<m;++i) edges.push_back({int(rng()%n),int(rng()%n),rng()%8});\n\
    \        std::vector<int> labels;\n        for(int i=0;i<n;++i) if(rng()%2) labels.push_back(i);\n\
    \        if(labels.empty()) labels.push_back(rng()%n);\n        if(t%3==0) labels.push_back(labels.front());\n\
    \        check_center(n,edges,labels);\n        if(t<1250) check_tree(n,edges);\n\
    \    }\n    const Wide max=std::numeric_limits<Index::Weight>::max();\n    using\
    \ W=Index::Weight;\n    Index extremes(4,{{0,1,W(max)},{1,2,W(max)},{2,3,W(max)}});\n\
    \    auto tree=extremes.minimum_diameter_spanning_tree();\n    assert(tree &&\
    \ tree->center.twice_radius==3*max &&\n           tree->center.edge==1 && tree->center.twice_offset==max);\n\
    \    assert(tree->edges.size()==3);\n    check_tree(3,{{0,1,W(max)},{1,2,W(max)},{0,2,0},{0,0,W(max)}});\n\
    \    Index disconnected(3,{{0,1,W(max)},{1,1,0},{2,2,1}});\n    const int a[]={1,0},b[]={1,2};\n\
    \    auto c=disconnected.center(a);\n    assert(c && c->twice_radius==max && c->twice_offset==max);\n\
    \    assert(!disconnected.center(b) && !disconnected.minimum_diameter_spanning_tree());\n\
    }\n"
  code: "#include \"../daily/graph/AbsoluteGraphCenter.hpp\"\n\n#include <bit>\n#include\
    \ <cassert>\n#include <random>\n#include <set>\n\nusing Index=eez::daily::AbsoluteGraphCenter;\n\
    using Edge=Index::Edge;\nusing Wide=Index::Wide;\nconstexpr Wide inf=Wide(1)<<120;\n\
    \nstatic auto floyd(int n,const std::vector<Edge>& edges) {\n    std::vector<std::vector<Wide>>\
    \ d(n,std::vector<Wide>(n,inf));\n    for(int u=0;u<n;++u) d[u][u]=0;\n    for(auto\
    \ [u,v,w]:edges) d[u][v]=d[v][u]=std::min(d[u][v],Wide(w));\n    for(int i=0;i<n;++i)\
    \ for(int u=0;u<n;++u) for(int v=0;v<n;++v)\n        d[u][v]=std::min(d[u][v],d[u][i]+d[i][v]);\n\
    \    return d;\n}\nstatic Wide diameter(int n,const std::vector<Edge>& e) {\n\
    \    auto d=floyd(n,e);\n    Wide out=0;\n    for(const auto& row:d) for(Wide\
    \ x:row) out=std::max(out,x);\n    return out;\n}\nstatic void check_center(int\
    \ n,const std::vector<Edge>& edges,const std::vector<int>& t) {\n    Index index(n,edges);\n\
    \    auto result=index.center(t);\n    auto d=floyd(n,edges);\n    Wide best=inf;\n\
    \    auto value=[&](int u,int v,Wide w,Wide x) {\n        Wide r=0;\n        for(int\
    \ s:t)\n            r=std::max(r,std::min({inf,2*d[s][u]+x,2*d[s][v]+2*w-x}));\n\
    \        return r;\n    };\n    for(int u=0;u<n;++u) best=std::min(best,value(u,u,0,0));\n\
    \    for(auto [u,v,w]:edges) for(Wide x=0;x<=2*Wide(w);++x)\n        best=std::min(best,value(u,v,w,x));\n\
    \    assert(result.has_value()==(best!=inf));\n    if(result) {\n        assert(result->twice_radius==best);\n\
    \        if(result->edge==-1) {\n            int u=result->vertex;\n         \
    \   assert(0<=u && u<n && value(u,u,0,0)==best);\n        } else {\n         \
    \   auto [u,v,w]=edges.at(result->edge);\n            assert(result->vertex==-1\
    \ && result->twice_offset>0 &&\n                   result->twice_offset<2*Wide(w));\n\
    \            assert(value(u,v,w,result->twice_offset)==best);\n        }\n   \
    \ }\n}\nstatic void check_tree(int n,const std::vector<Edge>& edges) {\n    Index\
    \ index(n,edges);\n    auto got=index.minimum_diameter_spanning_tree();\n    Wide\
    \ best=inf;\n    for(unsigned mask=0;mask<(1u<<edges.size());++mask) if(std::popcount(mask)==n-1)\
    \ {\n        std::vector<Edge> subset;\n        for(unsigned i=0;i<edges.size();++i)\
    \ if((mask>>i)&1u) subset.push_back(edges[i]);\n        best=std::min(best,diameter(n,subset));\n\
    \    }\n    assert(bool(got)==(best!=inf));\n    if(got) {\n        std::vector<Edge>\
    \ certificate;\n        std::set<int> ids(got->edges.begin(),got->edges.end());\n\
    \        assert(int(got->edges.size())==n-1 && ids.size()==got->edges.size());\n\
    \        for(int i:ids) certificate.push_back(edges.at(i));\n        assert(got->center.twice_radius==best\
    \ && diameter(n,certificate)==best);\n    }\n}\nint main() {\n    std::mt19937\
    \ rng(415132);\n    for(int t=0;t<4300;++t) {\n        int n=1+rng()%7,m=rng()%12;\n\
    \        std::vector<Edge> edges;\n        for(int i=0;i<m;++i) edges.push_back({int(rng()%n),int(rng()%n),rng()%8});\n\
    \        std::vector<int> labels;\n        for(int i=0;i<n;++i) if(rng()%2) labels.push_back(i);\n\
    \        if(labels.empty()) labels.push_back(rng()%n);\n        if(t%3==0) labels.push_back(labels.front());\n\
    \        check_center(n,edges,labels);\n        if(t<1250) check_tree(n,edges);\n\
    \    }\n    const Wide max=std::numeric_limits<Index::Weight>::max();\n    using\
    \ W=Index::Weight;\n    Index extremes(4,{{0,1,W(max)},{1,2,W(max)},{2,3,W(max)}});\n\
    \    auto tree=extremes.minimum_diameter_spanning_tree();\n    assert(tree &&\
    \ tree->center.twice_radius==3*max &&\n           tree->center.edge==1 && tree->center.twice_offset==max);\n\
    \    assert(tree->edges.size()==3);\n    check_tree(3,{{0,1,W(max)},{1,2,W(max)},{0,2,0},{0,0,W(max)}});\n\
    \    Index disconnected(3,{{0,1,W(max)},{1,1,0},{2,2,1}});\n    const int a[]={1,0},b[]={1,2};\n\
    \    auto c=disconnected.center(a);\n    assert(c && c->twice_radius==max && c->twice_offset==max);\n\
    \    assert(!disconnected.center(b) && !disconnected.minimum_diameter_spanning_tree());\n\
    }\n"
  dependsOn:
  - daily/graph/AbsoluteGraphCenter.hpp
  isVerificationFile: false
  path: tests/absolute_graph_center.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/absolute_graph_center.cpp
layout: document
redirect_from:
- /library/tests/absolute_graph_center.cpp
- /library/tests/absolute_graph_center.cpp.html
title: tests/absolute_graph_center.cpp
---
