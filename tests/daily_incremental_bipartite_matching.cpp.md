---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/IncrementalBipartiteMatching.hpp
    title: "\u8FBA\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B\u4E8C\u90E8\u6700\u5927\
      \u30DE\u30C3\u30C1\u30F3\u30B0 (IncrementalBipartiteMatching)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/IncrementalBipartiteMatching.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalBipartiteMatching.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\nstruct IncrementalMatchingInsertion\
    \ { std::size_t edge_id; bool grew; };\nstruct IncrementalBipartiteCover { std::vector<int>\
    \ left,right; };\n\nclass IncrementalBipartiteMatching {\n    using Id = std::size_t;\n\
    \    static constexpr Id absent = std::numeric_limits<Id>::max();\n    std::vector<std::pair<int,int>>\
    \ edges;\n    std::vector<std::vector<Id>> adjacency;\n    std::vector<int> mate_l,mate_r,frontier,roots;\n\
    \    std::vector<Id> matched,pred,seen_l,seen_r,root_slot;\n    Id epoch = 1;\n\
    \    int cardinality = 0;\n\n    static std::size_t checked(int size) {\n    \
    \    if (size < 0) throw std::invalid_argument(\"negative bipartite matching side\
    \ size\");\n        return size;\n    }\n    void check_left(int v) const {\n\
    \        if (v < 0 || static_cast<Id>(v) >= mate_l.size())\n            throw\
    \ std::out_of_range(\"incremental matching left vertex\");\n    }\n    void check_right(int\
    \ v) const {\n        if (v < 0 || static_cast<Id>(v) >= mate_r.size())\n    \
    \        throw std::out_of_range(\"incremental matching right vertex\");\n   \
    \ }\n    bool reachable(int u) const { return mate_l[u] < 0 || seen_l[u] == epoch;\
    \ }\n    void remove_root(int u) {\n        const Id slot = root_slot[u];\n  \
    \      roots[slot] = roots.back();\n        root_slot[roots[slot]] = slot;\n \
    \       roots.pop_back(); root_slot[u] = absent;\n    }\n    int visit_right(Id\
    \ id,int v) {\n        if (seen_r[v] == epoch) return -1;\n        seen_r[v] =\
    \ epoch; pred[v] = id;\n        const int u = mate_r[v];\n        if (u < 0) return\
    \ v;\n        if (!reachable(u)) { seen_l[u] = epoch; frontier.push_back(u); }\n\
    \        return -1;\n    }\n    int explore() {\n        for (Id i = 0; i < frontier.size();\
    \ ++i) {\n            const int u = frontier[i];\n            for (Id e : adjacency[u])\
    \ if (e != matched[u]) {\n                const int v = visit_right(e,edges[e].second);\n\
    \                if (v >= 0) return v;\n            }\n        }\n        return\
    \ -1;\n    }\n    void rebuild() {\n        ++epoch;\n        frontier = roots;\
    \ // Skip free left vertices that have no edges.\n        if (explore() >= 0)\
    \ throw std::logic_error(\"nonmaximum incremental matching\");\n        frontier.clear();\n\
    \    }\n    void augment(int v) {\n        while (v >= 0) {\n            const\
    \ Id e = pred[v];\n            const int u = edges[e].first, next = mate_l[u];\n\
    \            if (next < 0) remove_root(u);\n            mate_l[u] = v; mate_r[v]\
    \ = u; matched[u] = e;\n            v = next;\n        }\n        ++cardinality;\n\
    \        rebuild();\n    }\n\npublic:\n    IncrementalBipartiteMatching(int left,int\
    \ right)\n        : adjacency(checked(left)),mate_l(left,-1),mate_r(checked(right),-1),\n\
    \          matched(left,absent),pred(right,absent),seen_l(left),seen_r(right),root_slot(left,absent)\
    \ {}\n\n    int size() const { return cardinality; }\n    int mate_left(int u)\
    \ const { check_left(u); return mate_l[u]; }\n    int mate_right(int v) const\
    \ { check_right(v); return mate_r[v]; }\n    std::optional<Id> matched_edge(int\
    \ u) const {\n        check_left(u);\n        return matched[u] == absent ? std::nullopt\
    \ : std::optional{matched[u]};\n    }\n    IncrementalMatchingInsertion insert(int\
    \ u,int v) {\n        check_left(u); check_right(v);\n        const Id id = edges.size();\n\
    \        if (adjacency[u].empty() && mate_l[u] < 0) {\n            root_slot[u]\
    \ = roots.size(); roots.push_back(u);\n        }\n        edges.emplace_back(u,v);\
    \ adjacency[u].push_back(id);\n        if (!reachable(u) || seen_r[v] == epoch)\
    \ return {id,false};\n        int end = visit_right(id,v);\n        if (end <\
    \ 0) end = explore();\n        frontier.clear();\n        if (end >= 0) { augment(end);\
    \ return {id,true}; }\n        return {id,false};\n    }\n    IncrementalBipartiteCover\
    \ minimum_vertex_cover() const {\n        IncrementalBipartiteCover answer;\n\
    \        for (Id u = 0; u < mate_l.size(); ++u)\n            if (!reachable(static_cast<int>(u)))\
    \ answer.left.push_back(static_cast<int>(u));\n        for (Id v = 0; v < mate_r.size();\
    \ ++v)\n            if (seen_r[v] == epoch) answer.right.push_back(static_cast<int>(v));\n\
    \        return answer;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_incremental_bipartite_matching.cpp\"\
    \n#include <cassert>\n#include <bit>\n#include <random>\n\nusing namespace eez::daily;\n\
    int main() {\n    std::mt19937 rng(170348);\n    for(int trial=0;trial<5200;++trial)\
    \ {\n        const int L=1+rng()%10,R=1+rng()%9;\n        IncrementalBipartiteMatching\
    \ a(L,R);\n        std::vector<unsigned> g(L);\n        std::vector<std::pair<int,int>>\
    \ edges;\n        int preceding=0;\n        for(int t=0;t<53;++t) {\n        \
    \    int u=rng()%L,v=rng()%R;\n            g[u]|=1u<<v;\n            const auto\
    \ answer=a.insert(u,v);\n            assert(answer.edge_id==edges.size());\n \
    \           edges.emplace_back(u,v);\n            std::vector<bool> dp(1<<R);dp[0]=true;\n\
    \            for(int l=0;l<L;++l) {\n                auto next=dp;\n         \
    \       for(unsigned mask=0;mask<dp.size();++mask)if(dp[mask])\n             \
    \       for(unsigned opts=g[l]&~mask;opts;opts&=opts-1)next[mask|(opts&(~opts+1))]=true;\n\
    \                dp=std::move(next);\n            }\n            int exact=0;\n\
    \            for(unsigned mask=0;mask<dp.size();++mask)if(dp[mask]&&std::popcount(mask)>exact)\n\
    \                exact=std::popcount(mask);\n            assert(a.size()==exact\
    \ && answer.grew==(exact>preceding));\n            preceding=exact;\n        \
    \    int matching=0;\n            for(int l=0;l<L;++l) {\n                const\
    \ int r=a.mate_left(l);\n                const auto id=a.matched_edge(l);\n  \
    \              assert(bool(id)==(r>=0));\n                if(r>=0) {\n       \
    \             ++matching;assert(a.mate_right(r)==l && *id<edges.size());\n   \
    \                 assert((edges[*id]==std::pair{l,r}));\n                }\n \
    \           }\n            assert(matching==exact);\n            const auto cover=a.minimum_vertex_cover();\n\
    \            unsigned lmask=0,rmask=0;\n            for(int l:cover.left)lmask|=1u<<l;\n\
    \            for(int r:cover.right)rmask|=1u<<r;\n            assert(static_cast<int>(cover.left.size()+cover.right.size())==exact);\n\
    \            for(auto [l,r]:edges)assert((lmask>>l&1)||(rmask>>r&1));\n      \
    \  }\n    }\n    constexpr int n=145000;\n    IncrementalBipartiteMatching long_path(n,n);\n\
    \    for(int u=1;u<n;++u)assert(long_path.insert(u,u-1).grew);\n    for(int u=1;u<n;++u)assert(!long_path.insert(u,u).grew);\n\
    \    assert(long_path.insert(0,0).grew && long_path.size()==n);\n    for(int u=0;u<n;++u)assert(long_path.mate_left(u)==u);\n\
    \    const auto cover=long_path.minimum_vertex_cover();\n    assert(cover.left.size()==n\
    \ && cover.right.empty());\n}\n"
  code: "#include \"../daily/graph/IncrementalBipartiteMatching.hpp\"\n#include <cassert>\n\
    #include <bit>\n#include <random>\n\nusing namespace eez::daily;\nint main() {\n\
    \    std::mt19937 rng(170348);\n    for(int trial=0;trial<5200;++trial) {\n  \
    \      const int L=1+rng()%10,R=1+rng()%9;\n        IncrementalBipartiteMatching\
    \ a(L,R);\n        std::vector<unsigned> g(L);\n        std::vector<std::pair<int,int>>\
    \ edges;\n        int preceding=0;\n        for(int t=0;t<53;++t) {\n        \
    \    int u=rng()%L,v=rng()%R;\n            g[u]|=1u<<v;\n            const auto\
    \ answer=a.insert(u,v);\n            assert(answer.edge_id==edges.size());\n \
    \           edges.emplace_back(u,v);\n            std::vector<bool> dp(1<<R);dp[0]=true;\n\
    \            for(int l=0;l<L;++l) {\n                auto next=dp;\n         \
    \       for(unsigned mask=0;mask<dp.size();++mask)if(dp[mask])\n             \
    \       for(unsigned opts=g[l]&~mask;opts;opts&=opts-1)next[mask|(opts&(~opts+1))]=true;\n\
    \                dp=std::move(next);\n            }\n            int exact=0;\n\
    \            for(unsigned mask=0;mask<dp.size();++mask)if(dp[mask]&&std::popcount(mask)>exact)\n\
    \                exact=std::popcount(mask);\n            assert(a.size()==exact\
    \ && answer.grew==(exact>preceding));\n            preceding=exact;\n        \
    \    int matching=0;\n            for(int l=0;l<L;++l) {\n                const\
    \ int r=a.mate_left(l);\n                const auto id=a.matched_edge(l);\n  \
    \              assert(bool(id)==(r>=0));\n                if(r>=0) {\n       \
    \             ++matching;assert(a.mate_right(r)==l && *id<edges.size());\n   \
    \                 assert((edges[*id]==std::pair{l,r}));\n                }\n \
    \           }\n            assert(matching==exact);\n            const auto cover=a.minimum_vertex_cover();\n\
    \            unsigned lmask=0,rmask=0;\n            for(int l:cover.left)lmask|=1u<<l;\n\
    \            for(int r:cover.right)rmask|=1u<<r;\n            assert(static_cast<int>(cover.left.size()+cover.right.size())==exact);\n\
    \            for(auto [l,r]:edges)assert((lmask>>l&1)||(rmask>>r&1));\n      \
    \  }\n    }\n    constexpr int n=145000;\n    IncrementalBipartiteMatching long_path(n,n);\n\
    \    for(int u=1;u<n;++u)assert(long_path.insert(u,u-1).grew);\n    for(int u=1;u<n;++u)assert(!long_path.insert(u,u).grew);\n\
    \    assert(long_path.insert(0,0).grew && long_path.size()==n);\n    for(int u=0;u<n;++u)assert(long_path.mate_left(u)==u);\n\
    \    const auto cover=long_path.minimum_vertex_cover();\n    assert(cover.left.size()==n\
    \ && cover.right.empty());\n}\n"
  dependsOn:
  - daily/graph/IncrementalBipartiteMatching.hpp
  isVerificationFile: false
  path: tests/daily_incremental_bipartite_matching.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_incremental_bipartite_matching.cpp
layout: document
redirect_from:
- /library/tests/daily_incremental_bipartite_matching.cpp
- /library/tests/daily_incremental_bipartite_matching.cpp.html
title: tests/daily_incremental_bipartite_matching.cpp
---
