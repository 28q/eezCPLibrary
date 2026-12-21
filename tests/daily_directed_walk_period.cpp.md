---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DirectedWalkPeriod.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u9589\u6B69\u9053\u9577\u306E\u5468\
      \u671F\u3068\u5270\u4F59 (DirectedWalkPeriod)"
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
  bundledCode: "#line 2 \"daily/graph/DirectedWalkPeriod.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedWalkPeriod.hpp.html\n\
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
    }\n} // namespace eez::daily\n#line 5 \"daily/graph/DirectedWalkPeriod.hpp\"\n\
    #include <cstdint>\n#include <limits>\n#include <numeric>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#line 12 \"daily/graph/DirectedWalkPeriod.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct WalkPeriodArc { int from,to; std::uint64_t\
    \ length = 1; };\nstruct WalkLengthCongruence {\n    std::uint64_t period,residue;\n\
    \    // Necessary for every walk, sufficient at all sufficiently large\n    //\
    \ lengths when period > 0. For period == 0, length zero is exact.\n    bool allows(std::uint64_t\
    \ length) const {\n        return period ? length%period == residue : length ==\
    \ 0;\n    }\n};\n\nclass DirectedWalkPeriod {\n    using W = std::uint64_t;\n\
    \    using Id = std::size_t;\n    std::vector<int> part;\n    std::vector<W> potential,periods;\n\
    \n    void check(int v) const {\n        if (v < 0 || static_cast<Id>(v) >= part.size())\
    \ throw std::out_of_range(\"walk period vertex\");\n    }\n\npublic:\n    DirectedWalkPeriod(int\
    \ n,std::span<const WalkPeriodArc> arcs) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative walk period graph size\");\n        part.resize(n); potential.resize(n);\n\
    \        std::vector<std::vector<int>> graph(n);\n        for (auto [u,v,w] :\
    \ arcs) {\n            check(u); check(v); graph[u].push_back(v);\n        }\n\
    \        auto scc = scc_ids(graph);\n        part = std::move(scc.id);\n     \
    \   periods.resize(scc.count);\n        std::vector<W> total(scc.count);\n   \
    \     std::vector<std::vector<Id>> internal(n);\n        for (Id e = 0; e < arcs.size();\
    \ ++e) {\n            const auto [u,v,w] = arcs[e];\n            if (part[u] !=\
    \ part[v]) continue;\n            auto& x = total[part[u]];\n            if (w\
    \ > std::numeric_limits<W>::max()-x)\n                throw std::overflow_error(\"\
    sum of lengths within a strongly connected component\");\n            x += w;\n\
    \            internal[u].push_back(e);\n        }\n        std::vector<bool> seen(n);\n\
    \        std::vector<int> todo;\n        for (int r = 0; r < n; ++r) if (!seen[r])\
    \ {\n            todo.assign(1,r);\n            seen[r] = true;\n            for\
    \ (Id i = 0; i < todo.size(); ++i) {\n                const int u = todo[i];\n\
    \                for (Id e : internal[u]) {\n                    const auto a\
    \ = arcs[e];\n                    if (!seen[a.to]) {\n                       \
    \ potential[a.to] = potential[u]+a.length;\n                        seen[a.to]\
    \ = true;\n                        todo.push_back(a.to);\n                   \
    \ }\n                }\n            }\n        }\n        for (auto [u,v,w] :\
    \ arcs) if (part[u] == part[v]) {\n            const W a = potential[u]+w, b =\
    \ potential[v];\n            auto& g = periods[part[u]];\n            g = std::gcd(g,a\
    \ >= b ? a-b : b-a);\n        }\n    }\n\n    int component(int v) const { check(v);\
    \ return part[v]; }\n    W period(int v) const { return periods[component(v)];\
    \ }\n    std::optional<WalkLengthCongruence> congruence(int u,int v) const {\n\
    \        check(u); check(v);\n        if (part[u] != part[v]) return std::nullopt;\n\
    \        const W g = periods[part[u]];\n        if (!g) return WalkLengthCongruence{0,0};\n\
    \        const W a = potential[u]%g, b = potential[v]%g;\n        return WalkLengthCongruence{g,b\
    \ >= a ? b-a : g-(a-b)};\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_directed_walk_period.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nusing\
    \ W=std::uint64_t;\nint main() {\n    std::mt19937 rng(340116);\n    for(int trial=0;trial<5300;++trial)\
    \ {\n        const int n=1+rng()%8;\n        std::vector<WalkPeriodArc> arcs;\n\
    \        std::vector<std::vector<std::pair<int,int>>> graph(n);\n        for(int\
    \ m=rng()%24;m;--m) {\n            int u=rng()%n,v=rng()%n,w=rng()%9;\n      \
    \      arcs.push_back({u,v,static_cast<W>(w)});graph[u].emplace_back(v,w);\n \
    \       }\n        DirectedWalkPeriod a(n,arcs);\n        std::vector<std::vector<bool>>\
    \ reach(n,std::vector<bool>(n));\n        for(int s=0;s<n;++s) {\n           \
    \ std::vector<int> q{s};reach[s][s]=true;\n            for(std::size_t i=0;i<q.size();++i)\
    \ for(auto [v,w]:graph[q[i]])if(!reach[s][v]) {\n                reach[s][v]=true;q.push_back(v);\n\
    \            }\n        }\n        std::vector<W> cycle_gcd(n);\n        for(int\
    \ s=0;s<n;++s) {\n            auto dfs=[&](auto&& self,int v,unsigned seen,W length)->void\
    \ {\n                for(auto [u,w]:graph[v]) {\n                    if(u==s)cycle_gcd[s]=std::gcd(cycle_gcd[s],length+w);\n\
    \                    else if(!(seen>>u&1))self(self,u,seen|(1u<<u),length+w);\n\
    \                }\n            };\n            dfs(dfs,s,1u<<s,0);\n        }\n\
    \        for(int s=0;s<n;++s) {\n            W gcd=0;\n            for(int v=0;v<n;++v)if(reach[s][v]&&reach[v][s])gcd=std::gcd(gcd,cycle_gcd[v]);\n\
    \            assert(a.period(s)==gcd);\n            constexpr int bound=72;\n\
    \            std::vector<std::vector<bool>> seen(n,std::vector<bool>(bound+1));\n\
    \            seen[s][0]=true;\n            std::vector<std::pair<int,int>> q{\
    \ {s,0} };\n            for(std::size_t i=0;i<q.size();++i) {\n              \
    \  const auto [u,d]=q[i];\n                for(auto [v,w]:graph[u])if(d+w<=bound&&!seen[v][d+w])\
    \ {\n                    seen[v][d+w]=true;q.emplace_back(v,d+w);\n          \
    \      }\n            }\n            for(int v=0;v<n;++v) {\n                const\
    \ auto c=a.congruence(s,v);\n                assert(bool(c)==(reach[s][v]&&reach[v][s]));\n\
    \                if(!c)continue;\n                assert(c->period==gcd);\n  \
    \              bool some=false;\n                for(int i=0;i<=bound;++i)if(seen[v][i]){some=true;assert(c->allows(i));}\n\
    \                assert(some);\n            }\n        }\n    }\n    const std::vector<WalkPeriodArc>\
    \ example{ {0,1,3},{1,0,3},{0,0,10} };\n    const auto z=DirectedWalkPeriod(2,example).congruence(0,1);\n\
    \    assert(z->period==2&&z->residue==1&&z->allows(1)&&!z->allows(2));\n    constexpr\
    \ int n=170000;\n    std::vector<WalkPeriodArc> ring;\n    for(int v=0;v<n;++v)ring.push_back({v,(v+1)%n,3});\n\
    \    const DirectedWalkPeriod big(n,ring);\n    assert(big.period(0)==3*n && big.congruence(n-1,1)->residue==6);\n\
    \    const W max=std::numeric_limits<W>::max();\n    const std::vector<WalkPeriodArc>\
    \ wide{ {0,1,max},{1,0,0},{2,2,max} };\n    const DirectedWalkPeriod b(3,wide);\n\
    \    assert(b.period(0)==max&&b.period(2)==max&&b.congruence(0,1)->residue==0);\n\
    \    assert(!b.congruence(0,2));\n}\n"
  code: "#include \"../daily/graph/DirectedWalkPeriod.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nusing W=std::uint64_t;\nint\
    \ main() {\n    std::mt19937 rng(340116);\n    for(int trial=0;trial<5300;++trial)\
    \ {\n        const int n=1+rng()%8;\n        std::vector<WalkPeriodArc> arcs;\n\
    \        std::vector<std::vector<std::pair<int,int>>> graph(n);\n        for(int\
    \ m=rng()%24;m;--m) {\n            int u=rng()%n,v=rng()%n,w=rng()%9;\n      \
    \      arcs.push_back({u,v,static_cast<W>(w)});graph[u].emplace_back(v,w);\n \
    \       }\n        DirectedWalkPeriod a(n,arcs);\n        std::vector<std::vector<bool>>\
    \ reach(n,std::vector<bool>(n));\n        for(int s=0;s<n;++s) {\n           \
    \ std::vector<int> q{s};reach[s][s]=true;\n            for(std::size_t i=0;i<q.size();++i)\
    \ for(auto [v,w]:graph[q[i]])if(!reach[s][v]) {\n                reach[s][v]=true;q.push_back(v);\n\
    \            }\n        }\n        std::vector<W> cycle_gcd(n);\n        for(int\
    \ s=0;s<n;++s) {\n            auto dfs=[&](auto&& self,int v,unsigned seen,W length)->void\
    \ {\n                for(auto [u,w]:graph[v]) {\n                    if(u==s)cycle_gcd[s]=std::gcd(cycle_gcd[s],length+w);\n\
    \                    else if(!(seen>>u&1))self(self,u,seen|(1u<<u),length+w);\n\
    \                }\n            };\n            dfs(dfs,s,1u<<s,0);\n        }\n\
    \        for(int s=0;s<n;++s) {\n            W gcd=0;\n            for(int v=0;v<n;++v)if(reach[s][v]&&reach[v][s])gcd=std::gcd(gcd,cycle_gcd[v]);\n\
    \            assert(a.period(s)==gcd);\n            constexpr int bound=72;\n\
    \            std::vector<std::vector<bool>> seen(n,std::vector<bool>(bound+1));\n\
    \            seen[s][0]=true;\n            std::vector<std::pair<int,int>> q{\
    \ {s,0} };\n            for(std::size_t i=0;i<q.size();++i) {\n              \
    \  const auto [u,d]=q[i];\n                for(auto [v,w]:graph[u])if(d+w<=bound&&!seen[v][d+w])\
    \ {\n                    seen[v][d+w]=true;q.emplace_back(v,d+w);\n          \
    \      }\n            }\n            for(int v=0;v<n;++v) {\n                const\
    \ auto c=a.congruence(s,v);\n                assert(bool(c)==(reach[s][v]&&reach[v][s]));\n\
    \                if(!c)continue;\n                assert(c->period==gcd);\n  \
    \              bool some=false;\n                for(int i=0;i<=bound;++i)if(seen[v][i]){some=true;assert(c->allows(i));}\n\
    \                assert(some);\n            }\n        }\n    }\n    const std::vector<WalkPeriodArc>\
    \ example{ {0,1,3},{1,0,3},{0,0,10} };\n    const auto z=DirectedWalkPeriod(2,example).congruence(0,1);\n\
    \    assert(z->period==2&&z->residue==1&&z->allows(1)&&!z->allows(2));\n    constexpr\
    \ int n=170000;\n    std::vector<WalkPeriodArc> ring;\n    for(int v=0;v<n;++v)ring.push_back({v,(v+1)%n,3});\n\
    \    const DirectedWalkPeriod big(n,ring);\n    assert(big.period(0)==3*n && big.congruence(n-1,1)->residue==6);\n\
    \    const W max=std::numeric_limits<W>::max();\n    const std::vector<WalkPeriodArc>\
    \ wide{ {0,1,max},{1,0,0},{2,2,max} };\n    const DirectedWalkPeriod b(3,wide);\n\
    \    assert(b.period(0)==max&&b.period(2)==max&&b.congruence(0,1)->residue==0);\n\
    \    assert(!b.congruence(0,2));\n}\n"
  dependsOn:
  - daily/graph/DirectedWalkPeriod.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: false
  path: tests/daily_directed_walk_period.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_directed_walk_period.cpp
layout: document
redirect_from:
- /library/tests/daily_directed_walk_period.cpp
- /library/tests/daily_directed_walk_period.cpp.html
title: tests/daily_directed_walk_period.cpp
---
