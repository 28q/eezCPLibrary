---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/KDistinctWalkDistances.hpp
    title: "\u76F8\u7570\u306A\u308B\u6B69\u9053\u9577\u306E\u5C0F\u3055\u3044\u65B9\
      \u304B\u3089 K \u500B (KDistinctWalkDistances)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/KDistinctWalkDistances.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/KDistinctWalkDistances.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <optional>\n#include <queue>\n#include <span>\n#include <stdexcept>\n\
    #include <vector>\n\nnamespace eez::daily {\n\nstruct DistinctWalkArc { int from,to;\
    \ std::uint64_t length; };\n\nclass KDistinctWalkDistances {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    static constexpr Id absent = std::numeric_limits<Id>::max();\n\
    \    struct Label { W distance; Id prev,edge; };\n    std::vector<std::vector<Id>>\
    \ accepted;\n    std::vector<Label> labels;\n\n    void check(int v) const {\n\
    \        if (v < 0 || static_cast<Id>(v) >= accepted.size())\n            throw\
    \ std::out_of_range(\"distinct walk distance vertex\");\n    }\npublic:\n    KDistinctWalkDistances(int\
    \ n,std::span<const DistinctWalkArc> arcs,int source,Id k) {\n        if (n <\
    \ 0) throw std::invalid_argument(\"negative distinct walk graph size\");\n   \
    \     accepted.resize(n);\n        check(source);\n        std::vector<std::vector<Id>>\
    \ graph(n);\n        for (Id e = 0; e < arcs.size(); ++e) {\n            const\
    \ auto [u,v,w] = arcs[e];\n            check(u); check(v);\n            graph[u].push_back(e);\n\
    \        }\n        if (!k) return;\n        struct Candidate { W distance; int\
    \ vertex; Id prev,edge; };\n        auto compare = [](const Candidate& a,const\
    \ Candidate& b) { return a.distance > b.distance; };\n        std::priority_queue<Candidate,std::vector<Candidate>,decltype(compare)>\
    \ todo(compare);\n        todo.push({0,source,absent,absent});\n        while\
    \ (!todo.empty()) {\n            const auto [d,u,p,edge] = todo.top(); todo.pop();\n\
    \            auto& row = accepted[u];\n            if (row.size() == k || (!row.empty()\
    \ && labels[row.back()].distance == d)) continue;\n            const Id id = labels.size();\n\
    \            row.push_back(id);\n            labels.push_back({d,p,edge});\n \
    \           for (Id e : graph[u]) {\n                const auto [_,v,w] = arcs[e];\n\
    \                if (accepted[v].size() < k && w <= std::numeric_limits<W>::max()-d)\n\
    \                    todo.push({d+w,v,id,e});\n            }\n        }\n    }\n\
    \    Id count(int v) const { check(v); return accepted[v].size(); }\n    std::optional<W>\
    \ distance(int v,Id rank) const {\n        check(v);\n        if (rank >= accepted[v].size())\
    \ return std::nullopt;\n        return labels[accepted[v][rank]].distance;\n \
    \   }\n    std::optional<std::vector<Id>> walk(int v,Id rank) const {\n      \
    \  check(v);\n        if (rank >= accepted[v].size()) return std::nullopt;\n \
    \       std::vector<Id> answer;\n        for (Id a = accepted[v][rank]; labels[a].prev\
    \ != absent; a = labels[a].prev)\n            answer.push_back(labels[a].edge);\n\
    \        std::reverse(answer.begin(),answer.end());\n        return answer;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_k_distinct_walk_distances.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nint main()\
    \ {\n    using W=std::uint64_t;\n    std::mt19937 rng(359906);\n    for(int trial=0;trial<4300;++trial)\
    \ {\n        const int n=1+rng()%8,s=rng()%n,k=rng()%7;\n        std::vector<DistinctWalkArc>\
    \ edges;\n        std::vector<std::vector<std::pair<int,int>>> g(n);\n       \
    \ for(int e=rng()%32;e;--e) {\n            int u=rng()%n,v=rng()%n,w=rng()%9;\n\
    \            edges.push_back({u,v,static_cast<W>(w)});g[u].emplace_back(v,w);\n\
    \        }\n        constexpr int limit=540;\n        std::vector<std::vector<bool>>\
    \ seen(n,std::vector<bool>(limit+1));\n        seen[s][0]=true;\n        std::vector<std::pair<int,int>>\
    \ reach{ {s,0} };\n        for(std::size_t i=0;i<reach.size();++i) {\n       \
    \     const auto [u,d]=reach[i];\n            for(auto [v,w]:g[u])if(d+w<=limit\
    \ && !seen[v][d+w]) {\n                seen[v][d+w]=true;reach.emplace_back(v,d+w);\n\
    \            }\n        }\n        const KDistinctWalkDistances got(n,edges,s,k);\n\
    \        for(int v=0;v<n;++v) {\n            int rank=0;\n            for(int\
    \ d=0;d<=limit && rank<k;++d) if(seen[v][d]) {\n                assert(got.distance(v,rank)==static_cast<W>(d));\n\
    \                const auto path=got.walk(v,rank);\n                assert(path);\n\
    \                int u=s; W sum=0;\n                for(auto e:*path) {\n    \
    \                assert(e<edges.size() && edges[e].from==u);\n               \
    \     u=edges[e].to;sum+=edges[e].length;\n                }\n               \
    \ assert(u==v && sum==static_cast<W>(d));\n                ++rank;\n         \
    \   }\n            assert(static_cast<int>(got.count(v))==rank && !got.walk(v,rank)\
    \ && !got.distance(v,rank));\n        }\n    }\n    const W max=std::numeric_limits<W>::max();\n\
    \    const std::vector<DistinctWalkArc> wide{ {0,0,0},{0,1,max-1},{0,1,max},{1,1,1},{1,2,2}\
    \ };\n    const KDistinctWalkDistances all(3,wide,0,20);\n    assert(all.count(0)==1\
    \ && all.count(1)==2 && all.count(2)==0 && all.distance(1,1)==max);\n    constexpr\
    \ int n=115000;\n    std::vector<DistinctWalkArc> line;\n    for(int v=1;v<n;++v)\
    \ {\n        line.push_back({v-1,v,0});line.push_back({v-1,v,0});\n    }\n   \
    \ line.push_back({n-1,0,4});\n    const KDistinctWalkDistances cycle(n,line,0,4);\n\
    \    assert(cycle.distance(n-1,3)==12 && cycle.walk(n-1,3)->size()==4*n-1);\n\
    }\n"
  code: "#include \"../daily/graph/KDistinctWalkDistances.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    using W=std::uint64_t;\n\
    \    std::mt19937 rng(359906);\n    for(int trial=0;trial<4300;++trial) {\n  \
    \      const int n=1+rng()%8,s=rng()%n,k=rng()%7;\n        std::vector<DistinctWalkArc>\
    \ edges;\n        std::vector<std::vector<std::pair<int,int>>> g(n);\n       \
    \ for(int e=rng()%32;e;--e) {\n            int u=rng()%n,v=rng()%n,w=rng()%9;\n\
    \            edges.push_back({u,v,static_cast<W>(w)});g[u].emplace_back(v,w);\n\
    \        }\n        constexpr int limit=540;\n        std::vector<std::vector<bool>>\
    \ seen(n,std::vector<bool>(limit+1));\n        seen[s][0]=true;\n        std::vector<std::pair<int,int>>\
    \ reach{ {s,0} };\n        for(std::size_t i=0;i<reach.size();++i) {\n       \
    \     const auto [u,d]=reach[i];\n            for(auto [v,w]:g[u])if(d+w<=limit\
    \ && !seen[v][d+w]) {\n                seen[v][d+w]=true;reach.emplace_back(v,d+w);\n\
    \            }\n        }\n        const KDistinctWalkDistances got(n,edges,s,k);\n\
    \        for(int v=0;v<n;++v) {\n            int rank=0;\n            for(int\
    \ d=0;d<=limit && rank<k;++d) if(seen[v][d]) {\n                assert(got.distance(v,rank)==static_cast<W>(d));\n\
    \                const auto path=got.walk(v,rank);\n                assert(path);\n\
    \                int u=s; W sum=0;\n                for(auto e:*path) {\n    \
    \                assert(e<edges.size() && edges[e].from==u);\n               \
    \     u=edges[e].to;sum+=edges[e].length;\n                }\n               \
    \ assert(u==v && sum==static_cast<W>(d));\n                ++rank;\n         \
    \   }\n            assert(static_cast<int>(got.count(v))==rank && !got.walk(v,rank)\
    \ && !got.distance(v,rank));\n        }\n    }\n    const W max=std::numeric_limits<W>::max();\n\
    \    const std::vector<DistinctWalkArc> wide{ {0,0,0},{0,1,max-1},{0,1,max},{1,1,1},{1,2,2}\
    \ };\n    const KDistinctWalkDistances all(3,wide,0,20);\n    assert(all.count(0)==1\
    \ && all.count(1)==2 && all.count(2)==0 && all.distance(1,1)==max);\n    constexpr\
    \ int n=115000;\n    std::vector<DistinctWalkArc> line;\n    for(int v=1;v<n;++v)\
    \ {\n        line.push_back({v-1,v,0});line.push_back({v-1,v,0});\n    }\n   \
    \ line.push_back({n-1,0,4});\n    const KDistinctWalkDistances cycle(n,line,0,4);\n\
    \    assert(cycle.distance(n-1,3)==12 && cycle.walk(n-1,3)->size()==4*n-1);\n\
    }\n"
  dependsOn:
  - daily/graph/KDistinctWalkDistances.hpp
  isVerificationFile: false
  path: tests/daily_k_distinct_walk_distances.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_k_distinct_walk_distances.cpp
layout: document
redirect_from:
- /library/tests/daily_k_distinct_walk_distances.cpp
- /library/tests/daily_k_distinct_walk_distances.cpp.html
title: tests/daily_k_distinct_walk_distances.cpp
---
