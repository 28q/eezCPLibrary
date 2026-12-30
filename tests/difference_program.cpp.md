---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/optimization/ConvexCostFlow.hpp
    title: "\u96E2\u6563\u51F8\u8CBB\u7528\u306E\u6700\u5C0F\u8CBB\u7528\u6D41"
  - icon: ':heavy_check_mark:'
    path: fast/optimization/DifferenceProgram.hpp
    title: "\u6574\u6570\u5DEE\u5206\u5236\u7D04\u3068\u8D85\u904E\u30DA\u30CA\u30EB\
      \u30C6\u30A3\u4ED8\u304D\u7DDA\u5F62\u76EE\u7684\u6700\u5C0F\u5316"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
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
    }\n} // namespace eez::fast::difference_program\n#line 2 \"tests/difference_program.cpp\"\
    \n#include <cassert>\n#include <climits>\n#include <random>\n\nnamespace P=eez::fast::difference_program;\n\
    using W=P::Wide;using I=long long;using Edges=std::vector<P::Constraint>;\ntemplate<class\
    \ X> static std::optional<W> primal(const std::vector<I>& c,const Edges& e,const\
    \ std::vector<X>& x){\n    W z=0;\n    for(std::size_t i=0;i<c.size();++i)z+=W(c[i])*x[i];\n\
    \    for(auto [u,v,b,p]:e){\n        W d=W(x[v])-x[u]-b;\n        if(d>0){if(!p)return\
    \ {};z+=W(*p)*d;}\n    }\n    return z;\n}\nstatic P::Result verify(const std::vector<I>&\
    \ c,const Edges& e){\n    auto a=P::solve(c,e);\n    if(a.status==P::Status::optimal){\n\
    \        assert(a.x.size()==c.size()&&a.dual.size()==e.size()&&a.cycle.empty()&&a.ray.empty());\n\
    \        assert(primal(c,e,a.x)==a.objective);\n        std::vector<W> net(c.size());W\
    \ z=0;\n        for(std::size_t j=0;j<e.size();++j){\n            auto [u,v,b,p]=e[j];I\
    \ f=a.dual[j];\n            assert(f>=0&&(!p||f<=*p));\n            net[u]+=f;net[v]-=f;z-=W(f)*b;\n\
    \        }\n        for(std::size_t i=0;i<c.size();++i)assert(net[i]==c[i]);\n\
    \        assert(z==a.objective);\n    }else if(a.status==P::Status::infeasible){\n\
    \        assert(a.x.empty()&&!a.cycle.empty());\n        W b=0;\n        for(std::size_t\
    \ j=0;j<a.cycle.size();++j){\n            auto& x=e[a.cycle[j]];auto& y=e[a.cycle[(j+1)%a.cycle.size()]];\n\
    \            assert(!x.penalty&&x.to==y.from);\n            b+=x.bound;\n    \
    \    }\n        assert(b<0);\n    }else{\n        assert(a.x.size()==c.size()&&a.ray.size()==c.size()&&primal(c,e,a.x));\n\
    \        Edges homogeneous=e;\n        for(auto& z:homogeneous)z.bound=0;\n  \
    \      auto rate=primal(c,homogeneous,a.ray);\n        assert(rate&&*rate<0);\n\
    \    }\n    return a;\n}\ntemplate<class E,class C> static void rejects(C f){try{f();}catch(const\
    \ E&){return;}assert(false);}\nint main(){\n    std::mt19937 rng(882197);\n  \
    \  for(int t=0;t<750;++t){\n        int n=1+int(rng()%6);std::vector<I> c(n);\n\
    \        Edges e;\n        for(int i=1;i<n;++i){\n            c[i]=int(rng()%17)-8;c[0]-=c[i];\n\
    \            e.push_back({0,i,2});e.push_back({i,0,2});\n        }\n        for(int\
    \ j=0;j<9;++j){\n            int u=int(rng()%n),v=int(rng()%n),b=int(rng()%7)-3;\n\
    \            e.push_back({u,v,b,j%3==0?std::nullopt:std::optional<I>(rng()%9)});\n\
    \        }\n        std::optional<W> best;std::vector<I> x(n);\n        auto dfs=[&](auto&&\
    \ self,int i)->void{\n            if(i==n){auto a=primal(c,e,x);if(a&&(!best||*a<*best))best=a;return;}\n\
    \            for(int v=-2;v<=2;++v){x[i]=v;self(self,i+1);}\n        };\n    \
    \    dfs(dfs,1);\n        auto a=verify(c,e);\n        if(best)assert(a.status==P::Status::optimal&&a.objective==*best);\n\
    \        else assert(a.status==P::Status::infeasible);\n    }\n    assert(verify({},{}).status==P::Status::optimal);\n\
    \    assert(verify({1},{}).status==P::Status::unbounded);\n    assert(verify({0},{{0,0,-1}}).status==P::Status::infeasible);\n\
    \    assert(verify({1,-1},{{0,1,5,0}}).status==P::Status::unbounded);\n    assert(verify({1,-1},{{0,1,7}}).objective==-7);\n\
    \    assert(verify({0},{{0,0,-LLONG_MAX,0}}).objective==0);\n    rejects<std::invalid_argument>([]{P::solve({0},{{0,0,0,-1}});});\n\
    \    rejects<std::out_of_range>([]{P::solve({0},{{1,0,0,0}});});\n    rejects<std::overflow_error>([]{P::solve({LLONG_MIN},{});});\n\
    \    rejects<std::overflow_error>([]{P::solve({1,-1},{{0,1,LLONG_MAX,2}});});\n\
    }\n"
  code: "#include \"../fast/optimization/DifferenceProgram.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <random>\n\nnamespace P=eez::fast::difference_program;\n\
    using W=P::Wide;using I=long long;using Edges=std::vector<P::Constraint>;\ntemplate<class\
    \ X> static std::optional<W> primal(const std::vector<I>& c,const Edges& e,const\
    \ std::vector<X>& x){\n    W z=0;\n    for(std::size_t i=0;i<c.size();++i)z+=W(c[i])*x[i];\n\
    \    for(auto [u,v,b,p]:e){\n        W d=W(x[v])-x[u]-b;\n        if(d>0){if(!p)return\
    \ {};z+=W(*p)*d;}\n    }\n    return z;\n}\nstatic P::Result verify(const std::vector<I>&\
    \ c,const Edges& e){\n    auto a=P::solve(c,e);\n    if(a.status==P::Status::optimal){\n\
    \        assert(a.x.size()==c.size()&&a.dual.size()==e.size()&&a.cycle.empty()&&a.ray.empty());\n\
    \        assert(primal(c,e,a.x)==a.objective);\n        std::vector<W> net(c.size());W\
    \ z=0;\n        for(std::size_t j=0;j<e.size();++j){\n            auto [u,v,b,p]=e[j];I\
    \ f=a.dual[j];\n            assert(f>=0&&(!p||f<=*p));\n            net[u]+=f;net[v]-=f;z-=W(f)*b;\n\
    \        }\n        for(std::size_t i=0;i<c.size();++i)assert(net[i]==c[i]);\n\
    \        assert(z==a.objective);\n    }else if(a.status==P::Status::infeasible){\n\
    \        assert(a.x.empty()&&!a.cycle.empty());\n        W b=0;\n        for(std::size_t\
    \ j=0;j<a.cycle.size();++j){\n            auto& x=e[a.cycle[j]];auto& y=e[a.cycle[(j+1)%a.cycle.size()]];\n\
    \            assert(!x.penalty&&x.to==y.from);\n            b+=x.bound;\n    \
    \    }\n        assert(b<0);\n    }else{\n        assert(a.x.size()==c.size()&&a.ray.size()==c.size()&&primal(c,e,a.x));\n\
    \        Edges homogeneous=e;\n        for(auto& z:homogeneous)z.bound=0;\n  \
    \      auto rate=primal(c,homogeneous,a.ray);\n        assert(rate&&*rate<0);\n\
    \    }\n    return a;\n}\ntemplate<class E,class C> static void rejects(C f){try{f();}catch(const\
    \ E&){return;}assert(false);}\nint main(){\n    std::mt19937 rng(882197);\n  \
    \  for(int t=0;t<750;++t){\n        int n=1+int(rng()%6);std::vector<I> c(n);\n\
    \        Edges e;\n        for(int i=1;i<n;++i){\n            c[i]=int(rng()%17)-8;c[0]-=c[i];\n\
    \            e.push_back({0,i,2});e.push_back({i,0,2});\n        }\n        for(int\
    \ j=0;j<9;++j){\n            int u=int(rng()%n),v=int(rng()%n),b=int(rng()%7)-3;\n\
    \            e.push_back({u,v,b,j%3==0?std::nullopt:std::optional<I>(rng()%9)});\n\
    \        }\n        std::optional<W> best;std::vector<I> x(n);\n        auto dfs=[&](auto&&\
    \ self,int i)->void{\n            if(i==n){auto a=primal(c,e,x);if(a&&(!best||*a<*best))best=a;return;}\n\
    \            for(int v=-2;v<=2;++v){x[i]=v;self(self,i+1);}\n        };\n    \
    \    dfs(dfs,1);\n        auto a=verify(c,e);\n        if(best)assert(a.status==P::Status::optimal&&a.objective==*best);\n\
    \        else assert(a.status==P::Status::infeasible);\n    }\n    assert(verify({},{}).status==P::Status::optimal);\n\
    \    assert(verify({1},{}).status==P::Status::unbounded);\n    assert(verify({0},{{0,0,-1}}).status==P::Status::infeasible);\n\
    \    assert(verify({1,-1},{{0,1,5,0}}).status==P::Status::unbounded);\n    assert(verify({1,-1},{{0,1,7}}).objective==-7);\n\
    \    assert(verify({0},{{0,0,-LLONG_MAX,0}}).objective==0);\n    rejects<std::invalid_argument>([]{P::solve({0},{{0,0,0,-1}});});\n\
    \    rejects<std::out_of_range>([]{P::solve({0},{{1,0,0,0}});});\n    rejects<std::overflow_error>([]{P::solve({LLONG_MIN},{});});\n\
    \    rejects<std::overflow_error>([]{P::solve({1,-1},{{0,1,LLONG_MAX,2}});});\n\
    }\n"
  dependsOn:
  - fast/optimization/DifferenceProgram.hpp
  - fast/optimization/ConvexCostFlow.hpp
  isVerificationFile: false
  path: tests/difference_program.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/difference_program.cpp
layout: document
redirect_from:
- /library/tests/difference_program.cpp
- /library/tests/difference_program.cpp.html
title: tests/difference_program.cpp
---
