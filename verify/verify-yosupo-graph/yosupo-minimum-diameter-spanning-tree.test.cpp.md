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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/minimum_diameter_spanning_tree
    links:
    - https://judge.yosupo.jp/problem/minimum_diameter_spanning_tree
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-minimum-diameter-spanning-tree.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/minimum_diameter_spanning_tree\"\
    \n#line 2 \"daily/graph/AbsoluteGraphCenter.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/AbsoluteGraphCenter.hpp.html\n\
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
    \ }\n};\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/yosupo-minimum-diameter-spanning-tree.test.cpp\"\
    \n\n#include <iostream>\n#include <string>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,m;\n    if (!(std::cin>>n>>m)) return 0;\n\
    \    std::vector<eez::daily::AbsoluteGraphCenter::Edge> edges(m);\n    for(auto&\
    \ e:edges) std::cin>>e.u>>e.v>>e.weight;\n    auto res=eez::daily::AbsoluteGraphCenter(n,std::move(edges)).minimum_diameter_spanning_tree();\n\
    \    if(!res) return 1;\n    auto d=res->center.twice_radius;\n    std::string\
    \ out;\n    do { out.push_back(char('0'+d%10)); d/=10; } while(d);\n    std::reverse(out.begin(),out.end());\n\
    \    std::cout<<out<<'\\n';\n    for(std::size_t i=0;i<res->edges.size();++i)\n\
    \        std::cout<<res->edges[i]<<(i+1==res->edges.size()?'\\n':' ');\n    if(res->edges.empty())\
    \ std::cout<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/minimum_diameter_spanning_tree\"\
    \n#include \"../../daily/graph/AbsoluteGraphCenter.hpp\"\n\n#include <iostream>\n\
    #include <string>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n   \
    \ std::cin.tie(nullptr);\n    int n,m;\n    if (!(std::cin>>n>>m)) return 0;\n\
    \    std::vector<eez::daily::AbsoluteGraphCenter::Edge> edges(m);\n    for(auto&\
    \ e:edges) std::cin>>e.u>>e.v>>e.weight;\n    auto res=eez::daily::AbsoluteGraphCenter(n,std::move(edges)).minimum_diameter_spanning_tree();\n\
    \    if(!res) return 1;\n    auto d=res->center.twice_radius;\n    std::string\
    \ out;\n    do { out.push_back(char('0'+d%10)); d/=10; } while(d);\n    std::reverse(out.begin(),out.end());\n\
    \    std::cout<<out<<'\\n';\n    for(std::size_t i=0;i<res->edges.size();++i)\n\
    \        std::cout<<res->edges[i]<<(i+1==res->edges.size()?'\\n':' ');\n    if(res->edges.empty())\
    \ std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/graph/AbsoluteGraphCenter.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-minimum-diameter-spanning-tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-minimum-diameter-spanning-tree.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-minimum-diameter-spanning-tree.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-minimum-diameter-spanning-tree.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-minimum-diameter-spanning-tree.test.cpp
---
