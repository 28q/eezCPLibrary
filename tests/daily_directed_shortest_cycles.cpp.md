---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DirectedShortestCycles.hpp
    title: "\u9802\u70B9\u3054\u3068\u306E\u6709\u5411\u6700\u77ED\u9589\u8DEF (DirectedShortestCycles)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/DirectedShortestCycles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedShortestCycles.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
    \ between distinct SCCs.\nstruct SCCIds { int count; std::vector<int> id; };\n\
    \ninline SCCIds scc_ids(const std::vector<std::vector<int>>& g) {\n    const int\
    \ n = static_cast<int>(g.size());\n    std::vector<std::vector<int>> rev(n);\n\
    \    for (int v = 0; v < n; ++v) for (int u : g[v]) rev.at(u).push_back(v);\n\
    \    std::vector<int> order, stack, id(n, -1);\n    std::vector<unsigned char>\
    \ seen(n);\n    std::vector<std::size_t> next(n);\n    for (int s = 0; s < n;\
    \ ++s) if (!seen[s]) {\n        seen[s] = 1; stack.push_back(s);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            if (next[v]\
    \ == g[v].size()) { order.push_back(v); stack.pop_back(); }\n            else\
    \ if (int u = g[v][next[v]++]; !seen[u]) {\n                seen[u] = 1; stack.push_back(u);\n\
    \            }\n        }\n    }\n    int k = 0;\n    std::reverse(order.begin(),\
    \ order.end());\n    for (int s : order) if (id[s] < 0) {\n        id[s] = k;\
    \ stack.push_back(s);\n        while (!stack.empty()) {\n            int v = stack.back();\
    \ stack.pop_back();\n            for (int u : rev[v]) if (id[u] < 0) { id[u] =\
    \ k; stack.push_back(u); }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n\
    }\n\nstruct SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/DirectedShortestCycles.hpp\"\
    \n#include <functional>\n#include <limits>\n#include <optional>\n#include <queue>\n\
    #include <span>\n#include <stdexcept>\n#line 14 \"daily/graph/DirectedShortestCycles.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct DirectedCycleArc { int from,to; long long\
    \ cost; };\nstruct MinimumDirectedCycle { long long cost; std::vector<std::size_t>\
    \ edge_ids; };\n\nclass DirectedShortestCycles {\n    using Id = std::size_t;\n\
    \    using U = unsigned long long;\n    static constexpr U large = static_cast<U>(std::numeric_limits<long\
    \ long>::max())+1;\n    static constexpr U none = std::numeric_limits<U>::max();\n\
    \    std::vector<DirectedCycleArc> arcs;\n    std::vector<std::vector<Id>> out,\
    \ in;\n    std::vector<int> part, local, size_part;\n\n    void check(int v) const\
    \ {\n        if (v < 0 || static_cast<std::size_t>(v) >= out.size())\n       \
    \     throw std::out_of_range(\"directed shortest cycle vertex\");\n    }\n  \
    \  static U add(U a,long long w) {\n        return a == none ? none : static_cast<U>(w)\
    \ >= large-a ? large : a+static_cast<U>(w);\n    }\n    std::optional<MinimumDirectedCycle>\
    \ solve(int s,bool witness) const {\n        check(s);\n        if (in[s].empty())\
    \ return std::nullopt;\n        std::vector<U> dist(size_part[part[s]],none);\n\
    \        std::vector<Id> pred(witness ? dist.size() : 0);\n        using Item\
    \ = std::pair<U,int>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n        dist[local[s]] = 0; q.emplace(0,s);\n        while (!q.empty())\
    \ {\n            auto [d,u] = q.top(); q.pop();\n            if (d != dist[local[u]])\
    \ continue;\n            for (Id id : out[u]) {\n                const auto [_,v,w]\
    \ = arcs[id];\n                const U nd = add(d,w);\n                if (nd\
    \ < dist[local[v]]) {\n                    dist[local[v]] = nd;\n            \
    \        if (witness) pred[local[v]] = id;\n                    q.emplace(nd,v);\n\
    \                }\n            }\n        }\n        U best = none;\n       \
    \ Id last = arcs.size();\n        for (Id id : in[s]) {\n            const U candidate\
    \ = add(dist[local[arcs[id].from]],arcs[id].cost);\n            if (candidate\
    \ < best) { best = candidate; last = id; }\n        }\n        if (best == none)\
    \ return std::nullopt;\n        if (best == large) throw std::overflow_error(\"\
    minimum directed cycle cost overflow\");\n        MinimumDirectedCycle result{static_cast<long\
    \ long>(best),{}};\n        if (witness) {\n            result.edge_ids.push_back(last);\n\
    \            for (int v = arcs[last].from; v != s;) {\n                const Id\
    \ id = pred[local[v]];\n                result.edge_ids.push_back(id);\n     \
    \           v = arcs[id].from;\n            }\n            std::reverse(result.edge_ids.begin(),result.edge_ids.end());\n\
    \        }\n        return result;\n    }\n\npublic:\n    DirectedShortestCycles(int\
    \ n,std::span<const DirectedCycleArc> input)\n        : arcs(input.begin(),input.end())\
    \ {\n        if (n < 0) throw std::invalid_argument(\"negative directed shortest\
    \ cycle size\");\n        std::vector<std::vector<int>> graph(n);\n        out.resize(n);\
    \ in.resize(n); local.resize(n);\n        for (const auto [u,v,w] : input) {\n\
    \            check(u); check(v);\n            if (w < 0) throw std::invalid_argument(\"\
    negative directed cycle arc cost\");\n            graph[u].push_back(v);\n   \
    \     }\n        auto scc = scc_ids(graph);\n        part = std::move(scc.id);\n\
    \        size_part.resize(scc.count);\n        for (int v = 0; v < n; ++v) local[v]\
    \ = size_part[part[v]]++;\n        for (Id i = 0; i < arcs.size(); ++i) {\n  \
    \          const auto [u,v,w] = arcs[i];\n            if (part[u] == part[v])\
    \ { out[u].push_back(i); in[v].push_back(i); }\n        }\n    }\n    std::optional<MinimumDirectedCycle>\
    \ through(int v) const { return solve(v,true); }\n    std::vector<std::optional<long\
    \ long>> costs() const {\n        std::vector<std::optional<long long>> answer(out.size());\n\
    \        for (std::size_t v = 0; v < out.size(); ++v)\n            if (auto x\
    \ = solve(static_cast<int>(v),false)) answer[v] = x->cost;\n        return answer;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_directed_shortest_cycles.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <sstream>\n\nusing namespace\
    \ eez::daily;\nstatic void sample(const char* text,const std::vector<long long>&\
    \ expected) {\n    std::istringstream in(text);\n    int n,m;\n    in>>n>>m;\n\
    \    std::vector<DirectedCycleArc> edges;\n    while(m--) {\n        int u,v,w;\
    \ in>>u>>v>>w;\n        edges.push_back({u-1,v-1,w});\n    }\n    std::vector<long\
    \ long> answer;\n    for(auto x: DirectedShortestCycles(n,edges).costs()) answer.push_back(x.value_or(-1));\n\
    \    assert(answer==expected);\n}\nint main() {\n    std::mt19937 rng(591697);\n\
    \    for (int trial=0;trial<4500;++trial) {\n        const int n=1+rng()%8;\n\
    \        std::vector<DirectedCycleArc> edges;\n        std::vector<std::vector<std::pair<int,long\
    \ long>>> g(n);\n        for (int m=rng()%33;m;--m) {\n            const int u=rng()%n,v=rng()%n;\n\
    \            const long long w=rng()%40;\n            edges.push_back({u,v,w});\
    \ g[u].emplace_back(v,w);\n        }\n        const DirectedShortestCycles x(n,edges);\n\
    \        const auto all=x.costs();\n        for (int s=0;s<n;++s) {\n        \
    \    long long best=9999;\n            auto dfs=[&](auto&& self,int u,unsigned\
    \ mask,long long cost)->void {\n                for (auto [v,w]:g[u]) if (cost+w<best)\
    \ {\n                    if(v==s) best=cost+w;\n                    else if (!(mask>>v&1))\
    \ self(self,v,mask|(1u<<v),cost+w);\n                }\n            };\n     \
    \       dfs(dfs,s,1u<<s,0);\n            const auto got=x.through(s);\n      \
    \      assert(bool(got)==(best<9999) && bool(all[s])==bool(got));\n          \
    \  if (!got) continue;\n            assert(got->cost==best && *all[s]==best &&\
    \ !got->edge_ids.empty());\n            int u=s; unsigned mask=0;\n          \
    \  long long w=0;\n            for (auto e:got->edge_ids) {\n                assert(e<edges.size()\
    \ && edges[e].from==u && !(mask>>u&1));\n                mask|=1u<<u; u=edges[e].to;\
    \ w+=edges[e].cost;\n            }\n            assert(u==s && w==best);\n   \
    \     }\n    }\n    sample(\"4 4 1 2 5 2 3 10 3 1 15 4 3 20\",{30,30,30,-1});\n\
    \    sample(\"4 6 1 2 5 1 3 10 2 4 5 3 4 10 4 1 10 1 1 10\",{10,20,30,20});\n\
    \    sample(\"4 7 1 2 10 2 3 30 1 4 15 3 4 25 3 4 20 4 3 20 4 3 30\",{-1,-1,40,40});\n\
    \    constexpr int n=150000;\n    std::vector<DirectedCycleArc> chain;\n    for\
    \ (int i=1;i<n;++i) chain.push_back({i-1,i,1});\n    for (auto z:DirectedShortestCycles(n,chain).costs())\
    \ assert(!z);\n    chain.push_back({n-1,0,1});\n    assert(DirectedShortestCycles(n,chain).through(n/2)->edge_ids.size()==n);\n\
    \    const long long max=std::numeric_limits<long long>::max();\n    assert(DirectedShortestCycles(1,std::vector<DirectedCycleArc>{\
    \ {0,0,max} }).through(0)->cost==max);\n    try {\n        (void)DirectedShortestCycles(2,std::vector<DirectedCycleArc>{\
    \ {0,1,max},{1,0,1} }).through(0);\n        assert(false);\n    } catch(const\
    \ std::overflow_error&) {}\n}\n"
  code: "#include \"../daily/graph/DirectedShortestCycles.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <sstream>\n\nusing namespace eez::daily;\nstatic void\
    \ sample(const char* text,const std::vector<long long>& expected) {\n    std::istringstream\
    \ in(text);\n    int n,m;\n    in>>n>>m;\n    std::vector<DirectedCycleArc> edges;\n\
    \    while(m--) {\n        int u,v,w; in>>u>>v>>w;\n        edges.push_back({u-1,v-1,w});\n\
    \    }\n    std::vector<long long> answer;\n    for(auto x: DirectedShortestCycles(n,edges).costs())\
    \ answer.push_back(x.value_or(-1));\n    assert(answer==expected);\n}\nint main()\
    \ {\n    std::mt19937 rng(591697);\n    for (int trial=0;trial<4500;++trial) {\n\
    \        const int n=1+rng()%8;\n        std::vector<DirectedCycleArc> edges;\n\
    \        std::vector<std::vector<std::pair<int,long long>>> g(n);\n        for\
    \ (int m=rng()%33;m;--m) {\n            const int u=rng()%n,v=rng()%n;\n     \
    \       const long long w=rng()%40;\n            edges.push_back({u,v,w}); g[u].emplace_back(v,w);\n\
    \        }\n        const DirectedShortestCycles x(n,edges);\n        const auto\
    \ all=x.costs();\n        for (int s=0;s<n;++s) {\n            long long best=9999;\n\
    \            auto dfs=[&](auto&& self,int u,unsigned mask,long long cost)->void\
    \ {\n                for (auto [v,w]:g[u]) if (cost+w<best) {\n              \
    \      if(v==s) best=cost+w;\n                    else if (!(mask>>v&1)) self(self,v,mask|(1u<<v),cost+w);\n\
    \                }\n            };\n            dfs(dfs,s,1u<<s,0);\n        \
    \    const auto got=x.through(s);\n            assert(bool(got)==(best<9999) &&\
    \ bool(all[s])==bool(got));\n            if (!got) continue;\n            assert(got->cost==best\
    \ && *all[s]==best && !got->edge_ids.empty());\n            int u=s; unsigned\
    \ mask=0;\n            long long w=0;\n            for (auto e:got->edge_ids)\
    \ {\n                assert(e<edges.size() && edges[e].from==u && !(mask>>u&1));\n\
    \                mask|=1u<<u; u=edges[e].to; w+=edges[e].cost;\n            }\n\
    \            assert(u==s && w==best);\n        }\n    }\n    sample(\"4 4 1 2\
    \ 5 2 3 10 3 1 15 4 3 20\",{30,30,30,-1});\n    sample(\"4 6 1 2 5 1 3 10 2 4\
    \ 5 3 4 10 4 1 10 1 1 10\",{10,20,30,20});\n    sample(\"4 7 1 2 10 2 3 30 1 4\
    \ 15 3 4 25 3 4 20 4 3 20 4 3 30\",{-1,-1,40,40});\n    constexpr int n=150000;\n\
    \    std::vector<DirectedCycleArc> chain;\n    for (int i=1;i<n;++i) chain.push_back({i-1,i,1});\n\
    \    for (auto z:DirectedShortestCycles(n,chain).costs()) assert(!z);\n    chain.push_back({n-1,0,1});\n\
    \    assert(DirectedShortestCycles(n,chain).through(n/2)->edge_ids.size()==n);\n\
    \    const long long max=std::numeric_limits<long long>::max();\n    assert(DirectedShortestCycles(1,std::vector<DirectedCycleArc>{\
    \ {0,0,max} }).through(0)->cost==max);\n    try {\n        (void)DirectedShortestCycles(2,std::vector<DirectedCycleArc>{\
    \ {0,1,max},{1,0,1} }).through(0);\n        assert(false);\n    } catch(const\
    \ std::overflow_error&) {}\n}\n"
  dependsOn:
  - daily/graph/DirectedShortestCycles.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: tests/daily_directed_shortest_cycles.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_directed_shortest_cycles.cpp
layout: document
redirect_from:
- /library/tests/daily_directed_shortest_cycles.cpp
- /library/tests/daily_directed_shortest_cycles.cpp.html
title: tests/daily_directed_shortest_cycles.cpp
---
