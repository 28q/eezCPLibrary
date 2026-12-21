---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/FloydWarshall.hpp
    title: "\u5168\u70B9\u5BFE\u6700\u77ED\u8DEF\u30FB\u8CA0\u9589\u8DEF\u5224\u5B9A"
  - icon: ':warning:'
    path: daily/graph/RequiredEdgeWalk.hpp
    title: "\u6307\u5B9A\u8FBA\u3092\u901A\u308B\u6700\u77ED\u6B69\u9053 (RequiredEdgeWalk)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/RequiredEdgeWalk.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/RequiredEdgeWalk.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\nstruct RequiredWalkEdge {\n    int from, to;\n    long long cost;\n   \
    \ bool reversible = false; // Reverse traversal has the same cost.\n};\nstruct\
    \ RequiredWalkStep { std::size_t index; bool reversed; };\nstruct RequiredEdgeWalk\
    \ { long long cost; std::vector<RequiredWalkStep> service; };\n\n// distance(u,v)\
    \ returns an optional nonnegative shortest-walk cost (or nullopt).\n// Each request\
    \ must be serviced by a distinct traversal, even for repeated requests.\ntemplate<class\
    \ Distance>\nstd::optional<RequiredEdgeWalk> minimum_required_edge_walk(\n   \
    \ int source, int target, std::span<const RequiredWalkEdge> required, Distance\
    \ distance) {\n    using U = unsigned long long;\n    constexpr U large = static_cast<U>(std::numeric_limits<long\
    \ long>::max()) + 1;\n    constexpr U none = std::numeric_limits<U>::max();\n\
    \    auto add = [](U a, U b) -> U {\n        if (a == none || b == none) return\
    \ none;\n        return b >= large - a ? large : a + b;\n    };\n    auto link\
    \ = [&](int u,int v) -> U {\n        const std::optional<long long> w = distance(u,v);\n\
    \        if (!w) return none;\n        if (*w < 0) throw std::invalid_argument(\"\
    negative connecting distance\");\n        return static_cast<U>(*w);\n    };\n\
    \    if (required.size() > 16) throw std::length_error(\"at most 16 required edge\
    \ requests\");\n    if (required.empty()) {\n        const auto d = link(source,target);\n\
    \        return d == none ? std::nullopt : std::optional{RequiredEdgeWalk{static_cast<long\
    \ long>(d),{}}};\n    }\n    struct Option { int from, to; U cost; unsigned bit;\
    \ bool reversed; };\n    std::vector<Option> options;\n    for (std::size_t i\
    \ = 0; i < required.size(); ++i) {\n        auto [u,v,w,rev] = required[i];\n\
    \        if (w < 0) throw std::invalid_argument(\"negative required edge cost\"\
    );\n        options.push_back({u,v,static_cast<U>(w),1u<<i,false});\n        if\
    \ (rev && u != v) options.push_back({v,u,static_cast<U>(w),1u<<i,true});\n   \
    \ }\n    const std::size_t q = options.size();\n    std::vector<U> links(q*q,none),\
    \ tail(q);\n    const unsigned full = (1u<<required.size())-1;\n    std::vector<U>\
    \ dp((full+1)*q,none);\n    std::vector<int> prev(dp.size(),-1);\n    for (std::size_t\
    \ i = 0; i < q; ++i) {\n        const auto a = options[i];\n        dp[a.bit*q+i]\
    \ = add(link(source,a.from),a.cost);\n        tail[i] = link(a.to,target);\n \
    \       for (std::size_t j = 0; j < q; ++j) {\n            const auto b = options[j];\n\
    \            if (a.bit != b.bit) links[i*q+j] = add(link(a.to,b.from),b.cost);\n\
    \        }\n    }\n    for (unsigned mask = 1; mask < full; ++mask) for (std::size_t\
    \ i = 0; i < q; ++i) {\n        const U d = dp[mask*q+i];\n        if (d == none)\
    \ continue;\n        for (std::size_t j = 0; j < q; ++j) if (!(mask&options[j].bit))\
    \ {\n            const auto id = (mask|options[j].bit)*q+j;\n            const\
    \ U next = add(d,links[i*q+j]);\n            if (next < dp[id]) { dp[id] = next;\
    \ prev[id] = static_cast<int>(i); }\n        }\n    }\n    U best = none;\n  \
    \  int end = -1;\n    for (std::size_t i = 0; i < q; ++i) {\n        const U cost\
    \ = add(dp[full*q+i],tail[i]);\n        if (cost < best) { best = cost; end =\
    \ static_cast<int>(i); }\n    }\n    if (best == none) return std::nullopt;\n\
    \    if (best == large) throw std::overflow_error(\"minimum required edge walk\
    \ cost overflow\");\n    RequiredEdgeWalk result{static_cast<long long>(best),{}};\n\
    \    for (unsigned mask = full; end >= 0;) {\n        const auto opt = options[end];\n\
    \        std::size_t index = 0;\n        while ((1u<<index) != opt.bit) ++index;\n\
    \        result.service.push_back({index,opt.reversed});\n        const int p\
    \ = prev[mask*q+end];\n        mask ^= opt.bit;\n        end = p;\n    }\n   \
    \ std::reverse(result.service.begin(),result.service.end());\n    return result;\n\
    }\n\n} // namespace eez::daily\n#line 2 \"daily/graph/FloydWarshall.hpp\"\n//\
    \ https://28q.github.io/eezCPLibrary/daily/graph/FloydWarshall.hpp.html\n#line\
    \ 9 \"daily/graph/FloydWarshall.hpp\"\n\nnamespace eez::daily {\n\nclass FloydWarshall\
    \ {\npublic:\n    struct Edge { int from, to; long long cost; };\n    enum class\
    \ State { unreachable, finite, negative_infinity };\n\nprivate:\n    std::vector<std::vector<std::optional<long\
    \ long>>> dist_;\n    std::vector<std::vector<int>> next_;\n    void check(int\
    \ u, int v) const {\n        if (u < 0 || v < 0 || u >= size() || v >= size())\n\
    \            throw std::out_of_range(\"Floyd-Warshall vertex\");\n    }\n    static\
    \ long long add(long long x,long long y) {\n        if ((y > 0 && x > std::numeric_limits<long\
    \ long>::max()-y) ||\n            (y < 0 && x < std::numeric_limits<long long>::min()-y))\n\
    \            throw std::overflow_error(\"Floyd-Warshall distance overflow\");\n\
    \        return x+y;\n    }\n\npublic:\n    FloydWarshall(int n, std::span<const\
    \ Edge> edges) {\n        if (n < 0) throw std::invalid_argument(\"negative graph\
    \ size\");\n        dist_.assign(n, std::vector<std::optional<long long>>(n));\n\
    \        next_.assign(n, std::vector<int>(n,-1));\n        for (int i=0;i<n;++i)\
    \ { dist_[i][i]=0; next_[i][i]=i; }\n        for (auto [u,v,w]:edges) {\n    \
    \        check(u,v);\n            if (!dist_[u][v] || w < *dist_[u][v]) {\n  \
    \              dist_[u][v]=w; next_[u][v]=v;\n            }\n        }\n     \
    \   std::vector<std::vector<int>> adj(n), rev(n);\n        for (int u=0;u<n;++u)\
    \ for (int v=0;v<n;++v) if (u!=v && dist_[u][v]) {\n            adj[u].push_back(v);\
    \ rev[v].push_back(u);\n        }\n        std::vector<int> bad;\n        for\
    \ (int k=0;k<n;++k) {\n            // Do not use a negative closed walk as an\
    \ intermediate pivot:\n            // repeatedly reusing it would amplify distances\
    \ spuriously.\n            if (*dist_[k][k]<0) { bad.push_back(k); continue; }\n\
    \            for (int u=0;u<n;++u) if (dist_[u][k]) {\n                const auto\
    \ a=*dist_[u][k];\n                for (int v=0;v<n;++v) if (dist_[k][v]) {\n\
    \                    auto d=add(a,*dist_[k][v]);\n                    if (!dist_[u][v]\
    \ || d < *dist_[u][v]) {\n                        dist_[u][v]=d; next_[u][v]=next_[u][k];\n\
    \                    }\n                }\n            }\n        }\n        const\
    \ auto reachable=[&](int s,const auto& g) {\n            std::vector<bool> seen(n);\n\
    \            std::vector<int> queue{s};\n            seen[s]=true;\n         \
    \   for (std::size_t i=0;i<queue.size();++i)\n                for (int v:g[queue[i]])\
    \ if (!seen[v]) {\n                    seen[v]=true; queue.push_back(v);\n   \
    \             }\n            return seen;\n        };\n        for (int k:bad)\
    \ {\n            auto from=reachable(k,adj), to=reachable(k,rev);\n          \
    \  for (int u=0;u<n;++u) if (to[u])\n                for (int v=0;v<n;++v) if\
    \ (from[v]) next_[u][v]=-2;\n        }\n    }\n\n    int size() const { return\
    \ int(dist_.size()); }\n\n    State state(int u,int v) const {\n        check(u,v);\n\
    \        return next_[u][v]==-2 ? State::negative_infinity :\n               next_[u][v]==-1\
    \ ? State::unreachable : State::finite;\n    }\n\n    std::optional<long long>\
    \ distance(int u,int v) const {\n        return state(u,v)==State::finite ? dist_[u][v]\
    \ : std::nullopt;\n    }\n\n    std::vector<int> path(int u,int v) const {\n \
    \       if (state(u,v)!=State::finite) return {};\n        std::vector<int> p{u};\n\
    \        while (u!=v) { u=next_[u][v]; p.push_back(u); }\n        return p;\n\
    \    }\n};\n\n} // namespace eez::daily\n#line 3 \"tests/daily_required_edge_walk.cpp\"\
    \n#include <cassert>\n#include <functional>\n#include <queue>\n#include <random>\n\
    #include <sstream>\n#include <tuple>\n\nusing namespace eez::daily;\nstatic void\
    \ sample(const char* input, const std::vector<long long>& expect) {\n    std::istringstream\
    \ in(input);\n    int n,m,q;\n    in>>n>>m;\n    std::vector<RequiredWalkEdge>\
    \ edges;\n    std::vector<FloydWarshall::Edge> arcs;\n    for (int i=0; i<m; ++i)\
    \ {\n        int u,v; long long w;\n        in>>u>>v>>w;\n        edges.push_back({--u,--v,w,true});\n\
    \        arcs.push_back({u,v,w}); arcs.push_back({v,u,w});\n    }\n    const FloydWarshall\
    \ d(n,arcs);\n    in>>q;\n    std::vector<long long> out;\n    while (q--) {\n\
    \        int k; in>>k;\n        std::vector<RequiredWalkEdge> r;\n        while\
    \ (k--) { int e; in>>e; r.push_back(edges[e-1]); }\n        out.push_back(minimum_required_edge_walk(0,n-1,r,[&](int\
    \ u,int v){return d.distance(u,v);})->cost);\n    }\n    assert(out==expect);\n\
    }\nint main() {\n    std::mt19937 rng(700165);\n    for (int trial=0; trial<4000;\
    \ ++trial) {\n        int n=1+rng()%7, k=rng()%7, src=rng()%n, dst=rng()%n;\n\
    \        std::vector<std::vector<std::tuple<int,long long,int>>> g(n);\n     \
    \   std::vector<FloydWarshall::Edge> arcs;\n        std::vector<RequiredWalkEdge>\
    \ must;\n        auto insert=[&](int u,int v,long long w,int id) {\n         \
    \   g[u].emplace_back(v,w,id); arcs.push_back({u,v,w});\n        };\n        for\
    \ (int j=rng()%20;j;--j) insert(rng()%n,rng()%n,rng()%14,-1);\n        for (int\
    \ i=0;i<k;++i) {\n            const int u=rng()%n,v=rng()%n;\n            long\
    \ long w=rng()%20; bool rev=rng()%2;\n            insert(u,v,w,i);\n         \
    \   if (rev) insert(v,u,w,i);\n            must.push_back({u,v,w,rev});\n    \
    \    }\n        // Independent shortest walks in the original graph crossed with\
    \ serviced-edge masks.\n        const int full=(1<<k)-1;\n        using Item=std::pair<long\
    \ long,int>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ pq;\n        const long long inf=9999999;\n        std::vector<long long> oracle(n*(full+1),inf);\n\
    \        oracle[src]=0; pq.emplace(0,src);\n        while (!pq.empty()) {\n  \
    \          auto [w,id]=pq.top(); pq.pop();\n            if (oracle[id]!=w) continue;\n\
    \            for (auto [v,c,i]:g[id%n]) {\n                const auto to=(((id/n)|(i<0?0:(1<<i)))*n+v);\n\
    \                if (w+c<oracle[to]) { oracle[to]=w+c; pq.emplace(w+c,to); }\n\
    \            }\n        }\n        const FloydWarshall f(n,arcs);\n        auto\
    \ d=[&](int u,int v){return f.distance(u,v);};\n        const auto ans=minimum_required_edge_walk(src,dst,must,d);\n\
    \        assert(bool(ans)==(oracle[full*n+dst]!=inf));\n        if (!ans) continue;\n\
    \        assert(ans->cost==oracle[full*n+dst]);\n        int mask=0, p=src;\n\
    \        long long cost=0;\n        for (auto step:ans->service) {\n         \
    \   assert(step.index<must.size() && !(mask>>step.index&1));\n            mask|=1<<step.index;\n\
    \            auto [u,v,w,rev]=must[step.index];\n            if (step.reversed)\
    \ { assert(rev); std::swap(u,v); }\n            const auto link=d(p,u);\n    \
    \        assert(link);\n            cost+=*link+w; p=v;\n        }\n        assert(mask==full\
    \ && d(p,dst) && cost+*d(p,dst)==ans->cost);\n    }\n    sample(\"3 5 1 2 10 1\
    \ 3 20 1 3 30 2 3 15 2 3 25 2 1 1 2 3 5\",{25,70});\n    sample(\"6 6 1 5 1 2\
    \ 5 1 2 4 1 3 4 1 3 6 1 1 6 1 2 5 1 2 3 4 5 1 5\",{5,3});\n    sample(\"5 5 1\
    \ 2 1000000000 2 3 1000000000 3 4 1000000000 4 5 1000000000 1 5 1000000000 1 1\
    \ 3\",{4000000000LL});\n    auto z=[](int,int){return std::optional<long long>{0};};\n\
    \    const auto max=std::numeric_limits<long long>::max();\n    assert(minimum_required_edge_walk(0,0,std::vector<RequiredWalkEdge>{\
    \ {0,0,max} },z)->cost==max);\n    try {\n        (void)minimum_required_edge_walk(0,0,std::vector<RequiredWalkEdge>{\
    \ {0,0,max}, {0,0,1} },z);\n        assert(false);\n    } catch (const std::overflow_error&)\
    \ {}\n    assert(minimum_required_edge_walk(0,0,std::vector<RequiredWalkEdge>(16,{0,0,1}),z)->cost==16);\n\
    }\n"
  code: "#include \"../daily/graph/RequiredEdgeWalk.hpp\"\n#include \"../daily/graph/FloydWarshall.hpp\"\
    \n#include <cassert>\n#include <functional>\n#include <queue>\n#include <random>\n\
    #include <sstream>\n#include <tuple>\n\nusing namespace eez::daily;\nstatic void\
    \ sample(const char* input, const std::vector<long long>& expect) {\n    std::istringstream\
    \ in(input);\n    int n,m,q;\n    in>>n>>m;\n    std::vector<RequiredWalkEdge>\
    \ edges;\n    std::vector<FloydWarshall::Edge> arcs;\n    for (int i=0; i<m; ++i)\
    \ {\n        int u,v; long long w;\n        in>>u>>v>>w;\n        edges.push_back({--u,--v,w,true});\n\
    \        arcs.push_back({u,v,w}); arcs.push_back({v,u,w});\n    }\n    const FloydWarshall\
    \ d(n,arcs);\n    in>>q;\n    std::vector<long long> out;\n    while (q--) {\n\
    \        int k; in>>k;\n        std::vector<RequiredWalkEdge> r;\n        while\
    \ (k--) { int e; in>>e; r.push_back(edges[e-1]); }\n        out.push_back(minimum_required_edge_walk(0,n-1,r,[&](int\
    \ u,int v){return d.distance(u,v);})->cost);\n    }\n    assert(out==expect);\n\
    }\nint main() {\n    std::mt19937 rng(700165);\n    for (int trial=0; trial<4000;\
    \ ++trial) {\n        int n=1+rng()%7, k=rng()%7, src=rng()%n, dst=rng()%n;\n\
    \        std::vector<std::vector<std::tuple<int,long long,int>>> g(n);\n     \
    \   std::vector<FloydWarshall::Edge> arcs;\n        std::vector<RequiredWalkEdge>\
    \ must;\n        auto insert=[&](int u,int v,long long w,int id) {\n         \
    \   g[u].emplace_back(v,w,id); arcs.push_back({u,v,w});\n        };\n        for\
    \ (int j=rng()%20;j;--j) insert(rng()%n,rng()%n,rng()%14,-1);\n        for (int\
    \ i=0;i<k;++i) {\n            const int u=rng()%n,v=rng()%n;\n            long\
    \ long w=rng()%20; bool rev=rng()%2;\n            insert(u,v,w,i);\n         \
    \   if (rev) insert(v,u,w,i);\n            must.push_back({u,v,w,rev});\n    \
    \    }\n        // Independent shortest walks in the original graph crossed with\
    \ serviced-edge masks.\n        const int full=(1<<k)-1;\n        using Item=std::pair<long\
    \ long,int>;\n        std::priority_queue<Item,std::vector<Item>,std::greater<Item>>\
    \ pq;\n        const long long inf=9999999;\n        std::vector<long long> oracle(n*(full+1),inf);\n\
    \        oracle[src]=0; pq.emplace(0,src);\n        while (!pq.empty()) {\n  \
    \          auto [w,id]=pq.top(); pq.pop();\n            if (oracle[id]!=w) continue;\n\
    \            for (auto [v,c,i]:g[id%n]) {\n                const auto to=(((id/n)|(i<0?0:(1<<i)))*n+v);\n\
    \                if (w+c<oracle[to]) { oracle[to]=w+c; pq.emplace(w+c,to); }\n\
    \            }\n        }\n        const FloydWarshall f(n,arcs);\n        auto\
    \ d=[&](int u,int v){return f.distance(u,v);};\n        const auto ans=minimum_required_edge_walk(src,dst,must,d);\n\
    \        assert(bool(ans)==(oracle[full*n+dst]!=inf));\n        if (!ans) continue;\n\
    \        assert(ans->cost==oracle[full*n+dst]);\n        int mask=0, p=src;\n\
    \        long long cost=0;\n        for (auto step:ans->service) {\n         \
    \   assert(step.index<must.size() && !(mask>>step.index&1));\n            mask|=1<<step.index;\n\
    \            auto [u,v,w,rev]=must[step.index];\n            if (step.reversed)\
    \ { assert(rev); std::swap(u,v); }\n            const auto link=d(p,u);\n    \
    \        assert(link);\n            cost+=*link+w; p=v;\n        }\n        assert(mask==full\
    \ && d(p,dst) && cost+*d(p,dst)==ans->cost);\n    }\n    sample(\"3 5 1 2 10 1\
    \ 3 20 1 3 30 2 3 15 2 3 25 2 1 1 2 3 5\",{25,70});\n    sample(\"6 6 1 5 1 2\
    \ 5 1 2 4 1 3 4 1 3 6 1 1 6 1 2 5 1 2 3 4 5 1 5\",{5,3});\n    sample(\"5 5 1\
    \ 2 1000000000 2 3 1000000000 3 4 1000000000 4 5 1000000000 1 5 1000000000 1 1\
    \ 3\",{4000000000LL});\n    auto z=[](int,int){return std::optional<long long>{0};};\n\
    \    const auto max=std::numeric_limits<long long>::max();\n    assert(minimum_required_edge_walk(0,0,std::vector<RequiredWalkEdge>{\
    \ {0,0,max} },z)->cost==max);\n    try {\n        (void)minimum_required_edge_walk(0,0,std::vector<RequiredWalkEdge>{\
    \ {0,0,max}, {0,0,1} },z);\n        assert(false);\n    } catch (const std::overflow_error&)\
    \ {}\n    assert(minimum_required_edge_walk(0,0,std::vector<RequiredWalkEdge>(16,{0,0,1}),z)->cost==16);\n\
    }\n"
  dependsOn:
  - daily/graph/RequiredEdgeWalk.hpp
  - daily/graph/FloydWarshall.hpp
  isVerificationFile: false
  path: tests/daily_required_edge_walk.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_required_edge_walk.cpp
layout: document
redirect_from:
- /library/tests/daily_required_edge_walk.cpp
- /library/tests/daily_required_edge_walk.cpp.html
title: tests/daily_required_edge_walk.cpp
---
