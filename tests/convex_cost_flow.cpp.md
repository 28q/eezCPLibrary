---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/optimization/ConvexCostFlow.hpp
    title: "\u96E2\u6563\u51F8\u8CBB\u7528\u306E\u6700\u5C0F\u8CBB\u7528\u6D41"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/optimization/ConvexCostFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/ConvexCostFlow.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <cstdint>\n\
    #include <functional>\n#include <limits>\n#include <optional>\n#include <queue>\n\
    #include <stdexcept>\n#include <type_traits>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::fast::convex_flow {\nstruct Arc {\n    int from, to;\n    long\
    \ long lower, upper;\n};\nstruct Solution {\n    __int128_t cost;\n    std::vector<long\
    \ long> flow;\n};\n\nnamespace detail {\nusing Wide = __int128_t;\n\n// Optimize\
    \ on the fiber of flows with the same divergence as x.\n// Each directed residual\
    \ half-edge stores the cost for one block, not per unit.\ntemplate<class F>\n\
    void optimize(int n, const std::vector<Arc>& edges, std::vector<long long>& x,\
    \ F cost) {\n    const int m = int(edges.size());\n    constexpr Wide inf = Wide(1)\
    \ << 124;\n    long long width = 0;\n    std::vector<std::vector<int>> adj(n);\n\
    \    for (int i = 0; i < m; ++i) {\n        const auto [u,v,l,h] = edges[i];\n\
    \        if (l == h) continue;\n        width = std::max(width,h-l);\n       \
    \ adj[u].push_back(2*i);\n        adj[v].push_back(2*i+1);\n    }\n    std::vector<Wide>\
    \ price(n), dist(n,inf), marginal(2*m);\n    std::vector<int> pred(n), excess(n),\
    \ touched;\n    auto to = [&](int a) { return (a&1) ? edges[a/2].from : edges[a/2].to;\
    \ };\n    for (long long d = std::bit_floor(static_cast<unsigned long long>(width));\
    \ d; d >>= 1) {\n        for (auto& p : price) p = p/2 - (p%2 < 0);\n        auto\
    \ refresh = [&](int i) {\n            const auto& e = edges[i];\n            const\
    \ long long v = x[i];\n            Wide here = cost(i,v);\n            marginal[2*i]\
    \ = e.upper-v >= d ? Wide(cost(i,v+d))-here : inf;\n            marginal[2*i+1]\
    \ = v-e.lower >= d ? Wide(cost(i,v-d))-here : inf;\n        };\n        auto push\
    \ = [&](int a) {\n            x[a/2] += (a&1) ? -d : d;\n            refresh(a/2);\n\
    \        };\n        // Convexity and dual feasibility at 2d imply adjacent d-block\n\
    \        // reduced costs sum to at least -1. At most one can be negative.\n \
    \       for (int i = 0; i < m; ++i) {\n            refresh(i);\n            const\
    \ auto [u,v,l,h] = edges[i];\n            int a = 2*i;\n            Wide diff\
    \ = price[u]-price[v];\n            if (marginal[a]+diff >= 0) {\n           \
    \     if (marginal[a+1]-diff >= 0) continue;\n                ++a;\n         \
    \   }\n            --excess[to(a^1)];\n            ++excess[to(a)];\n        \
    \    push(a);\n        }\n\n        // Count imbalance in blocks, so even an LLONG_MAX\
    \ capacity per\n        // incident edge gives at most m units of positive excess\
    \ in total.\n        using Item = std::pair<Wide,int>;\n        for (int s = 0;\
    \ s < n; ++s) while (excess[s] > 0) {\n            std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ q;\n            q.emplace(0,s);\n            dist[s] = 0;\n            touched.push_back(s);\n\
    \            int t = -1;\n            while (!q.empty()) {\n                const\
    \ auto [du,u] = q.top();\n                q.pop();\n                if (du !=\
    \ dist[u]) continue;\n                if (excess[u] < 0) { t = u; break; }\n \
    \               for (int a : adj[u]) if (marginal[a] != inf) {\n             \
    \       const int v = to(a);\n                    Wide reduced = marginal[a]+price[u]-price[v];\n\
    \                    if (reduced < 0) throw std::invalid_argument(\"nonconvex\
    \ cost\");\n                    Wide nd = du+reduced;\n                    if\
    \ (nd >= dist[v]) continue;\n                    if (dist[v] == inf) touched.push_back(v);\n\
    \                    dist[v] = nd;\n                    pred[v] = a;\n       \
    \             q.emplace(nd,v);\n                }\n            }\n           \
    \ if (t < 0) throw std::logic_error(\"no residual correction\");\n           \
    \ // Truncate distances at dist[t] then subtract it globally.\n            //\
    \ Unsettled labels therefore need no update.\n            const Wide cut = dist[t];\n\
    \            for (int v : touched) {\n                if (dist[v] < cut) price[v]\
    \ += dist[v]-cut;\n                dist[v] = inf;\n            }\n           \
    \ touched.clear();\n            --excess[s];\n            ++excess[t];\n     \
    \       for (int v = t; v != s; v = to(pred[v]^1)) push(pred[v]);\n        }\n\
    \    }\n}\n} // namespace detail\n\n// supply[v] is outgoing minus incoming flow.\n\
    // cost(i,x) returns total cost (not marginal) of assigning x to edge i.\n// Its\
    \ first differences must be nondecreasing on [lower,upper].\ntemplate<class CostFunction>\n\
    std::optional<Solution> solve(const std::vector<long long>& supply,\n        \
    \                      const std::vector<Arc>& edges, CostFunction cost) {\n \
    \   using detail::Wide;\n    using Value = std::remove_cvref_t<std::invoke_result_t<CostFunction&,int,long\
    \ long>>;\n    static_assert(std::is_integral_v<Value> && std::is_signed_v<Value>\
    \ &&\n                  sizeof(Value) <= sizeof(long long), \"signed 64-bit or\
    \ narrower costs required\");\n    constexpr unsigned limit = 1u << 24;\n    if\
    \ (supply.size() > limit || edges.size() > limit)\n        throw std::length_error(\"\
    network too large\");\n    int n = int(supply.size()), m = int(edges.size());\n\
    \    Wide balance = 0, budget = 0;\n    for (long long b : supply) {\n       \
    \ balance += b;\n        budget += b < 0 ? -Wide(b) : Wide(b);\n    }\n    for\
    \ (auto [u,v,l,h] : edges) {\n        if (u < 0 || u >= n || v < 0 || v >= n)\n\
    \            throw std::out_of_range(\"invalid endpoint\");\n        if (l < 0\
    \ || h < l) throw std::invalid_argument(\"invalid bounds\");\n        budget +=\
    \ l;\n    }\n    if (budget > std::numeric_limits<long long>::max())\n       \
    \ throw std::overflow_error(\"supply/lower budget exceeded\");\n    if (balance\
    \ != 0) return std::nullopt;\n\n    std::vector<long long> need(supply), x;\n\
    \    x.reserve(m);\n    for (auto [u,v,l,h] : edges) {\n        x.push_back(l);\n\
    \        need[u] -= l;\n        need[v] += l;\n    }\n    // Phase I: keep divergence\
    \ fixed while minimizing artificial flow.\n    if (std::any_of(need.begin(),need.end(),[](long\
    \ long b) { return b != 0; })) {\n        auto star = edges;\n        for (int\
    \ i = 0; i < n; ++i) if (need[i] != 0) {\n            Arc a = need[i] > 0 ? Arc{i,n,0,need[i]}\
    \ : Arc{n,i,0,-need[i]};\n            star.push_back(a);\n            x.push_back(a.upper);\n\
    \        }\n        detail::optimize(n+1,star,x,[m](int i,long long f) { return\
    \ i < m ? 0LL : f; });\n        for (int i = m; i < int(x.size()); ++i) if (x[i])\
    \ return std::nullopt;\n        x.resize(m);\n    }\n    detail::optimize(n,edges,x,std::ref(cost));\n\
    \    Wide answer = 0;\n    for (int i = 0; i < m; ++i) answer += cost(i,x[i]);\n\
    \    return Solution{answer,std::move(x)};\n}\n} // namespace eez::fast::convex_flow\n\
    #line 2 \"tests/convex_cost_flow.cpp\"\n#include <cassert>\n#include <random>\n\
    \nusing namespace eez::fast::convex_flow;\nusing I=long long;\nusing Z=__int128_t;\n\
    \ntemplate<class Cost>\nstd::optional<Z> brute(const std::vector<I>& supply,const\
    \ std::vector<Arc>& edges,Cost cost) {\n    std::optional<Z> best;\n    std::vector<I>\
    \ net(supply.size());\n    auto enumerate=[&](auto&& self,int i,Z value)->void\
    \ {\n        if(i==static_cast<int>(edges.size())) {\n            if(net==supply\
    \ && (!best || value<*best))best=value;\n            return;\n        }\n    \
    \    const auto [u,v,lo,hi]=edges[i];\n        for(I x=lo;x<=hi;++x) {\n     \
    \       net[u]+=x;net[v]-=x;\n            self(self,i+1,value+cost(i,x));\n  \
    \          net[u]-=x;net[v]+=x;\n        }\n    };\n    enumerate(enumerate,0,0);\n\
    \    return best;\n}\n\ntemplate<class Cost>\nvoid validate(const std::vector<I>&\
    \ supply,const std::vector<Arc>& edges,\n              Cost cost,const Solution&\
    \ answer) {\n    assert(answer.flow.size()==edges.size());\n    std::vector<Z>\
    \ net(supply.size());\n    Z sum=0;\n    for(int i=0;i<static_cast<int>(edges.size());++i)\
    \ {\n        const auto [u,v,lo,hi]=edges[i];\n        const I x=answer.flow[i];\n\
    \        assert(lo<=x && x<=hi);\n        net[u]+=x;net[v]-=x;\n        sum+=cost(i,x);\n\
    \    }\n    assert(sum==answer.cost);\n    for(int i=0;i<static_cast<int>(supply.size());++i)assert(net[i]==supply[i]);\n\
    }\n\nint main() {\n    const auto zero=[](int,I){return 0;};\n    assert(solve({},\
    \ {}, zero)->cost==0);\n    assert(!solve({1,0}, {}, zero));\n    assert(!solve({1,-1},\
    \ {}, zero));\n    assert(!solve({2,-2}, {{0,1,0,1}}, zero));\n\n    constexpr\
    \ I hi=std::numeric_limits<I>::max(), lo=std::numeric_limits<I>::min();\n    const\
    \ auto negative=[](int,I x){return -x;};\n    auto loop=solve({0},{{0,0,0,hi}},negative);\n\
    \    assert(loop && loop->cost==-Z(hi) && loop->flow==std::vector<I>{hi});\n\n\
    \    const std::vector<I> big{hi/2,-hi/2};\n    const std::vector<Arc> par{{0,1,0,hi},{0,1,0,hi}};\n\
    \    const auto extremal=[&](int i,I x){return i?-x:lo+x;};\n    auto ext=solve(big,par,extremal);\n\
    \    assert(ext && ext->cost==Z(lo)-hi/2 && ext->flow==std::vector<I>({0,hi/2}));\n\
    \    validate(big,par,extremal,*ext);\n\n    // Width and slope both near the\
    \ signed limit, with only two levels.\n    const auto jump=[](int i,I x){return\
    \ (x==0)==(i==0) ? lo : hi;};\n    const std::vector<Arc> one_step{{0,1,0,1},{0,1,0,1}};\n\
    \    auto huge_difference=solve({1,-1},one_step,jump);\n    assert(huge_difference\
    \ && huge_difference->cost==Z(lo)*2);\n\n    std::mt19937 rng(816289);\n    for(int\
    \ t=0;t<2800;++t) {\n        const int n=1+rng()%5,m=rng()%8;\n        std::vector<I>\
    \ supply(n);\n        std::vector<Arc> edges;\n        std::vector<std::vector<I>>\
    \ table;\n        for(int i=0;i<m;++i) {\n            int u=rng()%n,v=rng()%n;\n\
    \            I low=rng()%3, high=low+rng()%5;\n            edges.push_back({u,v,low,high});\n\
    \            I xv=low+rng()%(high-low+1);\n            supply[u]+=xv;supply[v]-=xv;\n\
    \            I value=int(rng()%41)-20, step=int(rng()%51)-25;\n            table.emplace_back(high-low+1);\n\
    \            for(I x=low;x<=high;++x) {\n                table.back()[x-low]=value;\n\
    \                value+=step;\n                step+=rng()%11;\n            }\n\
    \        }\n        if(t%4==0 && n>1) {\n            int u=rng()%n,v=(u+1)%n;\n\
    \            supply[u]+=3;supply[v]-=3;\n        }\n        if(t%23==0)++supply[0];\n\
    \        const auto costs=[&](int id,I x)->I {\n            assert(0<=id && id<m\
    \ && edges[id].lower<=x && x<=edges[id].upper);\n            return table[id][x-edges[id].lower];\n\
    \        };\n        const auto expected=brute(supply,edges,costs);\n        const\
    \ auto got=solve(supply,edges,costs);\n        assert(got.has_value()==expected.has_value());\n\
    \        if(got) {\n            assert(got->cost==*expected);\n            validate(supply,edges,costs,*got);\n\
    \        }\n    }\n\n    try { solve({0},{{0,0,-1,1}},zero); assert(false); }\n\
    \    catch(const std::invalid_argument&) {}\n    try { solve({0},{{0,0,2,1}},zero);\
    \ assert(false); }\n    catch(const std::invalid_argument&) {}\n    try { solve({0},{{0,1,0,1}},zero);\
    \ assert(false); }\n    catch(const std::out_of_range&) {}\n    try { solve({hi,-hi},{{0,1,0,hi}},zero);\
    \ assert(false); }\n    catch(const std::overflow_error&) {}\n    try { solve({0},{{0,0,hi,hi},{0,0,1,1}},zero);\
    \ assert(false); }\n    catch(const std::overflow_error&) {}\n}\n"
  code: "#include \"../fast/optimization/ConvexCostFlow.hpp\"\n#include <cassert>\n\
    #include <random>\n\nusing namespace eez::fast::convex_flow;\nusing I=long long;\n\
    using Z=__int128_t;\n\ntemplate<class Cost>\nstd::optional<Z> brute(const std::vector<I>&\
    \ supply,const std::vector<Arc>& edges,Cost cost) {\n    std::optional<Z> best;\n\
    \    std::vector<I> net(supply.size());\n    auto enumerate=[&](auto&& self,int\
    \ i,Z value)->void {\n        if(i==static_cast<int>(edges.size())) {\n      \
    \      if(net==supply && (!best || value<*best))best=value;\n            return;\n\
    \        }\n        const auto [u,v,lo,hi]=edges[i];\n        for(I x=lo;x<=hi;++x)\
    \ {\n            net[u]+=x;net[v]-=x;\n            self(self,i+1,value+cost(i,x));\n\
    \            net[u]-=x;net[v]+=x;\n        }\n    };\n    enumerate(enumerate,0,0);\n\
    \    return best;\n}\n\ntemplate<class Cost>\nvoid validate(const std::vector<I>&\
    \ supply,const std::vector<Arc>& edges,\n              Cost cost,const Solution&\
    \ answer) {\n    assert(answer.flow.size()==edges.size());\n    std::vector<Z>\
    \ net(supply.size());\n    Z sum=0;\n    for(int i=0;i<static_cast<int>(edges.size());++i)\
    \ {\n        const auto [u,v,lo,hi]=edges[i];\n        const I x=answer.flow[i];\n\
    \        assert(lo<=x && x<=hi);\n        net[u]+=x;net[v]-=x;\n        sum+=cost(i,x);\n\
    \    }\n    assert(sum==answer.cost);\n    for(int i=0;i<static_cast<int>(supply.size());++i)assert(net[i]==supply[i]);\n\
    }\n\nint main() {\n    const auto zero=[](int,I){return 0;};\n    assert(solve({},\
    \ {}, zero)->cost==0);\n    assert(!solve({1,0}, {}, zero));\n    assert(!solve({1,-1},\
    \ {}, zero));\n    assert(!solve({2,-2}, {{0,1,0,1}}, zero));\n\n    constexpr\
    \ I hi=std::numeric_limits<I>::max(), lo=std::numeric_limits<I>::min();\n    const\
    \ auto negative=[](int,I x){return -x;};\n    auto loop=solve({0},{{0,0,0,hi}},negative);\n\
    \    assert(loop && loop->cost==-Z(hi) && loop->flow==std::vector<I>{hi});\n\n\
    \    const std::vector<I> big{hi/2,-hi/2};\n    const std::vector<Arc> par{{0,1,0,hi},{0,1,0,hi}};\n\
    \    const auto extremal=[&](int i,I x){return i?-x:lo+x;};\n    auto ext=solve(big,par,extremal);\n\
    \    assert(ext && ext->cost==Z(lo)-hi/2 && ext->flow==std::vector<I>({0,hi/2}));\n\
    \    validate(big,par,extremal,*ext);\n\n    // Width and slope both near the\
    \ signed limit, with only two levels.\n    const auto jump=[](int i,I x){return\
    \ (x==0)==(i==0) ? lo : hi;};\n    const std::vector<Arc> one_step{{0,1,0,1},{0,1,0,1}};\n\
    \    auto huge_difference=solve({1,-1},one_step,jump);\n    assert(huge_difference\
    \ && huge_difference->cost==Z(lo)*2);\n\n    std::mt19937 rng(816289);\n    for(int\
    \ t=0;t<2800;++t) {\n        const int n=1+rng()%5,m=rng()%8;\n        std::vector<I>\
    \ supply(n);\n        std::vector<Arc> edges;\n        std::vector<std::vector<I>>\
    \ table;\n        for(int i=0;i<m;++i) {\n            int u=rng()%n,v=rng()%n;\n\
    \            I low=rng()%3, high=low+rng()%5;\n            edges.push_back({u,v,low,high});\n\
    \            I xv=low+rng()%(high-low+1);\n            supply[u]+=xv;supply[v]-=xv;\n\
    \            I value=int(rng()%41)-20, step=int(rng()%51)-25;\n            table.emplace_back(high-low+1);\n\
    \            for(I x=low;x<=high;++x) {\n                table.back()[x-low]=value;\n\
    \                value+=step;\n                step+=rng()%11;\n            }\n\
    \        }\n        if(t%4==0 && n>1) {\n            int u=rng()%n,v=(u+1)%n;\n\
    \            supply[u]+=3;supply[v]-=3;\n        }\n        if(t%23==0)++supply[0];\n\
    \        const auto costs=[&](int id,I x)->I {\n            assert(0<=id && id<m\
    \ && edges[id].lower<=x && x<=edges[id].upper);\n            return table[id][x-edges[id].lower];\n\
    \        };\n        const auto expected=brute(supply,edges,costs);\n        const\
    \ auto got=solve(supply,edges,costs);\n        assert(got.has_value()==expected.has_value());\n\
    \        if(got) {\n            assert(got->cost==*expected);\n            validate(supply,edges,costs,*got);\n\
    \        }\n    }\n\n    try { solve({0},{{0,0,-1,1}},zero); assert(false); }\n\
    \    catch(const std::invalid_argument&) {}\n    try { solve({0},{{0,0,2,1}},zero);\
    \ assert(false); }\n    catch(const std::invalid_argument&) {}\n    try { solve({0},{{0,1,0,1}},zero);\
    \ assert(false); }\n    catch(const std::out_of_range&) {}\n    try { solve({hi,-hi},{{0,1,0,hi}},zero);\
    \ assert(false); }\n    catch(const std::overflow_error&) {}\n    try { solve({0},{{0,0,hi,hi},{0,0,1,1}},zero);\
    \ assert(false); }\n    catch(const std::overflow_error&) {}\n}\n"
  dependsOn:
  - fast/optimization/ConvexCostFlow.hpp
  isVerificationFile: false
  path: tests/convex_cost_flow.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/convex_cost_flow.cpp
layout: document
redirect_from:
- /library/tests/convex_cost_flow.cpp
- /library/tests/convex_cost_flow.cpp.html
title: tests/convex_cost_flow.cpp
---
