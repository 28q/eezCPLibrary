---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/IncrementalTopologicalOrder.hpp
    title: "\u8FBA\u306E\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B\u30C8\u30DD\u30ED\
      \u30B8\u30AB\u30EB\u9806\u5E8F (IncrementalTopologicalOrder)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/IncrementalTopologicalOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/IncrementalTopologicalOrder.hpp.html\n\
    #line 2 \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <functional>\n#include <queue>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TopologicalOrder {\n    std::vector<int>\
    \ order, cycle; // cycle omits the repeated closing vertex\n    bool unique; //\
    \ false if the graph is cyclic\n    bool acyclic() const { return cycle.empty();\
    \ }\n};\n\ninline TopologicalOrder topological_sort(const std::vector<std::vector<int>>&\
    \ g,\n                                         bool lexicographic = false) {\n\
    \    int n = static_cast<int>(g.size());\n    std::vector<std::size_t> deg(n);\n\
    \    for (const auto& row : g) for (int v : row) ++deg.at(v);\n    TopologicalOrder\
    \ r{ {}, {}, true };\n    auto kahn = [&](auto& q, auto top) {\n        for (int\
    \ v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n        while (!q.empty()) {\n \
    \           r.unique &= q.size() == 1;\n            int v = top(q); q.pop(); r.order.push_back(v);\n\
    \            for (int w : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n\
    \    if (lexicographic) {\n        std::priority_queue<int,std::vector<int>,std::greater<int>>\
    \ q;\n        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/IncrementalTopologicalOrder.hpp\"\
    \n#include <span>\n#include <stdexcept>\n#include <utility>\n#line 10 \"daily/graph/IncrementalTopologicalOrder.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct TopologicalInsertion {\n    bool accepted;\n\
    \    std::vector<int> cycle; // On rejection: u, v, ..., u for the proposed u\
    \ -> v.\n};\n\nclass IncrementalTopologicalOrder {\n    std::vector<std::vector<int>>\
    \ out,in;\n    std::vector<int> permutation,position_,pred;\n    std::vector<bool>\
    \ forward_mark,backward_mark;\n    std::vector<int> forward,backward,slots;\n\n\
    \    static std::size_t checked(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative topological order size\");\n        return n;\n    }\n    void check(int\
    \ v) const {\n        if (v < 0 || static_cast<std::size_t>(v) >= out.size())\n\
    \            throw std::out_of_range(\"incremental topological vertex\");\n  \
    \  }\n    void add(int u,int v) { out[u].push_back(v); in[v].push_back(u); }\n\
    \npublic:\n    IncrementalTopologicalOrder(int n,std::span<const std::pair<int,int>>\
    \ initial = {})\n        : out(checked(n)),in(n),position_(n),pred(n),forward_mark(n),backward_mark(n)\
    \ {\n        for (auto [u,v] : initial) { check(u); check(v); add(u,v); }\n  \
    \      auto init = topological_sort(out);\n        if (!init.acyclic()) throw\
    \ std::invalid_argument(\"initial topological graph is cyclic\");\n        permutation\
    \ = std::move(init.order);\n        for (int i = 0; i < n; ++i) position_[permutation[i]]\
    \ = i;\n    }\n    std::span<const int> order() const { return permutation; }\n\
    \    int rank(int v) const { check(v); return position_[v]; }\n\n    TopologicalInsertion\
    \ insert(int u,int v) {\n        check(u); check(v);\n        if (u == v) return\
    \ {false,{u,u}};\n        const int hi = position_[u],lo = position_[v];\n   \
    \     if (hi < lo) { add(u,v); return {true,{}}; }\n\n        forward.assign(1,v);\
    \ forward_mark[v] = true; pred[v] = -1;\n        for (std::size_t i = 0; i < forward.size()\
    \ && !forward_mark[u]; ++i) {\n            const int x = forward[i];\n       \
    \     for (int y : out[x]) if (position_[y] <= hi && !forward_mark[y]) {\n   \
    \             forward_mark[y] = true; pred[y] = x; forward.push_back(y);\n   \
    \         }\n        }\n        if (forward_mark[u]) {\n            std::vector<int>\
    \ cycle;\n            for (int x = u; x != -1; x = pred[x]) cycle.push_back(x);\n\
    \            cycle.push_back(u);\n            std::reverse(cycle.begin(),cycle.end());\n\
    \            for (int x : forward) forward_mark[x] = false;\n            return\
    \ {false,std::move(cycle)};\n        }\n\n        backward.assign(1,u); backward_mark[u]\
    \ = true;\n        for (std::size_t i = 0; i < backward.size(); ++i)\n       \
    \     for (int y : in[backward[i]]) if (position_[y] >= lo && !backward_mark[y])\
    \ {\n                backward_mark[y] = true; backward.push_back(y);\n       \
    \     }\n\n        auto by_position = [&](int a,int b) { return position_[a] <\
    \ position_[b]; };\n        std::sort(backward.begin(),backward.end(),by_position);\n\
    \        std::sort(forward.begin(),forward.end(),by_position);\n        slots.clear();\n\
    \        std::size_t b = 0,f = 0;\n        while (b < backward.size() || f < forward.size())\
    \ {\n            if (f == forward.size() || (b < backward.size() && by_position(backward[b],forward[f])))\n\
    \                slots.push_back(position_[backward[b++]]);\n            else\n\
    \                slots.push_back(position_[forward[f++]]);\n        }\n      \
    \  // The two reached sets are disjoint: an intersection would give v -> u.\n\
    \        // Move ancestors earlier, then descendants later, leaving other ranks\
    \ alone.\n        std::size_t i = 0;\n        for (int x : backward) {\n     \
    \       backward_mark[x] = false;\n            position_[x] = slots[i++]; permutation[position_[x]]\
    \ = x;\n        }\n        for (int x : forward) {\n            forward_mark[x]\
    \ = false;\n            position_[x] = slots[i++]; permutation[position_[x]] =\
    \ x;\n        }\n        add(u,v);\n        return {true,{}};\n    }\n};\n\n}\
    \ // namespace eez::daily\n#line 2 \"tests/daily_incremental_topological_order.cpp\"\
    \n#include <cassert>\n#include <random>\n\nusing namespace eez::daily;\nint main()\
    \ {\n    using E=std::pair<int,int>;\n    std::mt19937 rng(729015);\n    for(int\
    \ trial=0;trial<4300;++trial) {\n        const int n=1+rng()%55;\n        std::vector<std::vector<bool>>\
    \ g(n,std::vector<bool>(n));\n        std::vector<std::vector<int>> adj(n);\n\
    \        std::vector<int> perm(n);\n        for(int v=0;v<n;++v)perm[v]=v;\n \
    \       std::shuffle(perm.begin(),perm.end(),rng);\n        std::vector<E> initial;\n\
    \        for(int i=0;i+1<n;++i)if(rng()%4==0) {\n            const int u=perm[i],v=perm[i+1+rng()%(n-i-1)];\n\
    \            initial.emplace_back(u,v);g[u][v]=true;adj[u].push_back(v);\n   \
    \     }\n        IncrementalTopologicalOrder a(n,initial);\n        auto verify=[&]{\n\
    \            std::vector<int> mark(n);\n            for(int v:a.order())++mark[v];\n\
    \            for(int v=0;v<n;++v) {\n                assert(mark[v]==1 && a.order()[a.rank(v)]==v);\n\
    \                for(int w:adj[v])assert(a.rank(v)<a.rank(w));\n            }\n\
    \        };\n        verify();\n        for(int q=0;q<110;++q) {\n           \
    \ const int u=rng()%n,v=rng()%n;\n            std::vector<int> search{v};\n  \
    \          std::vector<bool> seen(n);seen[v]=true;\n            for(std::size_t\
    \ i=0;i<search.size();++i)\n                for(int w:adj[search[i]])if(!seen[w]){seen[w]=true;search.push_back(w);}\n\
    \            const std::vector<int> old(a.order().begin(),a.order().end());\n\
    \            const auto x=a.insert(u,v);\n            assert(x.accepted==!seen[u]);\n\
    \            if(x.accepted) {\n                if(!g[u][v])adj[u].push_back(v);\n\
    \                g[u][v]=true;assert(x.cycle.empty());verify();\n            }\
    \ else {\n                assert(std::equal(old.begin(),old.end(),a.order().begin()));\n\
    \                assert(x.cycle.size()>=2 && x.cycle[0]==u && x.cycle[1]==v &&\
    \ x.cycle.back()==u);\n                for(std::size_t i=1;i+1<x.cycle.size();++i)assert(g[x.cycle[i]][x.cycle[i+1]]);\n\
    \            }\n        }\n    }\n    constexpr int n=190000;\n    std::vector<E>\
    \ chain;\n    for(int v=1;v<n;++v)if(v!=n/2)chain.emplace_back(v-1,v);\n    IncrementalTopologicalOrder\
    \ big(n,chain);\n    assert(big.insert(n-1,0).accepted);\n    for(int v=1;v<n;++v)if(v!=n/2)assert(big.rank(v-1)<big.rank(v));\n\
    \    const auto x=big.insert(n/2-1,n/2);\n    assert(!x.accepted && x.cycle.size()==n+1);\n\
    \    try {\n        IncrementalTopologicalOrder bad(2,std::vector<E>{ {0,1},{1,0}\
    \ });\n        assert(false);\n    } catch(const std::invalid_argument&) {}\n\
    }\n"
  code: "#include \"../daily/graph/IncrementalTopologicalOrder.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::daily;\nint main() {\n    using E=std::pair<int,int>;\n\
    \    std::mt19937 rng(729015);\n    for(int trial=0;trial<4300;++trial) {\n  \
    \      const int n=1+rng()%55;\n        std::vector<std::vector<bool>> g(n,std::vector<bool>(n));\n\
    \        std::vector<std::vector<int>> adj(n);\n        std::vector<int> perm(n);\n\
    \        for(int v=0;v<n;++v)perm[v]=v;\n        std::shuffle(perm.begin(),perm.end(),rng);\n\
    \        std::vector<E> initial;\n        for(int i=0;i+1<n;++i)if(rng()%4==0)\
    \ {\n            const int u=perm[i],v=perm[i+1+rng()%(n-i-1)];\n            initial.emplace_back(u,v);g[u][v]=true;adj[u].push_back(v);\n\
    \        }\n        IncrementalTopologicalOrder a(n,initial);\n        auto verify=[&]{\n\
    \            std::vector<int> mark(n);\n            for(int v:a.order())++mark[v];\n\
    \            for(int v=0;v<n;++v) {\n                assert(mark[v]==1 && a.order()[a.rank(v)]==v);\n\
    \                for(int w:adj[v])assert(a.rank(v)<a.rank(w));\n            }\n\
    \        };\n        verify();\n        for(int q=0;q<110;++q) {\n           \
    \ const int u=rng()%n,v=rng()%n;\n            std::vector<int> search{v};\n  \
    \          std::vector<bool> seen(n);seen[v]=true;\n            for(std::size_t\
    \ i=0;i<search.size();++i)\n                for(int w:adj[search[i]])if(!seen[w]){seen[w]=true;search.push_back(w);}\n\
    \            const std::vector<int> old(a.order().begin(),a.order().end());\n\
    \            const auto x=a.insert(u,v);\n            assert(x.accepted==!seen[u]);\n\
    \            if(x.accepted) {\n                if(!g[u][v])adj[u].push_back(v);\n\
    \                g[u][v]=true;assert(x.cycle.empty());verify();\n            }\
    \ else {\n                assert(std::equal(old.begin(),old.end(),a.order().begin()));\n\
    \                assert(x.cycle.size()>=2 && x.cycle[0]==u && x.cycle[1]==v &&\
    \ x.cycle.back()==u);\n                for(std::size_t i=1;i+1<x.cycle.size();++i)assert(g[x.cycle[i]][x.cycle[i+1]]);\n\
    \            }\n        }\n    }\n    constexpr int n=190000;\n    std::vector<E>\
    \ chain;\n    for(int v=1;v<n;++v)if(v!=n/2)chain.emplace_back(v-1,v);\n    IncrementalTopologicalOrder\
    \ big(n,chain);\n    assert(big.insert(n-1,0).accepted);\n    for(int v=1;v<n;++v)if(v!=n/2)assert(big.rank(v-1)<big.rank(v));\n\
    \    const auto x=big.insert(n/2-1,n/2);\n    assert(!x.accepted && x.cycle.size()==n+1);\n\
    \    try {\n        IncrementalTopologicalOrder bad(2,std::vector<E>{ {0,1},{1,0}\
    \ });\n        assert(false);\n    } catch(const std::invalid_argument&) {}\n\
    }\n"
  dependsOn:
  - daily/graph/IncrementalTopologicalOrder.hpp
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: tests/daily_incremental_topological_order.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_incremental_topological_order.cpp
layout: document
redirect_from:
- /library/tests/daily_incremental_topological_order.cpp
- /library/tests/daily_incremental_topological_order.cpp.html
title: tests/daily_incremental_topological_order.cpp
---
