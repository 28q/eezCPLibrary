---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/UndirectedShortestCycles.hpp
    title: "\u6307\u5B9A\u9802\u70B9\u3092\u901A\u308B\u7121\u5411\u6700\u77ED\u9589\
      \u8DEF (UndirectedShortestCycles)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/UndirectedShortestCycles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/UndirectedShortestCycles.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <tuple>\n#include <utility>\n#include <vector>\n\nnamespace\
    \ eez::daily {\n\nstruct UndirectedCycleEdge { int u,v; std::uint64_t weight;\
    \ };\nstruct MinimumUndirectedCycle {\n    std::uint64_t weight;\n    std::vector<int>\
    \ vertices; // Starts and ends at the requested vertex.\n    std::vector<std::size_t>\
    \ edge_ids;\n};\n\nclass UndirectedShortestCycles {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    using Label = std::tuple<W,Id,Id>; // distance,\
    \ edge count, first incident edge ID\n    std::vector<UndirectedCycleEdge> edges;\n\
    \    std::vector<std::vector<Id>> graph;\n\n    static std::size_t checked(int\
    \ n) {\n        if (n < 0) throw std::invalid_argument(\"negative undirected shortest\
    \ cycle graph size\");\n        return n;\n    }\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<Id>(v) >= graph.size()) throw std::out_of_range(\"\
    cycle vertex\");\n    }\n    int other(Id e,int v) const {\n        const auto\
    \ a = edges[e];\n        return v == a.u ? a.v : a.u;\n    }\n\npublic:\n    UndirectedShortestCycles(int\
    \ n,std::span<const UndirectedCycleEdge> input)\n        : edges(input.begin(),input.end()),graph(checked(n))\
    \ {\n        for (Id e = 0; e < edges.size(); ++e) {\n            const auto [u,v,w]\
    \ = edges[e];\n            check(u); check(v);\n            graph[u].push_back(e);\n\
    \            if (u != v) graph[v].push_back(e);\n        }\n    }\n\n    std::optional<MinimumUndirectedCycle>\
    \ through(int source) const {\n        check(source);\n        constexpr W max\
    \ = std::numeric_limits<W>::max();\n        using Item = std::tuple<Label,int,Id>;\n\
    \        std::priority_queue<Item,std::vector<Item>,std::greater<Item>> q;\n \
    \       std::vector<std::optional<Label>> dist(graph.size());\n        std::vector<Id>\
    \ pred(graph.size());\n        std::optional<std::pair<W,Id>> best;\n        int\
    \ a = source,b = source;\n        Id middle = 0;\n        auto consider = [&](W\
    \ cost,Id length,int u,int v,Id e) {\n            const auto m = std::pair{cost,length};\n\
    \            if (!best || m < *best) { best = m; a = u; b = v; middle = e; }\n\
    \        };\n        for (Id e : graph[source]) {\n            const int v = other(e,source);\n\
    \            if (v == source) consider(edges[e].weight,1,source,source,e);\n \
    \           else q.emplace(Label{edges[e].weight,1,e},v,e);\n        }\n     \
    \   // Think of every incident edge as ending in a distinct virtual leaf\n   \
    \     // at the removed source. Only the best-colored label is propagated.\n \
    \       while (!q.empty()) {\n            const auto [label,u,edge] = q.top();\
    \ q.pop();\n            if (dist[u]) continue;\n            dist[u] = label; pred[u]\
    \ = edge;\n            const auto [d,h,color] = label;\n            for (Id e\
    \ : graph[u]) {\n                const int v = other(e,u);\n                const\
    \ W w = edges[e].weight;\n                if (v != source && !dist[v] && w <=\
    \ max-d)\n                    q.emplace(Label{d+w,h+1,color},v,e);\n         \
    \   }\n        }\n        for (Id e = 0; e < edges.size(); ++e) {\n          \
    \  const auto [u,v,w] = edges[e];\n            if (u == source || v == source)\
    \ {\n                const int x = other(e,source);\n                if (!dist[x])\
    \ continue;\n                const auto [d,h,c] = *dist[x];\n                if\
    \ (c != e && w <= max-d) consider(d+w,h+1,x,source,e);\n            } else if\
    \ (dist[u] && dist[v]) {\n                const auto [du,hu,cu] = *dist[u];\n\
    \                const auto [dv,hv,cv] = *dist[v];\n                if (cu !=\
    \ cv && w <= max-du && dv <= max-du-w)\n                    consider(du+w+dv,hu+1+hv,u,v,e);\n\
    \            }\n        }\n        if (!best) return std::nullopt;\n        MinimumUndirectedCycle\
    \ result{best->first,{source},{}};\n        // Different colors have disjoint\
    \ predecessor paths, so the\n        // concatenation through their boundary edge\
    \ is a simple cycle.\n        while (a != source) {\n            const Id e =\
    \ pred[a];\n            result.edge_ids.push_back(e); a = other(e,a);\n      \
    \  }\n        std::reverse(result.edge_ids.begin(),result.edge_ids.end());\n \
    \       result.edge_ids.push_back(middle);\n        while (b != source) {\n  \
    \          const Id e = pred[b];\n            result.edge_ids.push_back(e); b\
    \ = other(e,b);\n        }\n        for (Id e : result.edge_ids) result.vertices.push_back(other(e,result.vertices.back()));\n\
    \        return result;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_undirected_shortest_cycles.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nint main()\
    \ {\n    using W=std::uint64_t;\n    using Pair=std::pair<W,int>;\n    const auto\
    \ max=std::numeric_limits<W>::max();\n    std::mt19937 rng(850144);\n    for(int\
    \ trial=0;trial<5400;++trial) {\n        const int n=1+rng()%8;\n        std::vector<UndirectedCycleEdge>\
    \ edges;\n        std::vector<std::vector<std::pair<int,int>>> g(n);\n       \
    \ for(int m=rng()%20;m;--m) {\n            int u=rng()%n,v=rng()%n;W w=rng()%17;\n\
    \            if(trial%41==0)w=max-w;\n            int e=edges.size();\n      \
    \      edges.push_back({u,v,w});g[u].emplace_back(v,e);g[v].emplace_back(u,e);\n\
    \        }\n        UndirectedShortestCycles x(n,edges);\n        for(int s=0;s<n;++s)\
    \ {\n            std::optional<Pair> exact;\n            auto dfs=[&](auto&& self,int\
    \ u,unsigned seen,int prev,W w,int h)->void {\n                for(auto [v,e]:g[u])if(e!=prev&&edges[e].weight<=max-w)\
    \ {\n                    const Pair cost{w+edges[e].weight,h+1};\n           \
    \         if(exact && cost>=*exact)continue;\n                    if(v==s)exact=cost;\n\
    \                    else if(!(seen>>v&1))self(self,v,seen|(1u<<v),e,cost.first,cost.second);\n\
    \                }\n            };\n            dfs(dfs,s,1u<<s,-1,0,0);\n   \
    \         const auto got=x.through(s);\n            assert(bool(got)==bool(exact));\n\
    \            if(!got)continue;\n            assert((Pair{got->weight,static_cast<int>(got->edge_ids.size())}==*exact));\n\
    \            assert(got->vertices.front()==s&&got->vertices.back()==s&&got->vertices.size()==got->edge_ids.size()+1);\n\
    \            unsigned vertices=0,used=0;\n            W sum=0;\n            for(std::size_t\
    \ i=0;i<got->edge_ids.size();++i) {\n                const auto e=got->edge_ids[i];\
    \ const int a=got->vertices[i],b=got->vertices[i+1];\n                assert(e<edges.size()&&!(used>>e&1)&&!(vertices>>a&1));\n\
    \                used|=1u<<e;vertices|=1u<<a;\n                const auto [u,v,w]=edges[e];\n\
    \                assert((a==u&&b==v)||(a==v&&b==u));\n                assert(w<=max-sum);sum+=w;\n\
    \            }\n            assert(sum==got->weight);\n        }\n    }\n    constexpr\
    \ int n=150000;\n    std::vector<UndirectedCycleEdge> star;\n    for(int v=1;v<n;++v)star.push_back({0,v,1});\n\
    \    assert(!UndirectedShortestCycles(n,star).through(0));\n    star.push_back({n-2,n-1,8});\n\
    \    const auto a=UndirectedShortestCycles(n,star).through(0);\n    assert(a&&a->weight==10&&a->edge_ids.size()==3);\n\
    \    const std::vector<UndirectedCycleEdge> wide{ {0,1,max},{0,1,0},{1,2,1},{2,0,1}\
    \ };\n    const auto b=UndirectedShortestCycles(3,wide).through(0);\n    assert(b&&b->weight==2&&b->edge_ids.size()==3);\n\
    }\n"
  code: "#include \"../daily/graph/UndirectedShortestCycles.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    using W=std::uint64_t;\n\
    \    using Pair=std::pair<W,int>;\n    const auto max=std::numeric_limits<W>::max();\n\
    \    std::mt19937 rng(850144);\n    for(int trial=0;trial<5400;++trial) {\n  \
    \      const int n=1+rng()%8;\n        std::vector<UndirectedCycleEdge> edges;\n\
    \        std::vector<std::vector<std::pair<int,int>>> g(n);\n        for(int m=rng()%20;m;--m)\
    \ {\n            int u=rng()%n,v=rng()%n;W w=rng()%17;\n            if(trial%41==0)w=max-w;\n\
    \            int e=edges.size();\n            edges.push_back({u,v,w});g[u].emplace_back(v,e);g[v].emplace_back(u,e);\n\
    \        }\n        UndirectedShortestCycles x(n,edges);\n        for(int s=0;s<n;++s)\
    \ {\n            std::optional<Pair> exact;\n            auto dfs=[&](auto&& self,int\
    \ u,unsigned seen,int prev,W w,int h)->void {\n                for(auto [v,e]:g[u])if(e!=prev&&edges[e].weight<=max-w)\
    \ {\n                    const Pair cost{w+edges[e].weight,h+1};\n           \
    \         if(exact && cost>=*exact)continue;\n                    if(v==s)exact=cost;\n\
    \                    else if(!(seen>>v&1))self(self,v,seen|(1u<<v),e,cost.first,cost.second);\n\
    \                }\n            };\n            dfs(dfs,s,1u<<s,-1,0,0);\n   \
    \         const auto got=x.through(s);\n            assert(bool(got)==bool(exact));\n\
    \            if(!got)continue;\n            assert((Pair{got->weight,static_cast<int>(got->edge_ids.size())}==*exact));\n\
    \            assert(got->vertices.front()==s&&got->vertices.back()==s&&got->vertices.size()==got->edge_ids.size()+1);\n\
    \            unsigned vertices=0,used=0;\n            W sum=0;\n            for(std::size_t\
    \ i=0;i<got->edge_ids.size();++i) {\n                const auto e=got->edge_ids[i];\
    \ const int a=got->vertices[i],b=got->vertices[i+1];\n                assert(e<edges.size()&&!(used>>e&1)&&!(vertices>>a&1));\n\
    \                used|=1u<<e;vertices|=1u<<a;\n                const auto [u,v,w]=edges[e];\n\
    \                assert((a==u&&b==v)||(a==v&&b==u));\n                assert(w<=max-sum);sum+=w;\n\
    \            }\n            assert(sum==got->weight);\n        }\n    }\n    constexpr\
    \ int n=150000;\n    std::vector<UndirectedCycleEdge> star;\n    for(int v=1;v<n;++v)star.push_back({0,v,1});\n\
    \    assert(!UndirectedShortestCycles(n,star).through(0));\n    star.push_back({n-2,n-1,8});\n\
    \    const auto a=UndirectedShortestCycles(n,star).through(0);\n    assert(a&&a->weight==10&&a->edge_ids.size()==3);\n\
    \    const std::vector<UndirectedCycleEdge> wide{ {0,1,max},{0,1,0},{1,2,1},{2,0,1}\
    \ };\n    const auto b=UndirectedShortestCycles(3,wide).through(0);\n    assert(b&&b->weight==2&&b->edge_ids.size()==3);\n\
    }\n"
  dependsOn:
  - daily/graph/UndirectedShortestCycles.hpp
  isVerificationFile: false
  path: tests/daily_undirected_shortest_cycles.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_undirected_shortest_cycles.cpp
layout: document
redirect_from:
- /library/tests/daily_undirected_shortest_cycles.cpp
- /library/tests/daily_undirected_shortest_cycles.cpp.html
title: tests/daily_undirected_shortest_cycles.cpp
---
