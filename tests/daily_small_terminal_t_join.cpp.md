---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/SmallTerminalTJoin.hpp
    title: "\u5C11\u6570\u7AEF\u70B9\u306E\u6700\u5C0F\u91CD\u307F T-join (SmallTerminalTJoin)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/SmallTerminalTJoin.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/SmallTerminalTJoin.hpp.html\n\
    #include <bit>\n#include <cstddef>\n#include <cstdint>\n#include <functional>\n\
    #include <limits>\n#include <optional>\n#include <queue>\n#include <span>\n#include\
    \ <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    struct TJoinEdge { int u,v; std::int64_t weight; };\nstruct TJoinResult { std::int64_t\
    \ weight; std::vector<std::size_t> edges; };\n\n// The odd-degree vertices of\
    \ the returned edge subset are exactly terminals.\ninline std::optional<TJoinResult>\
    \ minimum_small_terminal_t_join(\n    int n,std::span<const TJoinEdge> edges,std::span<const\
    \ int> terminals) {\n    using U=std::uint64_t;\n    using Id=std::size_t;\n \
    \   using Mask=std::uint32_t;\n    constexpr U inf=std::numeric_limits<U>::max();\n\
    \    constexpr U max_cost=std::numeric_limits<std::int64_t>::max();\n    if(n<0)\
    \ throw std::invalid_argument(\"negative T-join vertex count\");\n    if(terminals.size()>22)\
    \ throw std::length_error(\"at most 22 T-join terminals\");\n    auto check=[&](int\
    \ v) {\n        if(v<0 || v>=n) throw std::out_of_range(\"T-join vertex\");\n\
    \    };\n    std::vector<bool> marked(n);\n    for(int v:terminals) {\n      \
    \  check(v);\n        if(marked[v]) throw std::invalid_argument(\"duplicate T-join\
    \ terminal\");\n        marked[v]=true;\n    }\n    U total=0;\n    std::vector<std::vector<Id>>\
    \ adj(n);\n    for(Id i=0;i<edges.size();++i) {\n        auto [u,v,w]=edges[i];check(u);check(v);\n\
    \        if(w<0) throw std::invalid_argument(\"negative T-join weight\");\n  \
    \      if(U(w)>max_cost-total) throw std::overflow_error(\"T-join input weight\
    \ sum\");\n        total+=U(w);\n        if(u!=v) {adj[u].push_back(i);adj[v].push_back(i);}\n\
    \    }\n    const auto k=static_cast<unsigned>(terminals.size());\n    if(k&1U)\
    \ return std::nullopt;\n    if(!k) return TJoinResult{0,{}};\n    auto other=[&](Id\
    \ e,int v) {return edges[e].u==v?edges[e].v:edges[e].u;};\n    auto shortest=[&](int\
    \ source,std::vector<Id>* pred) {\n        using Item=std::pair<U,int>;\n    \
    \    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> queue;\n \
    \       std::vector<U> d(n,inf);\n        if(pred) pred->assign(n,edges.size());\n\
    \        d[source]=0;queue.emplace(0,source);\n        while(!queue.empty()) {\n\
    \            auto [dist,u]=queue.top();queue.pop();\n            if(d[u]!=dist)\
    \ continue;\n            for(Id e:adj[u]) {\n                int v=other(e,u);\n\
    \                const U cost=dist+U(edges[e].weight); // at most 2 * INT64_MAX.\n\
    \                if(cost<=total && cost<d[v]) {\n                    d[v]=cost;\n\
    \                    if(pred) (*pred)[v]=e;\n                    queue.emplace(cost,v);\n\
    \                }\n            }\n        }\n        return d;\n    };\n    std::vector<std::vector<U>>\
    \ distance(k,std::vector<U>(k));\n    for(unsigned i=0;i+1<k;++i) {\n        const\
    \ auto d=shortest(terminals[i],nullptr);\n        for(unsigned j=i+1;j<k;++j)\
    \ distance[i][j]=d[terminals[j]];\n    }\n\n    const Mask count=Mask{1}<<k;\n\
    \    std::vector<U> dp(count,inf);\n    std::vector<unsigned char> matched(count);\n\
    \    dp[0]=0;\n    for(Mask mask=1;mask<count;++mask) if(!(std::popcount(mask)&1))\
    \ {\n        const auto i=std::countr_zero(mask);\n        const Mask rest=mask^(Mask{1}<<i);\n\
    \        for(Mask choices=rest;choices;choices&=choices-1) {\n            const\
    \ auto j=std::countr_zero(choices);\n            const U tail=dp[rest^(Mask{1}<<j)],d=distance[i][j];\n\
    \            if(tail!=inf && d<=total-tail && tail+d<dp[mask]) {\n           \
    \     dp[mask]=tail+d;matched[mask]=static_cast<unsigned char>(j);\n         \
    \   }\n        }\n    }\n    if(dp.back()==inf) return std::nullopt;\n    std::vector<bool>\
    \ selected(edges.size());\n    std::vector<Id> predecessor;\n    for(Mask mask=count-1;mask;)\
    \ {\n        const auto i=std::countr_zero(mask);\n        const auto j=matched[mask];\n\
    \        const int s=terminals[i];\n        (void)shortest(s,&predecessor);\n\
    \        for(int v=terminals[j];v!=s;) {\n            const Id e=predecessor[v];\n\
    \            selected[e]=!selected[e];v=other(e,v);\n        }\n        mask^=(Mask{1}<<i)|(Mask{1}<<j);\n\
    \    }\n    TJoinResult ans{static_cast<std::int64_t>(dp.back()),{}};\n    for(Id\
    \ i=0;i<edges.size();++i) if(selected[i]) ans.edges.push_back(i);\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 2 \"tests/daily_small_terminal_t_join.cpp\"\
    \n#include <algorithm>\n#include <cassert>\n#line 6 \"tests/daily_small_terminal_t_join.cpp\"\
    \n#include <numeric>\n#include <random>\n#line 9 \"tests/daily_small_terminal_t_join.cpp\"\
    \nusing namespace eez::daily;\n\nint main() {\n    std::mt19937 rng(8946230);\n\
    \    auto r=[&](unsigned limit){return static_cast<int>(rng()%limit);};\n    for(int\
    \ it=0;it<3400;++it) {\n        const int n=1+r(9),m=r(14);\n        std::vector<TJoinEdge>\
    \ e;\n        for(int i=0;i<m;++i) e.push_back({r(n),r(n),r(12)});\n        std::vector<int>\
    \ terminals;\n        const unsigned need=r(1U<<n);\n        for(int i=0;i<n;++i)\
    \ if(need>>i&1U) terminals.push_back(i);\n        std::shuffle(terminals.begin(),terminals.end(),rng);\n\
    \        std::int64_t best=1000;\n        for(unsigned mask=0;mask<1U<<m;++mask)\
    \ {\n            unsigned odd=0;\n            std::int64_t cost=0;\n         \
    \   for(int i=0;i<m;++i) if(mask>>i&1U) {\n                auto [u,v,w]=e[i];\
    \ odd^=(1U<<u)^(1U<<v);cost+=w;\n            }\n            if(odd==need) best=std::min(best,cost);\n\
    \        }\n        const auto got=minimum_small_terminal_t_join(n,e,terminals);\n\
    \        assert(bool(got)==(best<1000));\n        if(got) {\n            unsigned\
    \ mask=0,odd=0;\n            std::int64_t cost=0;\n            for(auto i:got->edges)\
    \ {\n                auto [u,v,w]=e.at(i);\n                assert(!(mask>>i&1U));mask|=1U<<i;\n\
    \                odd^=(1U<<u)^(1U<<v);cost+=w;\n            }\n            assert(cost==best\
    \ && got->weight==cost && odd==need);\n        }\n    }\n    constexpr auto max=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<TJoinEdge> high{ {0,1,max} };\n    const std::vector<int>\
    \ both{0,1};\n    assert(minimum_small_terminal_t_join(2,high,both)->weight==max);\n\
    \    assert(minimum_small_terminal_t_join(0,{},{})->edges.empty());\n\n    //\
    \ The all-pair distance sum can exceed the budget, but there is a finite optimum.\n\
    \    const std::vector<TJoinEdge> large{ {0,1,0}, {1,2,max}, {2,3,0} };\n    const\
    \ std::vector<int> all{0,1,2,3};\n    assert(minimum_small_terminal_t_join(4,large,all)->weight==0);\n\
    \    std::vector<TJoinEdge> chain;\n    std::vector<int> terminal(22);\n    std::iota(terminal.begin(),terminal.end(),0);\n\
    \    for(int i=0;i<21;++i) chain.push_back({i,i+1,1});\n    const auto result=minimum_small_terminal_t_join(22,chain,terminal);\n\
    \    assert(result->weight==11 && result->edges.size()==11);\n}\n"
  code: "#include \"../daily/graph/SmallTerminalTJoin.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <numeric>\n\
    #include <random>\n#include <vector>\nusing namespace eez::daily;\n\nint main()\
    \ {\n    std::mt19937 rng(8946230);\n    auto r=[&](unsigned limit){return static_cast<int>(rng()%limit);};\n\
    \    for(int it=0;it<3400;++it) {\n        const int n=1+r(9),m=r(14);\n     \
    \   std::vector<TJoinEdge> e;\n        for(int i=0;i<m;++i) e.push_back({r(n),r(n),r(12)});\n\
    \        std::vector<int> terminals;\n        const unsigned need=r(1U<<n);\n\
    \        for(int i=0;i<n;++i) if(need>>i&1U) terminals.push_back(i);\n       \
    \ std::shuffle(terminals.begin(),terminals.end(),rng);\n        std::int64_t best=1000;\n\
    \        for(unsigned mask=0;mask<1U<<m;++mask) {\n            unsigned odd=0;\n\
    \            std::int64_t cost=0;\n            for(int i=0;i<m;++i) if(mask>>i&1U)\
    \ {\n                auto [u,v,w]=e[i]; odd^=(1U<<u)^(1U<<v);cost+=w;\n      \
    \      }\n            if(odd==need) best=std::min(best,cost);\n        }\n   \
    \     const auto got=minimum_small_terminal_t_join(n,e,terminals);\n        assert(bool(got)==(best<1000));\n\
    \        if(got) {\n            unsigned mask=0,odd=0;\n            std::int64_t\
    \ cost=0;\n            for(auto i:got->edges) {\n                auto [u,v,w]=e.at(i);\n\
    \                assert(!(mask>>i&1U));mask|=1U<<i;\n                odd^=(1U<<u)^(1U<<v);cost+=w;\n\
    \            }\n            assert(cost==best && got->weight==cost && odd==need);\n\
    \        }\n    }\n    constexpr auto max=std::numeric_limits<std::int64_t>::max();\n\
    \    const std::vector<TJoinEdge> high{ {0,1,max} };\n    const std::vector<int>\
    \ both{0,1};\n    assert(minimum_small_terminal_t_join(2,high,both)->weight==max);\n\
    \    assert(minimum_small_terminal_t_join(0,{},{})->edges.empty());\n\n    //\
    \ The all-pair distance sum can exceed the budget, but there is a finite optimum.\n\
    \    const std::vector<TJoinEdge> large{ {0,1,0}, {1,2,max}, {2,3,0} };\n    const\
    \ std::vector<int> all{0,1,2,3};\n    assert(minimum_small_terminal_t_join(4,large,all)->weight==0);\n\
    \    std::vector<TJoinEdge> chain;\n    std::vector<int> terminal(22);\n    std::iota(terminal.begin(),terminal.end(),0);\n\
    \    for(int i=0;i<21;++i) chain.push_back({i,i+1,1});\n    const auto result=minimum_small_terminal_t_join(22,chain,terminal);\n\
    \    assert(result->weight==11 && result->edges.size()==11);\n}\n"
  dependsOn:
  - daily/graph/SmallTerminalTJoin.hpp
  isVerificationFile: false
  path: tests/daily_small_terminal_t_join.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_small_terminal_t_join.cpp
layout: document
redirect_from:
- /library/tests/daily_small_terminal_t_join.cpp
- /library/tests/daily_small_terminal_t_join.cpp.html
title: tests/daily_small_terminal_t_join.cpp
---
