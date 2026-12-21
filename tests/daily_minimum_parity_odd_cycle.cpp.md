---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/MinimumParityOddCycle.hpp
    title: "\u8FBA\u30E9\u30D9\u30EB\u306E XOR \u304C 1 \u3068\u306A\u308B\u6700\u77ED\
      \u9589\u8DEF (MinimumParityOddCycle)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/MinimumParityOddCycle.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MinimumParityOddCycle.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct ParityCycleEdge { int u,v; std::uint64_t weight; bool\
    \ bit = true; };\nstruct ParityOddCycle {\n    std::uint64_t weight;\n    std::vector<int>\
    \ vertices; // Repeats the initial vertex at the end.\n    std::vector<std::size_t>\
    \ edge_ids;\n};\n\n// Minimum lexicographic (weight, length) undirected cycle\
    \ of edge XOR 1.\ninline std::optional<ParityOddCycle> minimum_parity_odd_cycle(\n\
    \    int n,std::span<const ParityCycleEdge> edges) {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    using Metric = std::pair<W,int>;\n    if (n\
    \ < 0 || n > std::numeric_limits<int>::max()/2)\n        throw std::invalid_argument(\"\
    invalid parity cycle graph size\");\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ graph(n);\n    for (Id e = 0; e < edges.size(); ++e) {\n        const auto [u,v,w,b]\
    \ = edges[e];\n        if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"\
    parity cycle endpoint\");\n        graph[u].emplace_back(v,e); graph[v].emplace_back(u,e);\n\
    \    }\n\n    std::vector<int> color(n,-1),local(n), component;\n    std::optional<Metric>\
    \ best;\n    std::optional<ParityOddCycle> answer;\n    for (int r = 0; r < n;\
    \ ++r) if (color[r] < 0) {\n        component.assign(1,r);\n        color[r] =\
    \ 0; local[r] = 0;\n        bool conflict = false;\n        for (Id i = 0; i <\
    \ component.size(); ++i) {\n            const int u = component[i];\n        \
    \    for (auto [v,e] : graph[u]) {\n                const int c = color[u]^edges[e].bit;\n\
    \                if (color[v] < 0) {\n                    color[v] = c;\n    \
    \                local[v] = static_cast<int>(component.size()); component.push_back(v);\n\
    \                } else if (color[v] != c) conflict = true;\n            }\n \
    \       }\n        if (!conflict) continue;\n\n        std::vector<std::optional<Metric>>\
    \ dist(2*component.size());\n        std::vector<std::pair<int,Id>> prev(dist.size());\n\
    \        using Item = std::tuple<W,int,int>;\n        for (Id s = 0; s < component.size();\
    \ ++s) {\n            if (best && *best == Metric{0,1}) return answer;\n     \
    \       const int source = static_cast<int>(2*s), target = source+1;\n       \
    \     std::fill(dist.begin(),dist.end(),std::nullopt);\n            std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n            dist[source] = Metric{0,0}; q.emplace(0,0,source);\n       \
    \     while (!q.empty()) {\n                const auto [d,h,x] = q.top(); q.pop();\n\
    \                const Metric position{d,h};\n                if (best && position\
    \ >= *best) break;\n                if (position != *dist[x]) continue;\n    \
    \            if (x == target) {\n                    best = position;\n      \
    \              ParityOddCycle cycle{d,{component[x/2]},{}};\n                \
    \    for (int p = x; p != source;) {\n                        const auto [before,edge]\
    \ = prev[p];\n                        cycle.edge_ids.push_back(edge);\n      \
    \                  cycle.vertices.push_back(component[before/2]);\n          \
    \              p = before;\n                    }\n                    std::reverse(cycle.vertices.begin(),cycle.vertices.end());\n\
    \                    std::reverse(cycle.edge_ids.begin(),cycle.edge_ids.end());\n\
    \                    answer = std::move(cycle);\n                    break;\n\
    \                }\n                const int u = component[x/2];\n          \
    \      for (auto [v,e] : graph[u]) {\n                    const auto w = edges[e].weight;\n\
    \                    if (w > std::numeric_limits<W>::max()-d) continue;\n    \
    \                const int y = 2*local[v]+((x&1)^edges[e].bit);\n            \
    \        const Metric next{d+w,h+1};\n                    if ((!best || next <\
    \ *best) && (!dist[y] || next < *dist[y])) {\n                        dist[y]\
    \ = next; prev[y] = {x,e}; q.emplace(next.first,next.second,y);\n            \
    \        }\n                }\n            }\n        }\n    }\n    return answer;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"tests/daily_minimum_parity_odd_cycle.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ W=std::uint64_t;\nint main() {\n    std::mt19937 rng(519445);\n    for(int trial=0;trial<5700;++trial)\
    \ {\n        const int n=1+rng()%8;\n        std::vector<ParityCycleEdge> edges;\n\
    \        std::vector<std::vector<std::pair<int,int>>> g(n);\n        for(int m=rng()%20;m;--m)\
    \ {\n            int u=rng()%n,v=rng()%n;\n            edges.push_back({u,v,rng()%11,trial%3==0\
    \ || bool(rng()%2)});\n            const int id=static_cast<int>(edges.size())-1;\n\
    \            g[u].emplace_back(v,id);g[v].emplace_back(u,id);\n        }\n   \
    \     using Metric=std::pair<W,int>;\n        std::optional<Metric> best;\n  \
    \      for(int s=0;s<n;++s) {\n            auto dfs=[&](auto&& self,int u,int\
    \ prior,unsigned visited,W d,int h,bool bit)->void {\n                for(auto\
    \ [v,e]:g[u])if(e!=prior) {\n                    const auto w=edges[e].weight+d;\n\
    \                    const bool p=bit^edges[e].bit;\n                    const\
    \ Metric candidate{w,h+1};\n                    if(best && candidate>=*best)continue;\n\
    \                    if(v==s){if(p)best=candidate;}\n                    else\
    \ if(!(visited>>v&1))self(self,v,e,visited|(1u<<v),w,h+1,p);\n               \
    \ }\n            };\n            dfs(dfs,s,-1,1u<<s,0,0,false);\n        }\n \
    \       const auto got=minimum_parity_odd_cycle(n,edges);\n        assert(bool(got)==bool(best));\n\
    \        if(!got)continue;\n        assert((Metric{got->weight,static_cast<int>(got->edge_ids.size())}==*best));\n\
    \        assert(got->vertices.size()==got->edge_ids.size()+1 && got->vertices.front()==got->vertices.back());\n\
    \        unsigned seen=0,used=0;bool parity=false;W w=0;\n        for(std::size_t\
    \ i=0;i<got->edge_ids.size();++i) {\n            const auto e=got->edge_ids[i];\n\
    \            const int u=got->vertices[i],v=got->vertices[i+1];\n            const\
    \ auto a=edges[e];\n            assert(((a.u==u && a.v==v)||(a.u==v && a.v==u))\
    \ && !(seen>>u&1) && !(used>>e&1));\n            seen|=1u<<u;used|=1u<<e;parity^=a.bit;w+=a.weight;\n\
    \        }\n        assert(w==got->weight && parity);\n    }\n    constexpr int\
    \ n=170000;\n    std::vector<ParityCycleEdge> chain;\n    for(int i=1;i<n;++i)chain.push_back({i-1,i,static_cast<W>(i%3),true});\n\
    \    assert(!minimum_parity_odd_cycle(n,chain));\n    chain.push_back({n, n+1,7,false});chain.push_back({n,n+1,1,true});\n\
    \    assert(minimum_parity_odd_cycle(n+2,chain)->weight==8);\n    const auto max=std::numeric_limits<W>::max();\n\
    \    const std::vector<ParityCycleEdge> wide{ {0,1,max,true},{0,1,1,false},{2,2,max,true}\
    \ };\n    assert(minimum_parity_odd_cycle(3,wide)->weight==max);\n}\n"
  code: "#include \"../daily/graph/MinimumParityOddCycle.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing W=std::uint64_t;\nint\
    \ main() {\n    std::mt19937 rng(519445);\n    for(int trial=0;trial<5700;++trial)\
    \ {\n        const int n=1+rng()%8;\n        std::vector<ParityCycleEdge> edges;\n\
    \        std::vector<std::vector<std::pair<int,int>>> g(n);\n        for(int m=rng()%20;m;--m)\
    \ {\n            int u=rng()%n,v=rng()%n;\n            edges.push_back({u,v,rng()%11,trial%3==0\
    \ || bool(rng()%2)});\n            const int id=static_cast<int>(edges.size())-1;\n\
    \            g[u].emplace_back(v,id);g[v].emplace_back(u,id);\n        }\n   \
    \     using Metric=std::pair<W,int>;\n        std::optional<Metric> best;\n  \
    \      for(int s=0;s<n;++s) {\n            auto dfs=[&](auto&& self,int u,int\
    \ prior,unsigned visited,W d,int h,bool bit)->void {\n                for(auto\
    \ [v,e]:g[u])if(e!=prior) {\n                    const auto w=edges[e].weight+d;\n\
    \                    const bool p=bit^edges[e].bit;\n                    const\
    \ Metric candidate{w,h+1};\n                    if(best && candidate>=*best)continue;\n\
    \                    if(v==s){if(p)best=candidate;}\n                    else\
    \ if(!(visited>>v&1))self(self,v,e,visited|(1u<<v),w,h+1,p);\n               \
    \ }\n            };\n            dfs(dfs,s,-1,1u<<s,0,0,false);\n        }\n \
    \       const auto got=minimum_parity_odd_cycle(n,edges);\n        assert(bool(got)==bool(best));\n\
    \        if(!got)continue;\n        assert((Metric{got->weight,static_cast<int>(got->edge_ids.size())}==*best));\n\
    \        assert(got->vertices.size()==got->edge_ids.size()+1 && got->vertices.front()==got->vertices.back());\n\
    \        unsigned seen=0,used=0;bool parity=false;W w=0;\n        for(std::size_t\
    \ i=0;i<got->edge_ids.size();++i) {\n            const auto e=got->edge_ids[i];\n\
    \            const int u=got->vertices[i],v=got->vertices[i+1];\n            const\
    \ auto a=edges[e];\n            assert(((a.u==u && a.v==v)||(a.u==v && a.v==u))\
    \ && !(seen>>u&1) && !(used>>e&1));\n            seen|=1u<<u;used|=1u<<e;parity^=a.bit;w+=a.weight;\n\
    \        }\n        assert(w==got->weight && parity);\n    }\n    constexpr int\
    \ n=170000;\n    std::vector<ParityCycleEdge> chain;\n    for(int i=1;i<n;++i)chain.push_back({i-1,i,static_cast<W>(i%3),true});\n\
    \    assert(!minimum_parity_odd_cycle(n,chain));\n    chain.push_back({n, n+1,7,false});chain.push_back({n,n+1,1,true});\n\
    \    assert(minimum_parity_odd_cycle(n+2,chain)->weight==8);\n    const auto max=std::numeric_limits<W>::max();\n\
    \    const std::vector<ParityCycleEdge> wide{ {0,1,max,true},{0,1,1,false},{2,2,max,true}\
    \ };\n    assert(minimum_parity_odd_cycle(3,wide)->weight==max);\n}\n"
  dependsOn:
  - daily/graph/MinimumParityOddCycle.hpp
  isVerificationFile: false
  path: tests/daily_minimum_parity_odd_cycle.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_minimum_parity_odd_cycle.cpp
layout: document
redirect_from:
- /library/tests/daily_minimum_parity_odd_cycle.cpp
- /library/tests/daily_minimum_parity_odd_cycle.cpp.html
title: tests/daily_minimum_parity_odd_cycle.cpp
---
