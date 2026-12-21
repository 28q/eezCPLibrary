---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/IncrementalShortestPaths.hpp
    title: "\u8FBA\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B\u5168\u70B9\u5BFE\u6700\
      \u77ED\u7D4C\u8DEF (IncrementalShortestPaths)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/IncrementalShortestPaths.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalShortestPaths.hpp.html\n\
    #include <cstddef>\n#include <cstdint>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct IncrementalShortestArc { int from,to; std::uint64_t weight; };\n\
    struct IncrementalShortestMetric { std::uint64_t distance; int hops; };\nstruct\
    \ IncrementalShortestWalk {\n    IncrementalShortestMetric metric;\n    std::vector<std::size_t>\
    \ edge_ids;\n};\n\nclass IncrementalShortestPaths {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    struct Entry { W distance = 0; Id edge = 0;\
    \ int hops = -1,next = -1; };\n    static constexpr W max = std::numeric_limits<W>::max();\n\
    \    int n;\n    Id next_id = 0;\n    std::vector<Entry> d, column, row;\n\n \
    \   void check(int v) const {\n        if (v < 0 || v >= n) throw std::out_of_range(\"\
    incremental shortest path vertex\");\n    }\n    Entry& at(int u,int v) { return\
    \ d[static_cast<Id>(u)*n+v]; }\n    const Entry& at(int u,int v) const { return\
    \ d[static_cast<Id>(u)*n+v]; }\n    static bool improves(const Entry& old,W weight,int\
    \ hops) {\n        return old.hops < 0 || weight < old.distance || (weight ==\
    \ old.distance && hops < old.hops);\n    }\n\npublic:\n    IncrementalShortestPaths(int\
    \ vertices,std::span<const IncrementalShortestArc> initial = {}) : n(vertices)\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative incremental shortest\
    \ path size\");\n        if (n && static_cast<Id>(n) > d.max_size()/n)\n     \
    \       throw std::length_error(\"incremental shortest path matrix\");\n     \
    \   d.resize(static_cast<Id>(n)*n);\n        column.resize(n); row.resize(n);\n\
    \        for (int u = 0; u < n; ++u) at(u,u) = {0,0,0,u};\n        for (const\
    \ auto [u,v,w] : initial) {\n            check(u); check(v);\n            auto&\
    \ x = at(u,v);\n            if (improves(x,w,1)) x = {w,next_id,1,v};\n      \
    \      ++next_id;\n        }\n        if (!initial.empty()) for (int k = 0; k\
    \ < n; ++k) for (int u = 0; u < n; ++u) if (u != k) {\n            const auto\
    \ a = at(u,k);\n            if (a.hops < 0) continue;\n            for (int v\
    \ = 0; v < n; ++v) {\n                const auto b = at(k,v);\n              \
    \  if (b.hops < 0 || b.distance > max-a.distance || b.hops >= n-a.hops) continue;\n\
    \                const W weight = a.distance+b.distance;\n                const\
    \ int hops = a.hops+b.hops;\n                auto& target = at(u,v);\n       \
    \         if (improves(target,weight,hops)) target = {weight,a.edge,hops,a.next};\n\
    \            }\n        }\n    }\n\n    // Arc IDs are assigned in input/insert\
    \ chronology, including dominated arcs.\n    Id insert(int u,int v,W w) {\n  \
    \      check(u); check(v);\n        if (next_id == std::numeric_limits<Id>::max())\
    \ throw std::length_error(\"too many shortest path insertions\");\n        const\
    \ Id id = next_id++;\n        if (!improves(at(u,v),w,1)) return id;\n       \
    \ for (int i = 0; i < n; ++i) { column[i] = at(i,u); row[i] = at(v,i); }\n   \
    \     for (int i = 0; i < n; ++i) {\n            const auto a = column[i];\n \
    \           if (a.hops < 0 || w > max-a.distance || a.hops >= n-1) continue;\n\
    \            const W prefix = a.distance+w;\n            for (int j = 0; j < n;\
    \ ++j) {\n                const auto b = row[j];\n                if (b.hops <\
    \ 0 || b.distance > max-prefix || b.hops >= n-1-a.hops) continue;\n          \
    \      const W weight = prefix+b.distance;\n                const int hops = a.hops+1+b.hops;\n\
    \                auto& target = at(i,j);\n                if (improves(target,weight,hops))\n\
    \                    target = {weight,i == u ? id : a.edge,hops,i == u ? v : a.next};\n\
    \            }\n        }\n        return id;\n    }\n\n    std::optional<IncrementalShortestMetric>\
    \ metric(int u,int v) const {\n        check(u); check(v);\n        const auto\
    \ x = at(u,v);\n        if (x.hops < 0) return std::nullopt;\n        return IncrementalShortestMetric{x.distance,x.hops};\n\
    \    }\n    std::optional<IncrementalShortestWalk> walk(int u,int v) const {\n\
    \        const auto m = metric(u,v);\n        if (!m) return std::nullopt;\n \
    \       IncrementalShortestWalk result{*m,{}};\n        result.edge_ids.reserve(m->hops);\n\
    \        while (u != v) {\n            const auto x = at(u,v);\n            result.edge_ids.push_back(x.edge);\n\
    \            u = x.next;\n        }\n        return result;\n    }\n};\n\n} //\
    \ namespace eez::daily\n#line 2 \"tests/daily_incremental_shortest_paths.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <utility>\n\nusing namespace\
    \ eez::daily;\nusing W=std::uint64_t;\nint main() {\n    std::mt19937 rng(397631);\n\
    \    const W max=std::numeric_limits<W>::max();\n    for(int trial=0;trial<3700;++trial)\
    \ {\n        const int n=1+rng()%9;\n        std::vector<IncrementalShortestArc>\
    \ edges;\n        auto arc=[&] {\n            W w=rng()%12;\n            if (rng()%15==0)\
    \ w=max-rng()%5;\n            return IncrementalShortestArc{static_cast<int>(rng()%n),static_cast<int>(rng()%n),w};\n\
    \        };\n        for(int m=rng()%18;m;--m)edges.push_back(arc());\n      \
    \  IncrementalShortestPaths x(n,edges);\n        for(int q=0;q<29;++q) {\n   \
    \         if(q){auto [u,v,w]=arc();assert(x.insert(u,v,w)==edges.size());edges.push_back({u,v,w});}\n\
    \            const int first=q%4?static_cast<int>(rng()%n):0, end=q%4?first+1:n;\n\
    \            for(int s=first;s<end;++s) {\n                using P=std::pair<W,int>;\n\
    \                std::vector<std::optional<P>> d(n);\n                d[s]=P{0,0};\n\
    \                for(int k=0;k<n;++k) {\n                    auto next=d;\n  \
    \                  for(auto [u,v,w]:edges) if(d[u] && w<=max-d[u]->first) {\n\
    \                        P cand{d[u]->first+w,d[u]->second+1};\n             \
    \           if(!next[v]||cand<*next[v])next[v]=cand;\n                    }\n\
    \                    d=std::move(next);\n                }\n                for(int\
    \ t=0;t<n;++t) {\n                    const auto a=x.metric(s,t);\n          \
    \          const auto path=x.walk(s,t);\n                    assert(bool(a)==bool(d[t])\
    \ && bool(path)==bool(a));\n                    if(!a)continue;\n            \
    \        assert((P{a->distance,a->hops}==*d[t]) && static_cast<int>(path->edge_ids.size())==a->hops);\n\
    \                    W w=0;int v=s;unsigned visited=0;\n                    for(const\
    \ auto e:path->edge_ids) {\n                        assert(e<edges.size() && edges[e].from==v\
    \ && !(visited>>v&1));\n                        visited|=1u<<v;v=edges[e].to;\n\
    \                        assert(edges[e].weight<=max-w);w+=edges[e].weight;\n\
    \                    }\n                    assert(v==t && w==a->distance);\n\
    \                }\n            }\n        }\n    }\n    constexpr int n=601;\n\
    \    IncrementalShortestPaths line(n);\n    for(int v=1;v<n;++v)line.insert(v-1,v,10);\n\
    \    assert(line.metric(0,n-1)->distance==6000 && line.metric(0,n-1)->hops==600);\n\
    \    for(int i=0;i<600;i+=2)line.insert(i,i+2,20);\n    assert(line.metric(0,n-1)->hops==300);\n\
    \    line.insert(0,n-1,4000);\n    assert(line.walk(0,n-1)->metric.distance==4000\
    \ && line.walk(0,n-1)->edge_ids.size()==1);\n}\n"
  code: "#include \"../daily/graph/IncrementalShortestPaths.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <utility>\n\nusing namespace eez::daily;\nusing W=std::uint64_t;\n\
    int main() {\n    std::mt19937 rng(397631);\n    const W max=std::numeric_limits<W>::max();\n\
    \    for(int trial=0;trial<3700;++trial) {\n        const int n=1+rng()%9;\n \
    \       std::vector<IncrementalShortestArc> edges;\n        auto arc=[&] {\n \
    \           W w=rng()%12;\n            if (rng()%15==0) w=max-rng()%5;\n     \
    \       return IncrementalShortestArc{static_cast<int>(rng()%n),static_cast<int>(rng()%n),w};\n\
    \        };\n        for(int m=rng()%18;m;--m)edges.push_back(arc());\n      \
    \  IncrementalShortestPaths x(n,edges);\n        for(int q=0;q<29;++q) {\n   \
    \         if(q){auto [u,v,w]=arc();assert(x.insert(u,v,w)==edges.size());edges.push_back({u,v,w});}\n\
    \            const int first=q%4?static_cast<int>(rng()%n):0, end=q%4?first+1:n;\n\
    \            for(int s=first;s<end;++s) {\n                using P=std::pair<W,int>;\n\
    \                std::vector<std::optional<P>> d(n);\n                d[s]=P{0,0};\n\
    \                for(int k=0;k<n;++k) {\n                    auto next=d;\n  \
    \                  for(auto [u,v,w]:edges) if(d[u] && w<=max-d[u]->first) {\n\
    \                        P cand{d[u]->first+w,d[u]->second+1};\n             \
    \           if(!next[v]||cand<*next[v])next[v]=cand;\n                    }\n\
    \                    d=std::move(next);\n                }\n                for(int\
    \ t=0;t<n;++t) {\n                    const auto a=x.metric(s,t);\n          \
    \          const auto path=x.walk(s,t);\n                    assert(bool(a)==bool(d[t])\
    \ && bool(path)==bool(a));\n                    if(!a)continue;\n            \
    \        assert((P{a->distance,a->hops}==*d[t]) && static_cast<int>(path->edge_ids.size())==a->hops);\n\
    \                    W w=0;int v=s;unsigned visited=0;\n                    for(const\
    \ auto e:path->edge_ids) {\n                        assert(e<edges.size() && edges[e].from==v\
    \ && !(visited>>v&1));\n                        visited|=1u<<v;v=edges[e].to;\n\
    \                        assert(edges[e].weight<=max-w);w+=edges[e].weight;\n\
    \                    }\n                    assert(v==t && w==a->distance);\n\
    \                }\n            }\n        }\n    }\n    constexpr int n=601;\n\
    \    IncrementalShortestPaths line(n);\n    for(int v=1;v<n;++v)line.insert(v-1,v,10);\n\
    \    assert(line.metric(0,n-1)->distance==6000 && line.metric(0,n-1)->hops==600);\n\
    \    for(int i=0;i<600;i+=2)line.insert(i,i+2,20);\n    assert(line.metric(0,n-1)->hops==300);\n\
    \    line.insert(0,n-1,4000);\n    assert(line.walk(0,n-1)->metric.distance==4000\
    \ && line.walk(0,n-1)->edge_ids.size()==1);\n}\n"
  dependsOn:
  - daily/graph/IncrementalShortestPaths.hpp
  isVerificationFile: false
  path: tests/daily_incremental_shortest_paths.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_incremental_shortest_paths.cpp
layout: document
redirect_from:
- /library/tests/daily_incremental_shortest_paths.cpp
- /library/tests/daily_incremental_shortest_paths.cpp.html
title: tests/daily_incremental_shortest_paths.cpp
---
