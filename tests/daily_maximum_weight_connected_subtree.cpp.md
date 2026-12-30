---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/tree/MaximumWeightConnectedSubtree.hpp
    title: "\u68EE\u306E\u6700\u5927\u9023\u7D50\u90E8\u5206\u6728\uFF08\u91CD\u307F\
      \u548C\u6700\u5927\u30FB\u5FC5\u9808\u9802\u70B9\uFF0F\u8FBA\u4ED8\u304D\uFF09"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/tree/MaximumWeightConnectedSubtree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/MaximumWeightConnectedSubtree.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\nstruct ConnectedSubtreeEdge { int u,v; long long score;\
    \ };\nstruct WeightedConnectedSubtree {\n    long long score;\n    std::vector<int>\
    \ vertices;\n    std::vector<std::size_t> edge_ids;\n};\n\nclass MaximumWeightConnectedSubtree\
    \ {\n    using I = long long;\n    using U = unsigned long long;\n    using Id\
    \ = std::size_t;\n    using Link = std::pair<int,Id>;\n    std::vector<std::vector<Link>>\
    \ positive;\n    std::vector<I> vertex_best, edge_best;\n    std::vector<ConnectedSubtreeEdge>\
    \ edges;\n    int best = -1;\n\n    void check(int v) const {\n        if (v <\
    \ 0 || static_cast<Id>(v) >= vertex_best.size())\n            throw std::out_of_range(\"\
    connected subtree vertex\");\n    }\n    WeightedConnectedSubtree recover(I value,int\
    \ u,int v = -1,Id required = 0) const {\n        std::vector<std::pair<int,int>>\
    \ todo{ {u,v} };\n        WeightedConnectedSubtree ans{value,{},{}};\n       \
    \ if (v >= 0) { todo.emplace_back(v,u); ans.edge_ids.push_back(required); }\n\
    \        while (!todo.empty()) {\n            const auto [x,p] = todo.back();\
    \ todo.pop_back();\n            ans.vertices.push_back(x);\n            for (auto\
    \ [y,e] : positive[x]) if (y != p) {\n                todo.emplace_back(y,x);\n\
    \                ans.edge_ids.push_back(e);\n            }\n        }\n      \
    \  return ans;\n    }\n\npublic:\n    MaximumWeightConnectedSubtree(std::span<const\
    \ I> vertex_scores,\n                                  std::span<const ConnectedSubtreeEdge>\
    \ input)\n        : positive(vertex_scores.size()), vertex_best(vertex_scores.begin(),vertex_scores.end()),\n\
    \          edge_best(input.size()), edges(input.begin(),input.end()) {\n     \
    \   if (vertex_scores.size() > static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \            throw std::length_error(\"connected subtree too large\");\n     \
    \   const int n = static_cast<int>(vertex_scores.size());\n        constexpr U\
    \ limit = static_cast<U>(std::numeric_limits<I>::max());\n        U total = 0;\n\
    \        auto validate = [&](I w) {\n            const U magnitude = w < 0 ? U{0}-static_cast<U>(w)\
    \ : static_cast<U>(w);\n            if (magnitude > limit-total) throw std::overflow_error(\"\
    sum of absolute subtree scores\");\n            total += magnitude;\n        };\n\
    \        for (I w : vertex_scores) validate(w);\n        std::vector<std::vector<Link>>\
    \ graph(n);\n        for (Id e = 0; e < edges.size(); ++e) {\n            const\
    \ auto [u,v,w] = edges[e];\n            check(u); check(v); validate(w);\n   \
    \         graph[u].emplace_back(v,e); graph[v].emplace_back(u,e);\n        }\n\
    \        std::vector<int> parent(n,-2), order;\n        std::vector<Id> incoming(n,edges.size());\n\
    \        for (int r = 0; r < n; ++r) if (parent[r] == -2) {\n            parent[r]\
    \ = -1;\n            Id i = order.size();\n            order.push_back(r);\n \
    \           while (i < order.size()) {\n                const int u = order[i++];\n\
    \                for (auto [v,e] : graph[u]) if (e != incoming[u]) {\n       \
    \             if (parent[v] != -2) throw std::invalid_argument(\"expected a forest\"\
    );\n                    parent[v] = u; incoming[v] = e;\n                    order.push_back(v);\n\
    \                }\n            }\n        }\n        std::vector<I> down(vertex_best);\n\
    \        for (auto it = order.rbegin(); it != order.rend(); ++it) {\n        \
    \    const int u = *it, p = parent[u];\n            if (p < 0) continue;\n   \
    \         const Id e = incoming[u];\n            const I gain = edges[e].score+down[u];\n\
    \            if (gain > 0) {\n                down[p] += gain;\n             \
    \   positive[p].emplace_back(u,e);\n            }\n        }\n        for (int\
    \ u : order) {\n            const int p = parent[u];\n            vertex_best[u]\
    \ = down[u];\n            if (p >= 0) {\n                const Id e = incoming[u];\n\
    \                const I w = edges[e].score;\n                const I outside\
    \ = vertex_best[p]-std::max<I>(0,w+down[u]);\n                const I gain = w+outside;\n\
    \                edge_best[e] = down[u]+gain;\n                if (gain > 0) {\n\
    \                    vertex_best[u] += gain;\n                    positive[u].emplace_back(p,e);\n\
    \                }\n            }\n            if (best < 0 || vertex_best[u]\
    \ > vertex_best[best]) best = u;\n        }\n    }\n\n    std::optional<I> maximum()\
    \ const {\n        return best < 0 ? std::nullopt : std::optional{vertex_best[best]};\n\
    \    }\n    I through_vertex(int v) const { check(v); return vertex_best[v]; }\n\
    \    I through_edge(Id e) const { return edge_best.at(e); }\n    WeightedConnectedSubtree\
    \ recover_vertex(int v) const { return recover(through_vertex(v),v); }\n    WeightedConnectedSubtree\
    \ recover_edge(Id e) const {\n        const auto w = through_edge(e);\n      \
    \  return recover(w,edges[e].u,edges[e].v,e);\n    }\n    std::optional<WeightedConnectedSubtree>\
    \ recover_maximum() const {\n        if (best < 0) return std::nullopt;\n    \
    \    return recover_vertex(best);\n    }\n};\n\n} // namespace eez::daily\n#line\
    \ 2 \"tests/daily_maximum_weight_connected_subtree.cpp\"\n#include <cassert>\n\
    #include <bit>\n#include <random>\n\nusing namespace eez::daily;\nint main() {\n\
    \    using I=long long;\n    std::mt19937 rng(1522270);\n    assert(!MaximumWeightConnectedSubtree({},{}).maximum());\n\
    \    for (int trial=0;trial<5500;++trial) {\n        const int n=1+rng()%12;\n\
    \        std::vector<I> weights(n);\n        std::vector<ConnectedSubtreeEdge>\
    \ edges;\n        for(int v=0;v<n;++v) {\n            weights[v]=static_cast<int>(rng()%29)-14;\n\
    \            if(v && rng()%5) edges.push_back({v,static_cast<int>(rng()%v),static_cast<int>(rng()%29)-14});\n\
    \        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n        constexpr\
    \ I init=-9999;\n        I best=init;\n        std::vector<I> vertex(n,init),edge(edges.size(),init);\n\
    \        for(unsigned mask=1;mask<(1u<<n);++mask) {\n            I sum=0;\n  \
    \          unsigned used=0;\n            for(int v=0;v<n;++v) if(mask>>v&1) sum+=weights[v];\n\
    \            for(std::size_t e=0;e<edges.size();++e) {\n                const\
    \ auto [u,v,w]=edges[e];\n                if((mask>>u&1) && (mask>>v&1)) {sum+=w;used|=1u<<e;}\n\
    \            }\n            if(std::popcount(mask)!=1+std::popcount(used)) continue;\n\
    \            best=std::max(best,sum);\n            for(int v=0;v<n;++v) if(mask>>v&1)\
    \ vertex[v]=std::max(vertex[v],sum);\n            for(std::size_t e=0;e<edges.size();++e)\
    \ if(used>>e&1) edge[e]=std::max(edge[e],sum);\n        }\n        const MaximumWeightConnectedSubtree\
    \ x(weights,edges);\n        auto check=[&](const WeightedConnectedSubtree& got,I\
    \ expect,int v,std::size_t e) {\n            assert(got.score==expect);\n    \
    \        unsigned vertices=0, mask=0;\n            I cost=0;\n            for(int\
    \ u:got.vertices) {\n                assert(!(vertices>>u&1)); vertices|=1u<<u;\
    \ cost+=weights[u];\n            }\n            for(auto i:got.edge_ids) {\n \
    \               assert(i<edges.size() && !(mask>>i&1));\n                const\
    \ auto a=edges[i];\n                assert((vertices>>a.u&1) && (vertices>>a.v&1));\n\
    \                mask|=1u<<i;cost+=a.score;\n            }\n            assert(cost==expect\
    \ && std::popcount(vertices)==std::popcount(mask)+1);\n            if(v>=0) assert(vertices>>v&1);\n\
    \            if(e<edges.size()) assert(mask>>e&1);\n        };\n        assert(x.maximum()==best);\n\
    \        check(*x.recover_maximum(),best,-1,edges.size());\n        for(int v=0;v<n;++v)\
    \ {\n            assert(x.through_vertex(v)==vertex[v]);\n            check(x.recover_vertex(v),vertex[v],v,edges.size());\n\
    \        }\n        for(std::size_t e=0;e<edges.size();++e) {\n            assert(x.through_edge(e)==edge[e]);\n\
    \            check(x.recover_edge(e),edge[e],-1,e);\n        }\n    }\n    constexpr\
    \ int n=170000;\n    std::vector<I> values(n,-1);\n    std::vector<ConnectedSubtreeEdge>\
    \ edges;\n    for(int v=1;v<n;++v) edges.push_back({v-1,v,2});\n    MaximumWeightConnectedSubtree\
    \ chain(values,edges);\n    assert(chain.maximum()==n-2 && chain.recover_edge(n/2).vertices.size()==n);\n\
    \    const auto max=std::numeric_limits<I>::max();\n    assert(MaximumWeightConnectedSubtree(std::vector<I>{-max,0},std::vector<ConnectedSubtreeEdge>{\
    \ {0,1,0} })\n           .through_edge(0)==-max);\n}\n"
  code: "#include \"../daily/tree/MaximumWeightConnectedSubtree.hpp\"\n#include <cassert>\n\
    #include <bit>\n#include <random>\n\nusing namespace eez::daily;\nint main() {\n\
    \    using I=long long;\n    std::mt19937 rng(1522270);\n    assert(!MaximumWeightConnectedSubtree({},{}).maximum());\n\
    \    for (int trial=0;trial<5500;++trial) {\n        const int n=1+rng()%12;\n\
    \        std::vector<I> weights(n);\n        std::vector<ConnectedSubtreeEdge>\
    \ edges;\n        for(int v=0;v<n;++v) {\n            weights[v]=static_cast<int>(rng()%29)-14;\n\
    \            if(v && rng()%5) edges.push_back({v,static_cast<int>(rng()%v),static_cast<int>(rng()%29)-14});\n\
    \        }\n        std::shuffle(edges.begin(),edges.end(),rng);\n        constexpr\
    \ I init=-9999;\n        I best=init;\n        std::vector<I> vertex(n,init),edge(edges.size(),init);\n\
    \        for(unsigned mask=1;mask<(1u<<n);++mask) {\n            I sum=0;\n  \
    \          unsigned used=0;\n            for(int v=0;v<n;++v) if(mask>>v&1) sum+=weights[v];\n\
    \            for(std::size_t e=0;e<edges.size();++e) {\n                const\
    \ auto [u,v,w]=edges[e];\n                if((mask>>u&1) && (mask>>v&1)) {sum+=w;used|=1u<<e;}\n\
    \            }\n            if(std::popcount(mask)!=1+std::popcount(used)) continue;\n\
    \            best=std::max(best,sum);\n            for(int v=0;v<n;++v) if(mask>>v&1)\
    \ vertex[v]=std::max(vertex[v],sum);\n            for(std::size_t e=0;e<edges.size();++e)\
    \ if(used>>e&1) edge[e]=std::max(edge[e],sum);\n        }\n        const MaximumWeightConnectedSubtree\
    \ x(weights,edges);\n        auto check=[&](const WeightedConnectedSubtree& got,I\
    \ expect,int v,std::size_t e) {\n            assert(got.score==expect);\n    \
    \        unsigned vertices=0, mask=0;\n            I cost=0;\n            for(int\
    \ u:got.vertices) {\n                assert(!(vertices>>u&1)); vertices|=1u<<u;\
    \ cost+=weights[u];\n            }\n            for(auto i:got.edge_ids) {\n \
    \               assert(i<edges.size() && !(mask>>i&1));\n                const\
    \ auto a=edges[i];\n                assert((vertices>>a.u&1) && (vertices>>a.v&1));\n\
    \                mask|=1u<<i;cost+=a.score;\n            }\n            assert(cost==expect\
    \ && std::popcount(vertices)==std::popcount(mask)+1);\n            if(v>=0) assert(vertices>>v&1);\n\
    \            if(e<edges.size()) assert(mask>>e&1);\n        };\n        assert(x.maximum()==best);\n\
    \        check(*x.recover_maximum(),best,-1,edges.size());\n        for(int v=0;v<n;++v)\
    \ {\n            assert(x.through_vertex(v)==vertex[v]);\n            check(x.recover_vertex(v),vertex[v],v,edges.size());\n\
    \        }\n        for(std::size_t e=0;e<edges.size();++e) {\n            assert(x.through_edge(e)==edge[e]);\n\
    \            check(x.recover_edge(e),edge[e],-1,e);\n        }\n    }\n    constexpr\
    \ int n=170000;\n    std::vector<I> values(n,-1);\n    std::vector<ConnectedSubtreeEdge>\
    \ edges;\n    for(int v=1;v<n;++v) edges.push_back({v-1,v,2});\n    MaximumWeightConnectedSubtree\
    \ chain(values,edges);\n    assert(chain.maximum()==n-2 && chain.recover_edge(n/2).vertices.size()==n);\n\
    \    const auto max=std::numeric_limits<I>::max();\n    assert(MaximumWeightConnectedSubtree(std::vector<I>{-max,0},std::vector<ConnectedSubtreeEdge>{\
    \ {0,1,0} })\n           .through_edge(0)==-max);\n}\n"
  dependsOn:
  - daily/tree/MaximumWeightConnectedSubtree.hpp
  isVerificationFile: false
  path: tests/daily_maximum_weight_connected_subtree.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_maximum_weight_connected_subtree.cpp
layout: document
redirect_from:
- /library/tests/daily_maximum_weight_connected_subtree.cpp
- /library/tests/daily_maximum_weight_connected_subtree.cpp.html
title: tests/daily_maximum_weight_connected_subtree.cpp
---
