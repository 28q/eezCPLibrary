---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/optimization/ConvexCostFlow.hpp
    title: "\u96E2\u6563\u51F8\u8CBB\u7528\u306E\u6700\u5C0F\u8CBB\u7528\u6D41"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/difference_program.cpp
    title: tests/difference_program.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-min-cost-b-flow-difference-program.test.cpp
    title: verify/verify-yosupo-graph/yosupo-min-cost-b-flow-difference-program.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/fast/optimization/DifferenceProgram.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/DifferenceProgram.hpp
  bundledCode: "#line 2 \"fast/optimization/DifferenceProgram.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/DifferenceProgram.hpp.html\n\
    #line 2 \"fast/optimization/ConvexCostFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/optimization/ConvexCostFlow.hpp.html\n\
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
    #line 12 \"fast/optimization/DifferenceProgram.hpp\"\n\nnamespace eez::fast::difference_program\
    \ {\nusing Wide = __int128_t;\nstruct Constraint {\n    int from, to;\n    long\
    \ long bound;\n    std::optional<long long> penalty = std::nullopt;\n};\nenum\
    \ class Status { optimal, infeasible, unbounded };\nstruct Result {\n    Status\
    \ status;\n    Wide objective;\n    std::vector<Wide> x;\n    std::vector<long\
    \ long> dual;\n    std::vector<int> cycle, ray;\n};\n\nnamespace detail {\nstruct\
    \ Edge { int u,v,id; Wide cost; };\ninline Wide magnitude(Wide z) { return z <\
    \ 0 ? -z : z; }\n\n// Distances from a virtual zero-cost source are feasible potentials\
    \ unless\n// the hard constraints (or supplied residual graph) contain a negative\
    \ cycle.\ninline std::vector<int> potentials(std::vector<Wide>& x,const std::vector<Edge>&\
    \ g) {\n    const int n = int(x.size());\n    std::fill(x.begin(),x.end(),0);\n\
    \    std::vector<int> pred(n);\n    int changed = -1;\n    for (int round = 0;\
    \ round < n; ++round) {\n        changed = -1;\n        for (int j = 0; j < int(g.size());\
    \ ++j) {\n            const auto& e = g[j];\n            if (x[e.u]+e.cost < x[e.v])\
    \ {\n                x[e.v] = x[e.u]+e.cost;\n                pred[e.v] = j;\n\
    \                changed = e.v;\n            }\n        }\n        if (changed\
    \ < 0) return {};\n    }\n    if (changed < 0) return {};\n    for (int i = 0;\
    \ i < n; ++i) changed = g[pred[changed]].u;\n    std::vector<int> cycle;\n   \
    \ int u = changed;\n    do {\n        const auto& e = g[pred[u]];\n        cycle.push_back(e.id);\n\
    \        u = e.u;\n    } while (u != changed);\n    std::reverse(cycle.begin(),cycle.end());\n\
    \    return cycle;\n}\n\n// A minimum artificial shipment leaves a residual source\
    \ shore whose\n// required net outflow strictly exceeds its outgoing capacity.\n\
    inline std::vector<int> recession(std::vector<long long> supply,\n           \
    \                      std::vector<convex_flow::Arc> edges) {\n    int n = int(supply.size()),\
    \ m = int(edges.size());\n    for (int v = 0; v < n; ++v) {\n        if (supply[v]\
    \ > 0) edges.push_back({v,n,0,supply[v]});\n        if (supply[v] < 0) edges.push_back({n,v,0,-supply[v]});\n\
    \    }\n    supply.push_back(0);\n    auto aux = convex_flow::solve(supply,edges,[&](int\
    \ j,long long f) {\n        return j < m ? 0LL : f;\n    });\n    if (!aux) throw\
    \ std::logic_error(\"missing artificial shipment\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (int j = 0; j < m; ++j) {\n        const auto& e = edges[j];\n\
    \        if (aux->flow[j] < e.upper) adj[e.from].push_back(e.to);\n        if\
    \ (aux->flow[j] > 0) adj[e.to].push_back(e.from);\n    }\n    std::vector<int>\
    \ ray(n), queue;\n    for (int j = m; j < int(edges.size()); ++j) {\n        if\
    \ (edges[j].to == n && aux->flow[j] > 0) {\n            queue.push_back(edges[j].from);\n\
    \            ray[edges[j].from] = -1;\n        }\n    }\n    for (std::size_t\
    \ i = 0; i < queue.size(); ++i)\n        for (int v : adj[queue[i]]) if (ray[v]\
    \ == 0) {\n            ray[v] = -1;\n            queue.push_back(v);\n       \
    \ }\n    return ray;\n}\n} // namespace detail\n\n// Minimize cost*x over free\
    \ integer variables. A hard arc enforces\n// x[to]-x[from] <= bound; a soft arc\
    \ adds penalty*max(0,violation).\ninline Result solve(const std::vector<long long>&\
    \ cost,\n                    const std::vector<Constraint>& constraints) {\n \
    \   constexpr std::size_t limit = 1u<<22;\n    if (cost.size() > limit || constraints.size()\
    \ > limit-cost.size())\n        throw std::length_error(\"instance too large\"\
    );\n    int n = int(cost.size()), m = int(constraints.size());\n    Wide sum =\
    \ 0, norm = 0, h = 0, largest = 0;\n    for (long long z : cost) {\n        sum\
    \ += z;\n        norm += detail::magnitude(z);\n        if (z > 0) h += z;\n \
    \   }\n    for (const auto& e : constraints) {\n        if (e.from < 0 || e.from\
    \ >= n || e.to < 0 || e.to >= n)\n            throw std::out_of_range(\"invalid\
    \ endpoint\");\n        if (e.penalty) {\n            if (*e.penalty < 0) throw\
    \ std::invalid_argument(\"negative penalty\");\n            h += *e.penalty;\n\
    \        }\n        largest = std::max(largest,detail::magnitude(e.bound));\n\
    \    }\n    constexpr Wide max64 = std::numeric_limits<long long>::max();\n  \
    \  if (norm > max64 || h > max64 || h*largest >= (Wide(1)<<96))\n        throw\
    \ std::overflow_error(\"coefficient budget exceeded\");\n    std::vector<detail::Edge>\
    \ residual;\n    std::vector<convex_flow::Arc> edges;\n    for (int j = 0; j <\
    \ m; ++j) {\n        const auto& e = constraints[j];\n        long long cap =\
    \ e.penalty.value_or(static_cast<long long>(h));\n        if (detail::magnitude(e.bound)*cap\
    \ > max64)\n            throw std::overflow_error(\"arc cost budget exceeded\"\
    );\n        edges.push_back({e.from,e.to,0,cap});\n        if (!e.penalty) residual.push_back({e.from,e.to,j,e.bound});\n\
    \    }\n\n    std::vector<Wide> x(n);\n    auto cycle = detail::potentials(x,residual);\n\
    \    if (!cycle.empty()) return {Status::infeasible,0,{},{},std::move(cycle),{}};\n\
    \    if (sum != 0)\n        return {Status::unbounded,0,std::move(x),{},{},std::vector<int>(n,sum\
    \ > 0 ? -1 : 1)};\n\n    // Dual: supply is cost, per-unit arc price is bound.\
    \ Hard arcs are\n    // theoretically unbounded; after deleting nonnegative hard-only\n\
    \    // cycles, supply plus all soft capacities bounds each remaining flow.\n\
    \    auto dual = convex_flow::solve(cost,edges,[&](int j,long long f) {\n    \
    \    return constraints[j].bound*f;\n    });\n    if (!dual)\n        return {Status::unbounded,0,std::move(x),{},{},detail::recession(cost,edges)};\n\
    \n    for (int j = 0; j < m; ++j) {\n        const auto& e = constraints[j];\n\
    \        if (e.penalty && dual->flow[j] < *e.penalty)\n            residual.push_back({e.from,e.to,j,e.bound});\n\
    \        if (dual->flow[j] > 0)\n            residual.push_back({e.to,e.from,j,-Wide(e.bound)});\n\
    \    }\n    // All hard forward arcs stay in this graph, even when the auxiliary\n\
    \    // capacity was reached. Any negative cycle would improve the uncapped\n\
    \    // optimum and then compress to a strictly better capped solution.\n    if\
    \ (!detail::potentials(x,residual).empty())\n        throw std::logic_error(\"\
    negative optimal residual cycle\");\n    return {Status::optimal,-dual->cost,std::move(x),std::move(dual->flow),{},{}};\n\
    }\n} // namespace eez::fast::difference_program\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/optimization/DifferenceProgram.hpp\n\
    // https://28q.github.io/eezCPLibrary/fast/optimization/DifferenceProgram.hpp.html\n\
    #include \"ConvexCostFlow.hpp\"\n#include <algorithm>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <limits>\n#include <optional>\n#include <stdexcept>\n#include\
    \ <utility>\n#include <vector>\n\nnamespace eez::fast::difference_program {\n\
    using Wide = __int128_t;\nstruct Constraint {\n    int from, to;\n    long long\
    \ bound;\n    std::optional<long long> penalty = std::nullopt;\n};\nenum class\
    \ Status { optimal, infeasible, unbounded };\nstruct Result {\n    Status status;\n\
    \    Wide objective;\n    std::vector<Wide> x;\n    std::vector<long long> dual;\n\
    \    std::vector<int> cycle, ray;\n};\n\nnamespace detail {\nstruct Edge { int\
    \ u,v,id; Wide cost; };\ninline Wide magnitude(Wide z) { return z < 0 ? -z : z;\
    \ }\n\n// Distances from a virtual zero-cost source are feasible potentials unless\n\
    // the hard constraints (or supplied residual graph) contain a negative cycle.\n\
    inline std::vector<int> potentials(std::vector<Wide>& x,const std::vector<Edge>&\
    \ g) {\n    const int n = int(x.size());\n    std::fill(x.begin(),x.end(),0);\n\
    \    std::vector<int> pred(n);\n    int changed = -1;\n    for (int round = 0;\
    \ round < n; ++round) {\n        changed = -1;\n        for (int j = 0; j < int(g.size());\
    \ ++j) {\n            const auto& e = g[j];\n            if (x[e.u]+e.cost < x[e.v])\
    \ {\n                x[e.v] = x[e.u]+e.cost;\n                pred[e.v] = j;\n\
    \                changed = e.v;\n            }\n        }\n        if (changed\
    \ < 0) return {};\n    }\n    if (changed < 0) return {};\n    for (int i = 0;\
    \ i < n; ++i) changed = g[pred[changed]].u;\n    std::vector<int> cycle;\n   \
    \ int u = changed;\n    do {\n        const auto& e = g[pred[u]];\n        cycle.push_back(e.id);\n\
    \        u = e.u;\n    } while (u != changed);\n    std::reverse(cycle.begin(),cycle.end());\n\
    \    return cycle;\n}\n\n// A minimum artificial shipment leaves a residual source\
    \ shore whose\n// required net outflow strictly exceeds its outgoing capacity.\n\
    inline std::vector<int> recession(std::vector<long long> supply,\n           \
    \                      std::vector<convex_flow::Arc> edges) {\n    int n = int(supply.size()),\
    \ m = int(edges.size());\n    for (int v = 0; v < n; ++v) {\n        if (supply[v]\
    \ > 0) edges.push_back({v,n,0,supply[v]});\n        if (supply[v] < 0) edges.push_back({n,v,0,-supply[v]});\n\
    \    }\n    supply.push_back(0);\n    auto aux = convex_flow::solve(supply,edges,[&](int\
    \ j,long long f) {\n        return j < m ? 0LL : f;\n    });\n    if (!aux) throw\
    \ std::logic_error(\"missing artificial shipment\");\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (int j = 0; j < m; ++j) {\n        const auto& e = edges[j];\n\
    \        if (aux->flow[j] < e.upper) adj[e.from].push_back(e.to);\n        if\
    \ (aux->flow[j] > 0) adj[e.to].push_back(e.from);\n    }\n    std::vector<int>\
    \ ray(n), queue;\n    for (int j = m; j < int(edges.size()); ++j) {\n        if\
    \ (edges[j].to == n && aux->flow[j] > 0) {\n            queue.push_back(edges[j].from);\n\
    \            ray[edges[j].from] = -1;\n        }\n    }\n    for (std::size_t\
    \ i = 0; i < queue.size(); ++i)\n        for (int v : adj[queue[i]]) if (ray[v]\
    \ == 0) {\n            ray[v] = -1;\n            queue.push_back(v);\n       \
    \ }\n    return ray;\n}\n} // namespace detail\n\n// Minimize cost*x over free\
    \ integer variables. A hard arc enforces\n// x[to]-x[from] <= bound; a soft arc\
    \ adds penalty*max(0,violation).\ninline Result solve(const std::vector<long long>&\
    \ cost,\n                    const std::vector<Constraint>& constraints) {\n \
    \   constexpr std::size_t limit = 1u<<22;\n    if (cost.size() > limit || constraints.size()\
    \ > limit-cost.size())\n        throw std::length_error(\"instance too large\"\
    );\n    int n = int(cost.size()), m = int(constraints.size());\n    Wide sum =\
    \ 0, norm = 0, h = 0, largest = 0;\n    for (long long z : cost) {\n        sum\
    \ += z;\n        norm += detail::magnitude(z);\n        if (z > 0) h += z;\n \
    \   }\n    for (const auto& e : constraints) {\n        if (e.from < 0 || e.from\
    \ >= n || e.to < 0 || e.to >= n)\n            throw std::out_of_range(\"invalid\
    \ endpoint\");\n        if (e.penalty) {\n            if (*e.penalty < 0) throw\
    \ std::invalid_argument(\"negative penalty\");\n            h += *e.penalty;\n\
    \        }\n        largest = std::max(largest,detail::magnitude(e.bound));\n\
    \    }\n    constexpr Wide max64 = std::numeric_limits<long long>::max();\n  \
    \  if (norm > max64 || h > max64 || h*largest >= (Wide(1)<<96))\n        throw\
    \ std::overflow_error(\"coefficient budget exceeded\");\n    std::vector<detail::Edge>\
    \ residual;\n    std::vector<convex_flow::Arc> edges;\n    for (int j = 0; j <\
    \ m; ++j) {\n        const auto& e = constraints[j];\n        long long cap =\
    \ e.penalty.value_or(static_cast<long long>(h));\n        if (detail::magnitude(e.bound)*cap\
    \ > max64)\n            throw std::overflow_error(\"arc cost budget exceeded\"\
    );\n        edges.push_back({e.from,e.to,0,cap});\n        if (!e.penalty) residual.push_back({e.from,e.to,j,e.bound});\n\
    \    }\n\n    std::vector<Wide> x(n);\n    auto cycle = detail::potentials(x,residual);\n\
    \    if (!cycle.empty()) return {Status::infeasible,0,{},{},std::move(cycle),{}};\n\
    \    if (sum != 0)\n        return {Status::unbounded,0,std::move(x),{},{},std::vector<int>(n,sum\
    \ > 0 ? -1 : 1)};\n\n    // Dual: supply is cost, per-unit arc price is bound.\
    \ Hard arcs are\n    // theoretically unbounded; after deleting nonnegative hard-only\n\
    \    // cycles, supply plus all soft capacities bounds each remaining flow.\n\
    \    auto dual = convex_flow::solve(cost,edges,[&](int j,long long f) {\n    \
    \    return constraints[j].bound*f;\n    });\n    if (!dual)\n        return {Status::unbounded,0,std::move(x),{},{},detail::recession(cost,edges)};\n\
    \n    for (int j = 0; j < m; ++j) {\n        const auto& e = constraints[j];\n\
    \        if (e.penalty && dual->flow[j] < *e.penalty)\n            residual.push_back({e.from,e.to,j,e.bound});\n\
    \        if (dual->flow[j] > 0)\n            residual.push_back({e.to,e.from,j,-Wide(e.bound)});\n\
    \    }\n    // All hard forward arcs stay in this graph, even when the auxiliary\n\
    \    // capacity was reached. Any negative cycle would improve the uncapped\n\
    \    // optimum and then compress to a strictly better capped solution.\n    if\
    \ (!detail::potentials(x,residual).empty())\n        throw std::logic_error(\"\
    negative optimal residual cycle\");\n    return {Status::optimal,-dual->cost,std::move(x),std::move(dual->flow),{},{}};\n\
    }\n} // namespace eez::fast::difference_program\n"
  dependsOn:
  - fast/optimization/ConvexCostFlow.hpp
  isVerificationFile: false
  path: fast/optimization/DifferenceProgram.hpp
  requiredBy:
  - tests/difference_program.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-min-cost-b-flow-difference-program.test.cpp
documentation_of: fast/optimization/DifferenceProgram.hpp
layout: document
title: "\u6574\u6570\u5DEE\u5206\u5236\u7D04\u3068\u8D85\u904E\u30DA\u30CA\u30EB\u30C6\
  \u30A3\u4ED8\u304D\u7DDA\u5F62\u76EE\u7684\u6700\u5C0F\u5316"
---

自由な整数変数 `x[v]` について、硬い差分制約を満たしながら
線形目的と、柔らかい差分制約の違反ペナルティの和を最小化する。
最適解のほか、解なしと下に非有界を区別し、それぞれの証人を返す。

`Constraint{u,v,b,p}` は、`p` が空なら `x[v]-x[u] <= b`、
非負の値なら目的に `p*max(0,x[v]-x[u]-b)` を加える。
相対的な原点が必要なら頂点0を原点役にし、上下限を
`x[v]-x[0]` に対して指定できる。
係数和が0なら全変数を同じだけ平行移動して `x[0]=0` にしても
目的・制約は変わらない。

## API

`#include "fast/optimization/DifferenceProgram.hpp"`、名前空間は
`eez::fast::difference_program`。
`solve(const std::vector<long long>& cost, const std::vector<Constraint>& constraints)`
は `sum(cost[v]*x[v])` に上記のペナルティを加えた目的を最小化する。
頂点は0始まり、制約IDは入力順。重複制約や自己差分も使える。

- `Status::optimal`: `objective` が最小値、`x` が最適な整数点、
  `dual[j]` が制約 `j` の非負の双対流量。
  柔らかい制約では `dual[j] <= p`、頂点で「流出−流入」が
  `cost[v]`。双対の下界 `-sum(b[j]*dual[j])` は目的と一致する。
- `Status::infeasible`: `cycle` は硬い制約だけを辿る有向サイクルの
  制約ID列。境界値の和は負なので、各差分を足して矛盾が分かる。
- `Status::unbounded`: `x` は一つの実行可能点。
  `ray` は整数方向で、`x+t*ray` は全ての整数 `t>=0` で実行可能、
  目的は下へ発散する。線形項と柔らかい制約の正方向の漸近ペナルティを
  合わせた方向微分は負。
- 結果の `objective` と `x` は `Wide = __int128_t`。
  最適でない場合の `objective` は0で、最小値を表さない。
  使用しない証人の配列は空。

頂点・制約数の和が `2^22` を超えると `std::length_error`。
頂点番号が範囲外なら `std::out_of_range`、負のペナルティは
`std::invalid_argument`。係数が次節の上限を超える場合は
`std::overflow_error`。

```cpp
#include "fast/optimization/DifferenceProgram.hpp"
#include <cassert>
#include <vector>

int main() {
    using namespace eez::fast::difference_program;
    // 差をできるだけ大きくしたいが7を超える差は不可。
    const std::vector<Constraint> hard{ {0,1,7} };
    auto a = solve({1,-1},hard);
    assert(a.status == Status::optimal && a.objective == -7);
    assert(a.x[1]-a.x[0] == 7 && a.dual[0] == 1);
    // 硬い制約なしなら右方向へ無限に改善できる。
    assert(solve({1,-1},{}).status == Status::unbounded);
}
```

## 仕組みと証明

先に硬い制約だけを辺重みとした Bellman–Ford を仮想始点付きで実行する。
負閉路があれば解なし。なければ距離が実行可能な整数点になる。
線形係数の総和が0でなければ、全変数の平行移動だけで下に非有界。

各制約に非負の流量を置くと、頂点の収支は `cost[v]`、
辺の単位費用は `b`。柔らかい制約の流量上限はペナルティ `p`。
この最小費用流の費用の符号を反転すると元の問題の下界になる。
硬い辺は本来上限がないが、硬い辺だけのサイクルは非負費用なので
流量から除去できる。残る流量を供給から需要へのパスと、
柔らかい辺を少なくとも一つ使うサイクルに分解すると、
各辺の流量を `H=sum(max(cost[v],0)) + sum(soft penalty)` 以下にできる。

双対流が可能なら [ConvexCostFlow](https://28q.github.io/eezCPLibrary/fast/optimization/ConvexCostFlow.hpp.html) で最小費用を求める。
残余辺の距離から元の整数点を復元する。正流量の逆向き残余辺は
硬い制約で等号を、柔らかい制約では違反方向に対応する流量条件を課す。
硬い辺は人工上限に達しても順方向残余辺を残す。
そこで改善できるなら、本来の流量をまた `H` 以下に圧縮でき、
最小費用に反するからである。残余制約に従う整数点では
元の目的と双対下界が一致する。

双対の収支を満たせない場合は、不足を補助頂点でつなぎ、
人工流量を最小化してから、残余到達集合 `S` を求める。
`S` では供給が出る辺の容量の和を厳密に上回り、硬い辺は外へ出ない。
`S` の変数だけ −1 の方向に動かすと、線形項の減少が
新たな違反ペナルティより大きく、負の方向微分を得る。

## 数値上限と計算量

`H` は上記、`B=max |bound|`。以下を要求する。

- `sum |cost[v]| <= LLONG_MAX`、`H <= LLONG_MAX`、`H*B < 2^96`。
- 各制約の `|bound| * capacity <= LLONG_MAX`。
  `capacity` は硬辺なら `H`、柔辺なら `p`。従って費用コールバックの
  積を符号付き64ビットで評価できる。入力の絶対値は128ビットで調べる。

残余グラフの費用は `bound` またはその符号反転。
Bellman–Ford の途中でも緩和数は `O(nm)`、費用の絶対値は高々
`2^63` であり、距離は128ビットに収まる。
最適な残余グラフでの最短単純路は `O(n)` 辺なので、
上記 `H*B` の制約により目的評価も128ビットに収まる。

時間は `O(nm + (n+m)² log(n+m) log H)`、
領域 `O(n+m)`。定数回のフローと距離計算を含む。
この上界からも、大規模で構造が単純なら専用解が適する。

## 実測

Linux GCC 14.2、C++20、`-O3 -mno-avx -mno-avx2`、3シード中央値。
全ての実行結果に対し、双対値の一致、負閉路、または負の方向微分を
プログラム本体とは別に検証した。

| 入力 | 本実装 | 独立な比較 |
| --- | ---: | --- |
| 小さい整数箱、5頂点39制約×100件 | 1.89 ms | 全列挙6.15 ms、全最適値一致 |
| 下からの差分制約のみのDAG、1,200頂点×3件 | 0.971 s | 専用トポロジカルDP 0.136 ms |
| 原点を共有する独立ペナルティ、2,000頂点×3件 | 2.21 s | 変数ごとの列挙0.921 ms |
| 結合した混合制約、300頂点×6件 | 0.181 s | 証人照合のみ |
| 同、4,000頂点35,994制約×1件 | 5.75 s（約9 MiB） | 証人照合のみ |

DAGや分離可能な式にこの汎用フローを使う理由は薄い。
混合制約の中規模向けで、上限近くの実行時間を保証しない。

Library Checker の `min_cost_b_flow` を、下限流を先に固定して
収支と上限をずらし、柔らかい差分制約の双対にするアダプターを用意した。
公式生成57ケースをローカル公式チェッカーで確認。
一般の硬い制約・非有界証人は別途検証し、オンライン提出はしていない。
