---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/DAGMaximumWeightAntichain.hpp
    title: "DAG \u5230\u9054\u9806\u5E8F\u306E\u6700\u5927\u91CD\u307F\u53CD\u9396\
      \ (DAGMaximumWeightAntichain)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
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
  bundledCode: "#line 2 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DAGMaximumWeightAntichain.hpp.html\n\
    #line 2 \"daily/graph/MaxFlow.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/MaxFlow.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <limits>\n#include <queue>\n\
    #include <stdexcept>\n#include <vector>\n\nnamespace eez::daily {\n\n// Dinic's\
    \ algorithm with an explicit DFS stack.\nclass MaxFlow {\n    struct Arc { int\
    \ to; long long cap; };\n    std::vector<std::vector<std::size_t>> adj_;\n   \
    \ std::vector<Arc> arcs_;\n\n    void check(int v) const {\n        if (v < 0\
    \ || static_cast<std::size_t>(v) >= adj_.size())\n            throw std::out_of_range(\"\
    max-flow vertex\");\n    }\n\npublic:\n    struct Edge { int from, to; long long\
    \ capacity, flow; };\n\n    explicit MaxFlow(int n) {\n        if (n < 0) throw\
    \ std::invalid_argument(\"negative graph size\");\n        adj_.resize(n);\n \
    \   }\n\n    std::size_t add_edge(int u, int v, long long cap) {\n        check(u);\
    \ check(v);\n        if (cap < 0) throw std::invalid_argument(\"negative capacity\"\
    );\n        const auto i = arcs_.size();\n        adj_[u].push_back(i); adj_[v].push_back(i\
    \ + 1);\n        arcs_.push_back({v, cap}); arcs_.push_back({u, 0});\n       \
    \ return i / 2;\n    }\n\n    std::size_t edge_count() const { return arcs_.size()\
    \ / 2; }\n    Edge edge(std::size_t i) const {\n        if (i >= edge_count())\
    \ throw std::out_of_range(\"max-flow edge\");\n        const auto &a = arcs_[2\
    \ * i], &b = arcs_[2 * i + 1];\n        return {b.to, a.to, a.cap + b.cap, b.cap};\n\
    \    }\n\n    // Returns the additional flow, up to limit, in the current residual\
    \ network.\n    long long flow(int s, int t, long long limit = std::numeric_limits<long\
    \ long>::max()) {\n        check(s); check(t);\n        if (s == t || limit <\
    \ 0) throw std::invalid_argument(\"invalid max-flow terminals or limit\");\n \
    \       std::vector<int> level(adj_.size());\n        std::vector<std::size_t>\
    \ next(adj_.size()), path;\n        std::vector<long long> cap;\n        long\
    \ long sent = 0;\n        while (sent < limit) {\n            std::fill(level.begin(),\
    \ level.end(), -1);\n            std::queue<int> q;\n            q.push(s); level[s]\
    \ = 0;\n            while (!q.empty()) {\n                const int u = q.front();\
    \ q.pop();\n                for (auto i : adj_[u]) {\n                    auto\
    \ [v, c] = arcs_[i];\n                    if (c > 0 && level[v] == -1) {\n   \
    \                     level[v] = level[u] + 1;\n                        q.push(v);\n\
    \                    }\n                }\n            }\n            if (level[t]\
    \ == -1) break;\n            std::fill(next.begin(), next.end(), 0);\n       \
    \     while (sent < limit) {\n                path.clear(); cap.clear(); cap.push_back(limit\
    \ - sent);\n                int u = s;\n                while (u != t) {\n   \
    \                 auto& p = next[u];\n                    while (p < adj_[u].size())\
    \ {\n                        auto [v, c] = arcs_[adj_[u][p]];\n              \
    \          if (c > 0 && level[v] == level[u] + 1) break;\n                   \
    \     ++p;\n                    }\n                    if (p == adj_[u].size())\
    \ {\n                        if (path.empty()) break;\n                      \
    \  u = arcs_[path.back() ^ 1].to;\n                        path.pop_back(); cap.pop_back();\n\
    \                        ++next[u];\n                    } else {\n          \
    \              auto i = adj_[u][p];\n                        path.push_back(i);\n\
    \                        cap.push_back(std::min(cap.back(), arcs_[i].cap));\n\
    \                        u = arcs_[i].to;\n                    }\n           \
    \     }\n                if (u != t) break;\n                const auto f = cap.back();\n\
    \                for (auto i : path) {\n                    arcs_[i].cap -= f;\n\
    \                    arcs_[i ^ 1].cap += f;\n                }\n             \
    \   sent += f;\n            }\n        }\n        return sent;\n    }\n\n    //\
    \ Source-side reachability in the current residual graph.\n    std::vector<bool>\
    \ min_cut(int s) const {\n        check(s);\n        std::vector<bool> reachable(adj_.size());\n\
    \        std::queue<int> q;\n        q.push(s); reachable[s] = true;\n       \
    \ while (!q.empty()) {\n            int u = q.front(); q.pop();\n            for\
    \ (auto i : adj_[u]) {\n                auto [v, c] = arcs_[i];\n            \
    \    if (c > 0 && !reachable[v]) {\n                    reachable[v] = true;\n\
    \                    q.push(v);\n                }\n            }\n        }\n\
    \        return reachable;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"\
    daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
    #line 5 \"daily/graph/TopologicalSort.hpp\"\n#include <functional>\n#line 8 \"\
    daily/graph/TopologicalSort.hpp\"\n\nnamespace eez::daily {\nstruct TopologicalOrder\
    \ {\n    std::vector<int> order, cycle; // cycle omits the repeated closing vertex\n\
    \    bool unique; // false if the graph is cyclic\n    bool acyclic() const {\
    \ return cycle.empty(); }\n};\n\ninline TopologicalOrder topological_sort(const\
    \ std::vector<std::vector<int>>& g,\n                                        \
    \ bool lexicographic = false) {\n    int n = static_cast<int>(g.size());\n   \
    \ std::vector<std::size_t> deg(n);\n    for (const auto& row : g) for (int v :\
    \ row) ++deg.at(v);\n    TopologicalOrder r{ {}, {}, true };\n    auto kahn =\
    \ [&](auto& q, auto top) {\n        for (int v = 0; v < n; ++v) if (!deg[v]) q.push(v);\n\
    \        while (!q.empty()) {\n            r.unique &= q.size() == 1;\n      \
    \      int v = top(q); q.pop(); r.order.push_back(v);\n            for (int w\
    \ : g[v]) if (!--deg[w]) q.push(w);\n        }\n    };\n    if (lexicographic)\
    \ {\n        std::priority_queue<int,std::vector<int>,std::greater<int>> q;\n\
    \        kahn(q, [](auto& h){return h.top();});\n    } else {\n        std::queue<int>\
    \ q;\n        kahn(q, [](auto& h){return h.front();});\n    }\n    if (static_cast<int>(r.order.size())\
    \ != n) {\n        r.unique = false;\n        // Every remaining vertex has a\
    \ remaining predecessor. Follow them to a cycle.\n        std::vector<int> pred(n,\
    \ -1), seen(n, -1);\n        int v = -1;\n        for (int u = 0; u < n; ++u)\
    \ if (deg[u]) {\n            v = u;\n            for (int w : g[u]) if (deg[w])\
    \ pred[w] = u;\n        }\n        while (seen[v] < 0) {\n            seen[v]\
    \ = static_cast<int>(r.cycle.size());\n            r.cycle.push_back(v); v = pred[v];\n\
    \        }\n        r.cycle.erase(r.cycle.begin(), r.cycle.begin()+seen[v]);\n\
    \        std::reverse(r.cycle.begin(), r.cycle.end());\n    }\n    return r;\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\
    \n#include <cstdint>\n#line 8 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\n\
    #include <span>\n#line 10 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\n#include\
    \ <utility>\n#line 12 \"daily/graph/DAGMaximumWeightAntichain.hpp\"\n\nnamespace\
    \ eez::daily {\nstruct DAGMaximumWeightAntichain { std::int64_t weight; std::vector<int>\
    \ vertices; };\n\n// Comparability is strict reachability in the input DAG, not\
    \ just adjacency.\ninline DAGMaximumWeightAntichain maximum_weight_dag_antichain(\n\
    \    std::span<const std::int64_t> weight,std::span<const std::pair<int,int>>\
    \ edges) {\n    using I=std::int64_t;\n    if(weight.size()>static_cast<std::size_t>((std::numeric_limits<int>::max()-2)/2))\n\
    \        throw std::length_error(\"weighted antichain graph size\");\n    const\
    \ int n=static_cast<int>(weight.size()),s=2*n,t=s+1;\n    I total=0;\n    for(I\
    \ w:weight) if(w>0) {\n        if(w>std::numeric_limits<I>::max()-total) throw\
    \ std::overflow_error(\"positive antichain weight sum\");\n        total+=w;\n\
    \    }\n    std::vector<std::vector<int>> g(n);\n    for(auto [u,v]:edges) {\n\
    \        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"weighted antichain\
    \ edge endpoint\");\n        g[u].push_back(v);\n    }\n    if(!topological_sort(g).acyclic())\
    \ throw std::invalid_argument(\"weighted antichain requires a DAG\");\n    if(!total)\
    \ return {0,{}};\n    MaxFlow flow(t+1);\n    for(int v=0;v<n;++v) if(weight[v]>0)\
    \ {\n        flow.add_edge(s,v,weight[v]);flow.add_edge(n+v,t,weight[v]);\n  \
    \  }\n    // R vertices also act as transit states, so L(u)->R(v) paths represent\n\
    \    // transitive comparability without explicitly storing the closure.\n   \
    \ for(auto [u,v]:edges) {\n        flow.add_edge(u,n+v,total);\n        flow.add_edge(n+u,n+v,total);\n\
    \    }\n    const auto cut=flow.flow(s,t,total);\n    const auto from_source=flow.min_cut(s);\n\
    \    DAGMaximumWeightAntichain result{0,{}};\n    for(int v=0;v<n;++v) if(weight[v]>0\
    \ && from_source[v] && !from_source[n+v]) {\n        result.vertices.push_back(v);result.weight+=weight[v];\n\
    \    }\n    if(result.weight!=total-cut) throw std::logic_error(\"weighted antichain\
    \ cut invariant\");\n    return result;\n}\n}  // namespace eez::daily\n#line\
    \ 3 \"tests/daily_dag_maximum_weight_antichain.cpp\"\n#include <cassert>\n#line\
    \ 6 \"tests/daily_dag_maximum_weight_antichain.cpp\"\n#include <map>\n#include\
    \ <numeric>\n#include <optional>\n#include <random>\n#line 11 \"tests/daily_dag_maximum_weight_antichain.cpp\"\
    \n#include <string>\n#line 14 \"tests/daily_dag_maximum_weight_antichain.cpp\"\
    \nusing namespace eez::daily;\nusing I=std::int64_t;\n\nint main() {\n    std::mt19937\
    \ gen(138697);\n    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n\
    \    for(int it=0;it<4400;++it) {\n        const int n=r(14);\n        std::vector<int>\
    \ order(n);\n        std::iota(order.begin(),order.end(),0);\n        std::shuffle(order.begin(),order.end(),gen);\n\
    \        std::vector<I> weights(n);\n        for(I& w:weights) w=r(35)-14;\n \
    \       std::vector<std::pair<int,int>> edges;\n        std::vector<unsigned>\
    \ reach(n);\n        for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) if(!r(4)) {\n\
    \            edges.emplace_back(order[i],order[j]);\n            if(!r(3)) edges.push_back(edges.back());\n\
    \            reach[order[i]]|=1U<<order[j];\n        }\n        for(int k=0;k<n;++k)\
    \ for(int u=0;u<n;++u) if(reach[u]>>k&1U) reach[u]|=reach[k];\n        auto cost=[&](unsigned\
    \ mask)->std::optional<I> {\n            I value=0;\n            for(int u=0;u<n;++u)\
    \ if(mask>>u&1U) {\n                if(reach[u]&mask) return std::nullopt;\n \
    \               value+=weights[u];\n            }\n            return value;\n\
    \        };\n        I best=0;\n        for(unsigned s=0;s<(1U<<n);++s) if(auto\
    \ w=cost(s)) best=std::max(best,*w);\n        const auto x=maximum_weight_dag_antichain(weights,edges);\n\
    \        unsigned chosen=0;\n        for(int u:x.vertices) {\n            assert(u>=0\
    \ && u<n && !(chosen>>u&1U));chosen|=1U<<u;\n        }\n        assert(cost(chosen)==best\
    \ && x.weight==best);\n    }\n    // Public ABC354 G samples; equal strings are\
    \ consolidated to their best weight.\n    auto strings=[](const std::vector<std::string>&\
    \ a,const std::vector<I>& w) {\n        std::map<std::string,I> best;\n      \
    \  for(std::size_t i=0;i<a.size();++i) best[a[i]]=std::max(best[a[i]],w[i]);\n\
    \        std::vector<std::string> s;\n        std::vector<I> weights;\n      \
    \  for(const auto& [x,v]:best) {s.push_back(x);weights.push_back(v);}\n      \
    \  std::vector<std::pair<int,int>> edges;\n        for(int i=0;i<static_cast<int>(s.size());++i)\
    \ for(int j=0;j<static_cast<int>(s.size());++j)\n            if(i!=j && s[j].find(s[i])!=std::string::npos)\
    \ edges.emplace_back(i,j);\n        return maximum_weight_dag_antichain(weights,edges).weight;\n\
    \    };\n    assert(strings({\"atcoder\",\"at\",\"coder\",\"code\"},{5,2,3,4})==6);\n\
    \    assert(strings({\"abcd\",\"abc\",\"ab\",\"a\",\"b\",\"c\",\"d\",\"ab\",\"\
    bc\",\"cd\"},{100,10,50,30,60,90,80,70,40,20})==260);\n    const std::vector<std::pair<int,int>>\
    \ path{ {0,1}, {1,2} };\n    const std::vector<I> signed_path{7,-10,9};\n    assert(maximum_weight_dag_antichain(signed_path,path).vertices==std::vector<int>{2});\n\
    \    constexpr auto high=std::numeric_limits<I>::max();\n    const std::vector<I>\
    \ big{high,-high};\n    assert(maximum_weight_dag_antichain(big,{}).weight==high);\n\
    \    const std::vector<I> cycle_weight{1,2};\n    const std::vector<std::pair<int,int>>\
    \ cycle{ {0,1}, {1,0} };\n    try { (void)maximum_weight_dag_antichain(cycle_weight,cycle);assert(false);\
    \ }\n    catch(const std::invalid_argument&) {}\n    constexpr int n=100000;\n\
    \    std::vector<I> all(n,1);\n    std::vector<std::pair<int,int>> line;\n   \
    \ for(int u=0;u+1<n;++u) line.emplace_back(u,u+1);\n    assert(maximum_weight_dag_antichain(all,line).weight==1);\n\
    }\n"
  code: "#include \"../daily/graph/DAGMaximumWeightAntichain.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstdint>\n#include <limits>\n#include <map>\n#include\
    \ <numeric>\n#include <optional>\n#include <random>\n#include <stdexcept>\n#include\
    \ <string>\n#include <utility>\n#include <vector>\nusing namespace eez::daily;\n\
    using I=std::int64_t;\n\nint main() {\n    std::mt19937 gen(138697);\n    auto\
    \ r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<4400;++it)\
    \ {\n        const int n=r(14);\n        std::vector<int> order(n);\n        std::iota(order.begin(),order.end(),0);\n\
    \        std::shuffle(order.begin(),order.end(),gen);\n        std::vector<I>\
    \ weights(n);\n        for(I& w:weights) w=r(35)-14;\n        std::vector<std::pair<int,int>>\
    \ edges;\n        std::vector<unsigned> reach(n);\n        for(int i=0;i<n;++i)\
    \ for(int j=i+1;j<n;++j) if(!r(4)) {\n            edges.emplace_back(order[i],order[j]);\n\
    \            if(!r(3)) edges.push_back(edges.back());\n            reach[order[i]]|=1U<<order[j];\n\
    \        }\n        for(int k=0;k<n;++k) for(int u=0;u<n;++u) if(reach[u]>>k&1U)\
    \ reach[u]|=reach[k];\n        auto cost=[&](unsigned mask)->std::optional<I>\
    \ {\n            I value=0;\n            for(int u=0;u<n;++u) if(mask>>u&1U) {\n\
    \                if(reach[u]&mask) return std::nullopt;\n                value+=weights[u];\n\
    \            }\n            return value;\n        };\n        I best=0;\n   \
    \     for(unsigned s=0;s<(1U<<n);++s) if(auto w=cost(s)) best=std::max(best,*w);\n\
    \        const auto x=maximum_weight_dag_antichain(weights,edges);\n        unsigned\
    \ chosen=0;\n        for(int u:x.vertices) {\n            assert(u>=0 && u<n &&\
    \ !(chosen>>u&1U));chosen|=1U<<u;\n        }\n        assert(cost(chosen)==best\
    \ && x.weight==best);\n    }\n    // Public ABC354 G samples; equal strings are\
    \ consolidated to their best weight.\n    auto strings=[](const std::vector<std::string>&\
    \ a,const std::vector<I>& w) {\n        std::map<std::string,I> best;\n      \
    \  for(std::size_t i=0;i<a.size();++i) best[a[i]]=std::max(best[a[i]],w[i]);\n\
    \        std::vector<std::string> s;\n        std::vector<I> weights;\n      \
    \  for(const auto& [x,v]:best) {s.push_back(x);weights.push_back(v);}\n      \
    \  std::vector<std::pair<int,int>> edges;\n        for(int i=0;i<static_cast<int>(s.size());++i)\
    \ for(int j=0;j<static_cast<int>(s.size());++j)\n            if(i!=j && s[j].find(s[i])!=std::string::npos)\
    \ edges.emplace_back(i,j);\n        return maximum_weight_dag_antichain(weights,edges).weight;\n\
    \    };\n    assert(strings({\"atcoder\",\"at\",\"coder\",\"code\"},{5,2,3,4})==6);\n\
    \    assert(strings({\"abcd\",\"abc\",\"ab\",\"a\",\"b\",\"c\",\"d\",\"ab\",\"\
    bc\",\"cd\"},{100,10,50,30,60,90,80,70,40,20})==260);\n    const std::vector<std::pair<int,int>>\
    \ path{ {0,1}, {1,2} };\n    const std::vector<I> signed_path{7,-10,9};\n    assert(maximum_weight_dag_antichain(signed_path,path).vertices==std::vector<int>{2});\n\
    \    constexpr auto high=std::numeric_limits<I>::max();\n    const std::vector<I>\
    \ big{high,-high};\n    assert(maximum_weight_dag_antichain(big,{}).weight==high);\n\
    \    const std::vector<I> cycle_weight{1,2};\n    const std::vector<std::pair<int,int>>\
    \ cycle{ {0,1}, {1,0} };\n    try { (void)maximum_weight_dag_antichain(cycle_weight,cycle);assert(false);\
    \ }\n    catch(const std::invalid_argument&) {}\n    constexpr int n=100000;\n\
    \    std::vector<I> all(n,1);\n    std::vector<std::pair<int,int>> line;\n   \
    \ for(int u=0;u+1<n;++u) line.emplace_back(u,u+1);\n    assert(maximum_weight_dag_antichain(all,line).weight==1);\n\
    }\n"
  dependsOn:
  - daily/graph/DAGMaximumWeightAntichain.hpp
  - daily/graph/MaxFlow.hpp
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: tests/daily_dag_maximum_weight_antichain.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_dag_maximum_weight_antichain.cpp
layout: document
redirect_from:
- /library/tests/daily_dag_maximum_weight_antichain.cpp
- /library/tests/daily_dag_maximum_weight_antichain.cpp.html
title: tests/daily_dag_maximum_weight_antichain.cpp
---
