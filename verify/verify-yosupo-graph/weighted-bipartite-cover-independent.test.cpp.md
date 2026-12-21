---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/BipartiteWeightedVertexCover.hpp
    title: "\u4E8C\u90E8\u30B0\u30E9\u30D5\u306E\u91CD\u307F\u4ED8\u304D\u6700\u5C0F\
      \u9802\u70B9\u88AB\u8986 (BipartiteWeightedVertexCover)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/bipartite_independent_set
    links:
    - https://judge.yosupo.jp/problem/bipartite_independent_set
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/weighted-bipartite-cover-independent.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/bipartite_independent_set\"\
    \n#line 2 \"daily/graph/BipartiteWeightedVertexCover.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BipartiteWeightedVertexCover.hpp.html\n\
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
    \        return reachable;\n    }\n};\n\n} // namespace eez::daily\n#line 6 \"\
    daily/graph/BipartiteWeightedVertexCover.hpp\"\n#include <span>\n#line 8 \"daily/graph/BipartiteWeightedVertexCover.hpp\"\
    \n#include <utility>\n#line 10 \"daily/graph/BipartiteWeightedVertexCover.hpp\"\
    \n\nnamespace eez::daily {\n\nstruct BipartiteWeightedVertexCover {\n    long\
    \ long cover_cost, independent_weight;\n    std::vector<int> left_cover,right_cover,left_independent,right_independent;\n\
    \    std::vector<long long> edge_packing;\n};\n\ninline BipartiteWeightedVertexCover\
    \ minimum_weight_bipartite_vertex_cover(\n    std::span<const long long> left,std::span<const\
    \ long long> right,\n    std::span<const std::pair<int,int>> edges) {\n    using\
    \ Id=std::size_t;\n    constexpr auto max_vertices=Id(std::numeric_limits<int>::max())-2;\n\
    \    constexpr auto limit=std::numeric_limits<long long>::max()-1;\n    if(left.size()>max_vertices\
    \ || right.size()>max_vertices-left.size())\n        throw std::length_error(\"\
    weighted bipartite cover vertex count\");\n    const int nl=static_cast<int>(left.size()),nr=static_cast<int>(right.size());\n\
    \    const int s=nl+nr,t=s+1;\n    MaxFlow flow(t+1);\n    long long total=0;\n\
    \    auto add_weight=[&](int u,int v,long long weight) {\n        if(weight<0)\
    \ throw std::invalid_argument(\"negative bipartite cover weight\");\n        if(weight>limit-total)\
    \ throw std::overflow_error(\"bipartite vertex weight sum\");\n        total+=weight;flow.add_edge(u,v,weight);\n\
    \    };\n    for(int l=0;l<nl;++l) add_weight(s,l,left[l]);\n    for(int r=0;r<nr;++r)\
    \ add_weight(nl+r,t,right[r]);\n    const auto offset=flow.edge_count();\n   \
    \ for(auto [l,r]:edges) {\n        if(l<0 || l>=nl || r<0 || r>=nr) throw std::out_of_range(\"\
    weighted bipartite endpoint\");\n        flow.add_edge(l,nl+r,total+1);\n    }\n\
    \    const auto cost=flow.flow(s,t);\n    const auto from_source=flow.min_cut(s);\n\
    \    BipartiteWeightedVertexCover ans{cost,total-cost,{},{},{},{},{}};\n    for(int\
    \ l=0;l<nl;++l)\n        (from_source[l]?ans.left_independent:ans.left_cover).push_back(l);\n\
    \    for(int r=0;r<nr;++r)\n        (from_source[nl+r]?ans.right_cover:ans.right_independent).push_back(r);\n\
    \    ans.edge_packing.reserve(edges.size());\n    for(Id i=0;i<edges.size();++i)\
    \ ans.edge_packing.push_back(flow.edge(offset+i).flow);\n    return ans;\n}\n\n\
    }  // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/weighted-bipartite-cover-independent.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int l,r,m;\n    if(!(std::cin>>l>>r>>m)) return\
    \ 0;\n    const std::vector<long long> ll(l,1),rr(r,1);\n    std::vector<std::pair<int,int>>\
    \ e(m);\n    for(auto& [a,b]:e) std::cin>>a>>b;\n    const auto x=eez::daily::minimum_weight_bipartite_vertex_cover(ll,rr,e);\n\
    \    std::cout<<x.independent_weight<<'\\n';\n    for(int v:x.left_independent)\
    \ std::cout<<v<<' ';\n    for(int v:x.right_independent) std::cout<<l+v<<' ';\n\
    \    std::cout<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/bipartite_independent_set\"\
    \n#include \"../../daily/graph/BipartiteWeightedVertexCover.hpp\"\n#include <iostream>\n\
    \nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int l,r,m;\n    if(!(std::cin>>l>>r>>m)) return 0;\n    const std::vector<long\
    \ long> ll(l,1),rr(r,1);\n    std::vector<std::pair<int,int>> e(m);\n    for(auto&\
    \ [a,b]:e) std::cin>>a>>b;\n    const auto x=eez::daily::minimum_weight_bipartite_vertex_cover(ll,rr,e);\n\
    \    std::cout<<x.independent_weight<<'\\n';\n    for(int v:x.left_independent)\
    \ std::cout<<v<<' ';\n    for(int v:x.right_independent) std::cout<<l+v<<' ';\n\
    \    std::cout<<'\\n';\n}\n"
  dependsOn:
  - daily/graph/BipartiteWeightedVertexCover.hpp
  - daily/graph/MaxFlow.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/weighted-bipartite-cover-independent.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/weighted-bipartite-cover-independent.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/weighted-bipartite-cover-independent.test.cpp
- /verify/verify/verify-yosupo-graph/weighted-bipartite-cover-independent.test.cpp.html
title: verify/verify-yosupo-graph/weighted-bipartite-cover-independent.test.cpp
---
