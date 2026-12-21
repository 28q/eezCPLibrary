---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/BoundedOutdegreeOrientation.hpp
    title: "\u51FA\u6B21\u6570\u4E0A\u9650\u4ED8\u304D\u306E\u8FBA\u306E\u5411\u304D\
      \u4ED8\u3051 (BoundedOutdegreeOrientation)"
  - icon: ':heavy_check_mark:'
    path: daily/graph/MaxFlow.hpp
    title: "\u6700\u5927\u6D41\u30FB\u6700\u5C0F\u30AB\u30C3\u30C8"
  - icon: ':warning:'
    path: daily/graph/OutdegreeParityOrientation.hpp
    title: "\u51FA\u6B21\u6570\u306E\u5076\u5947\u3092\u6307\u5B9A\u3059\u308B\u8FBA\
      \u306E\u5411\u304D\u4ED8\u3051 (OutdegreeParityOrientation)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/BoundedOutdegreeOrientation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/BoundedOutdegreeOrientation.hpp.html\n\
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
    daily/graph/OutdegreeParityOrientation.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/OutdegreeParityOrientation.hpp.html\n\
    #line 5 \"daily/graph/OutdegreeParityOrientation.hpp\"\n#include <span>\n#line\
    \ 7 \"daily/graph/OutdegreeParityOrientation.hpp\"\n#include <utility>\n#line\
    \ 9 \"daily/graph/OutdegreeParityOrientation.hpp\"\n\nnamespace eez::daily {\n\
    enum class EdgeOrientation { Free, Forward, Backward };\nstruct ParityOrientationEdge\
    \ { int u,v; EdgeOrientation fixed=EdgeOrientation::Free; };\nstruct OutdegreeParityOrientation\
    \ {\n    bool feasible;\n    std::vector<bool> reversed;\n    // An entire free-edge\
    \ component with incompatible total parity.\n    std::vector<int> obstruction;\n\
    };\n\ninline OutdegreeParityOrientation orient_outdegree_parity(\n    std::span<const\
    \ unsigned char> desired,std::span<const ParityOrientationEdge> edges) {\n   \
    \ using Id=std::size_t;\n    if(desired.size()>static_cast<Id>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"parity orientation vertex count\");\n    const\
    \ int n=static_cast<int>(desired.size());\n    std::vector<unsigned char> need(desired.begin(),desired.end());\n\
    \    for(auto x:need) if(x>1) throw std::invalid_argument(\"nonbinary outdegree\
    \ parity\");\n    std::vector<std::vector<Id>> graph(n);\n    std::vector<bool>\
    \ reversed(edges.size());\n    for(Id id=0;id<edges.size();++id) {\n        const\
    \ auto [u,v,fixed]=edges[id];\n        if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"\
    parity orientation edge\");\n        switch(fixed) {\n            case EdgeOrientation::Free:\n\
    \                if(u!=v) {graph[u].push_back(id);graph[v].push_back(id);}\n \
    \               [[fallthrough]];\n            case EdgeOrientation::Forward:\n\
    \                need[u]^=1;break;\n            case EdgeOrientation::Backward:\n\
    \                reversed[id]=true;need[v]^=1;break;\n            default: throw\
    \ std::invalid_argument(\"invalid edge orientation flag\");\n        }\n    }\n\
    \    std::vector<Id> parent_edge(n,edges.size());\n    std::vector<bool> seen(n);\n\
    \    std::vector<int> component;\n    auto other=[&](Id id,int v) {return edges[id].u==v?edges[id].v:edges[id].u;};\n\
    \    for(int root=0;root<n;++root) if(!seen[root]) {\n        component.assign(1,root);seen[root]=true;\n\
    \        for(Id i=0;i<component.size();++i) {\n            const int u=component[i];\n\
    \            for(Id id:graph[u]) {\n                const int v=other(id,u);\n\
    \                if(seen[v]) continue;\n                seen[v]=true;parent_edge[v]=id;component.push_back(v);\n\
    \            }\n        }\n        for(Id i=component.size();i-->1;) {\n     \
    \       const int u=component[i];\n            if(!need[u]) continue;\n      \
    \      const Id id=parent_edge[u];\n            reversed[id]=true;\n         \
    \   need[other(id,u)]^=1;\n        }\n        if(need[root]) return {false,{},std::move(component)};\n\
    \    }\n    return {true,std::move(reversed),{}};\n}\n\ninline OutdegreeParityOrientation\
    \ orient_even_outdegree(\n    int n,std::span<const ParityOrientationEdge> edges)\
    \ {\n    if(n<0) throw std::invalid_argument(\"negative parity orientation size\"\
    );\n    return orient_outdegree_parity(std::vector<unsigned char>(n),edges);\n\
    }\n}  // namespace eez::daily\n#line 12 \"daily/graph/BoundedOutdegreeOrientation.hpp\"\
    \n\nnamespace eez::daily {\nstruct OutdegreeBoundResult {\n    bool feasible;\n\
    \    std::vector<bool> reversed;\n    std::vector<int> obstruction;\n};\nstruct\
    \ MinimaxOutdegreeResult {\n    int maximum_outdegree;\n    std::vector<bool>\
    \ reversed;\n    std::vector<int> obstruction_below;\n};\n\nclass BoundedOutdegreeOrientation\
    \ {\n    using Id=std::size_t;\n    int n_;\n    std::vector<std::pair<int,int>>\
    \ edges_;\n    std::vector<EdgeOrientation> fixed_;\n    std::vector<int> initial_;\n\
    \    std::vector<bool> initial_reversed_;\n\npublic:\n    BoundedOutdegreeOrientation(int\
    \ n,std::span<const std::pair<int,int>> edges,\n                             \
    \   std::span<const EdgeOrientation> fixed={}):n_(n) {\n        if(n<0 || (!fixed.empty()\
    \ && fixed.size()!=edges.size()))\n            throw std::invalid_argument(\"\
    invalid bounded orientation size\");\n        if(n>std::numeric_limits<int>::max()-2\
    \ || edges.size()>Id(std::numeric_limits<int>::max()))\n            throw std::length_error(\"\
    bounded orientation size\");\n        edges_.assign(edges.begin(),edges.end());\n\
    \        fixed_.assign(edges.size(),EdgeOrientation::Free);\n        if(!fixed.empty())\
    \ std::copy(fixed.begin(),fixed.end(),fixed_.begin());\n        initial_.resize(n);initial_reversed_.resize(edges.size());\n\
    \        for(Id i=0;i<edges.size();++i) {\n            const auto [u,v]=edges_[i];\n\
    \            if(u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"bounded\
    \ orientation endpoint\");\n            const auto f=fixed_[i];\n            if(f!=EdgeOrientation::Free\
    \ && f!=EdgeOrientation::Forward && f!=EdgeOrientation::Backward)\n          \
    \      throw std::invalid_argument(\"invalid bounded orientation flag\");\n  \
    \          const bool reverse=f==EdgeOrientation::Backward;\n            initial_reversed_[i]=reverse;\n\
    \            ++initial_[reverse?v:u];\n        }\n    }\n\n    OutdegreeBoundResult\
    \ orient(std::span<const int> upper) const {\n        if(upper.size()!=initial_.size())\
    \ throw std::invalid_argument(\"wrong outdegree bound count\");\n        for(int\
    \ x:upper) if(x<0) throw std::invalid_argument(\"negative outdegree bound\");\n\
    \        const int s=n_,t=s+1;\n        MaxFlow flow(t+1);\n        long long\
    \ need=0;\n        for(int u=0;u<n_;++u) {\n            const int surplus=initial_[u]-upper[u];\n\
    \            if(surplus>0) {flow.add_edge(s,u,surplus);need+=surplus;}\n     \
    \       else if(surplus<0) flow.add_edge(u,t,-surplus);\n        }\n        if(!need)\
    \ return {true,initial_reversed_,{}};\n        std::vector<Id> slot(edges_.size(),std::numeric_limits<Id>::max());\n\
    \        for(Id i=0;i<edges_.size();++i) if(fixed_[i]==EdgeOrientation::Free)\
    \ {\n            const auto [u,v]=edges_[i];\n            if(u!=v) slot[i]=flow.add_edge(u,v,1);\n\
    \        }\n        if(flow.flow(s,t,need)!=need) {\n            // The min-cut\
    \ side forces more outgoing edges than its vertex capacity sum.\n            const\
    \ auto inside=flow.min_cut(s);\n            std::vector<int> obstruction;\n  \
    \          for(int u=0;u<n_;++u) if(inside[u]) obstruction.push_back(u);\n   \
    \         return {false,{},std::move(obstruction)};\n        }\n        auto orientation=initial_reversed_;\n\
    \        for(Id i=0;i<edges_.size();++i)\n            if(slot[i]!=std::numeric_limits<Id>::max()\
    \ && flow.edge(slot[i]).flow) orientation[i]=true;\n        return {true,std::move(orientation),{}};\n\
    \    }\n\n    MinimaxOutdegreeResult minimize_maximum() const {\n        if(!n_)\
    \ return {0,{},{}};\n        int low=0,high=*std::max_element(initial_.begin(),initial_.end());\n\
    \        std::vector<int> caps(n_);\n        while(low<high) {\n            const\
    \ int mid=low+(high-low)/2;\n            std::fill(caps.begin(),caps.end(),mid);\n\
    \            if(orient(caps).feasible) high=mid;\n            else low=mid+1;\n\
    \        }\n        std::fill(caps.begin(),caps.end(),low);\n        auto result=orient(caps);\n\
    \        std::vector<int> cert;\n        if(low>0) {\n            std::fill(caps.begin(),caps.end(),low-1);\n\
    \            cert=orient(caps).obstruction;\n        }\n        return {low,std::move(result.reversed),std::move(cert)};\n\
    \    }\n};\n\n}  // namespace eez::daily\n#line 3 \"tests/daily_bounded_outdegree_orientation.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/daily_bounded_outdegree_orientation.cpp\"\
    \n#include <random>\n#line 8 \"tests/daily_bounded_outdegree_orientation.cpp\"\
    \nusing namespace eez::daily;\n\nint main() {\n    std::mt19937 gen(581082);\n\
    \    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n    for(int it=0;it<3500;++it)\
    \ {\n        const int n=1+r(8),m=r(12);\n        std::vector<std::pair<int,int>>\
    \ edges;\n        std::vector<EdgeOrientation> fixed;\n        for(int i=0;i<m;++i)\
    \ {\n            edges.emplace_back(r(n),r(n));\n            const int role=r(5);\n\
    \            fixed.push_back(role<3?EdgeOrientation::Free:role==3?EdgeOrientation::Forward:EdgeOrientation::Backward);\n\
    \        }\n        std::vector<int> upper(n);\n        for(int& u:upper) u=r(5);\n\
    \        auto degree=[&](const auto& rev) {\n            std::vector<int> d(n);\n\
    \            for(int i=0;i<m;++i) {\n                auto [a,b]=edges[i];\n  \
    \              const bool bit=rev[i];\n                if(fixed[i]!=EdgeOrientation::Free\
    \ && bit!=(fixed[i]==EdgeOrientation::Backward))\n                    return std::vector<int>{};\n\
    \                ++d[bit?b:a];\n            }\n            return d;\n       \
    \ };\n        auto fits=[](const std::vector<int>& x,const std::vector<int>& cap)\
    \ {\n            if(x.size()!=cap.size()) return false;\n            for(std::size_t\
    \ i=0;i<x.size();++i) if(x[i]>cap[i]) return false;\n            return true;\n\
    \        };\n        bool feasible=false;\n        int optimum=m;\n        for(unsigned\
    \ mask=0;mask<(1U<<m);++mask) {\n            std::vector<bool> rev(m);\n     \
    \       for(int i=0;i<m;++i) rev[i]=(mask>>i&1U)!=0;\n            const auto d=degree(rev);\n\
    \            if(d.empty()) continue;\n            feasible|=fits(d,upper);\n \
    \           optimum=std::min(optimum,*std::max_element(d.begin(),d.end()));\n\
    \        }\n        auto certificate=[&](const std::vector<int>& cert,const std::vector<int>&\
    \ cap) {\n            std::vector<bool> inside(n);\n            int capacity=0,required=0;\n\
    \            for(int u:cert) {assert(!inside.at(u));inside[u]=true;capacity+=cap[u];}\n\
    \            for(int i=0;i<m;++i) {\n                auto [u,v]=edges[i];\n  \
    \              if(inside[u] && inside[v]) ++required;\n                else if(fixed[i]==EdgeOrientation::Forward\
    \ && inside[u]) ++required;\n                else if(fixed[i]==EdgeOrientation::Backward\
    \ && inside[v]) ++required;\n            }\n            assert(required>capacity);\n\
    \        };\n        const BoundedOutdegreeOrientation solver(n,edges,fixed);\n\
    \        const auto bounded=solver.orient(upper);\n        assert(bounded.feasible==feasible);\n\
    \        if(bounded.feasible) {\n            assert(fits(degree(bounded.reversed),upper)\
    \ && bounded.obstruction.empty());\n        } else certificate(bounded.obstruction,upper);\n\
    \        const auto minmax=solver.minimize_maximum();\n        assert(minmax.maximum_outdegree==optimum);\n\
    \        assert(fits(degree(minmax.reversed),std::vector<int>(n,optimum)));\n\
    \        if(optimum) certificate(minmax.obstruction_below,std::vector<int>(n,optimum-1));\n\
    \    }\n    constexpr int n=140000;\n    std::vector<std::pair<int,int>> edges;\n\
    \    for(int i=0;i+1<n;++i) edges.emplace_back(i,i+1);\n    const auto result=BoundedOutdegreeOrientation(n,edges).minimize_maximum();\n\
    \    assert(result.maximum_outdegree==1 && result.reversed.size()==edges.size());\n\
    \    assert(!BoundedOutdegreeOrientation(0,{}).minimize_maximum().maximum_outdegree);\n\
    }\n"
  code: "#include \"../daily/graph/BoundedOutdegreeOrientation.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <random>\n#include <utility>\n\
    #include <vector>\nusing namespace eez::daily;\n\nint main() {\n    std::mt19937\
    \ gen(581082);\n    auto r=[&](unsigned n){return static_cast<int>(gen()%n);};\n\
    \    for(int it=0;it<3500;++it) {\n        const int n=1+r(8),m=r(12);\n     \
    \   std::vector<std::pair<int,int>> edges;\n        std::vector<EdgeOrientation>\
    \ fixed;\n        for(int i=0;i<m;++i) {\n            edges.emplace_back(r(n),r(n));\n\
    \            const int role=r(5);\n            fixed.push_back(role<3?EdgeOrientation::Free:role==3?EdgeOrientation::Forward:EdgeOrientation::Backward);\n\
    \        }\n        std::vector<int> upper(n);\n        for(int& u:upper) u=r(5);\n\
    \        auto degree=[&](const auto& rev) {\n            std::vector<int> d(n);\n\
    \            for(int i=0;i<m;++i) {\n                auto [a,b]=edges[i];\n  \
    \              const bool bit=rev[i];\n                if(fixed[i]!=EdgeOrientation::Free\
    \ && bit!=(fixed[i]==EdgeOrientation::Backward))\n                    return std::vector<int>{};\n\
    \                ++d[bit?b:a];\n            }\n            return d;\n       \
    \ };\n        auto fits=[](const std::vector<int>& x,const std::vector<int>& cap)\
    \ {\n            if(x.size()!=cap.size()) return false;\n            for(std::size_t\
    \ i=0;i<x.size();++i) if(x[i]>cap[i]) return false;\n            return true;\n\
    \        };\n        bool feasible=false;\n        int optimum=m;\n        for(unsigned\
    \ mask=0;mask<(1U<<m);++mask) {\n            std::vector<bool> rev(m);\n     \
    \       for(int i=0;i<m;++i) rev[i]=(mask>>i&1U)!=0;\n            const auto d=degree(rev);\n\
    \            if(d.empty()) continue;\n            feasible|=fits(d,upper);\n \
    \           optimum=std::min(optimum,*std::max_element(d.begin(),d.end()));\n\
    \        }\n        auto certificate=[&](const std::vector<int>& cert,const std::vector<int>&\
    \ cap) {\n            std::vector<bool> inside(n);\n            int capacity=0,required=0;\n\
    \            for(int u:cert) {assert(!inside.at(u));inside[u]=true;capacity+=cap[u];}\n\
    \            for(int i=0;i<m;++i) {\n                auto [u,v]=edges[i];\n  \
    \              if(inside[u] && inside[v]) ++required;\n                else if(fixed[i]==EdgeOrientation::Forward\
    \ && inside[u]) ++required;\n                else if(fixed[i]==EdgeOrientation::Backward\
    \ && inside[v]) ++required;\n            }\n            assert(required>capacity);\n\
    \        };\n        const BoundedOutdegreeOrientation solver(n,edges,fixed);\n\
    \        const auto bounded=solver.orient(upper);\n        assert(bounded.feasible==feasible);\n\
    \        if(bounded.feasible) {\n            assert(fits(degree(bounded.reversed),upper)\
    \ && bounded.obstruction.empty());\n        } else certificate(bounded.obstruction,upper);\n\
    \        const auto minmax=solver.minimize_maximum();\n        assert(minmax.maximum_outdegree==optimum);\n\
    \        assert(fits(degree(minmax.reversed),std::vector<int>(n,optimum)));\n\
    \        if(optimum) certificate(minmax.obstruction_below,std::vector<int>(n,optimum-1));\n\
    \    }\n    constexpr int n=140000;\n    std::vector<std::pair<int,int>> edges;\n\
    \    for(int i=0;i+1<n;++i) edges.emplace_back(i,i+1);\n    const auto result=BoundedOutdegreeOrientation(n,edges).minimize_maximum();\n\
    \    assert(result.maximum_outdegree==1 && result.reversed.size()==edges.size());\n\
    \    assert(!BoundedOutdegreeOrientation(0,{}).minimize_maximum().maximum_outdegree);\n\
    }\n"
  dependsOn:
  - daily/graph/BoundedOutdegreeOrientation.hpp
  - daily/graph/MaxFlow.hpp
  - daily/graph/OutdegreeParityOrientation.hpp
  isVerificationFile: false
  path: tests/daily_bounded_outdegree_orientation.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_bounded_outdegree_orientation.cpp
layout: document
redirect_from:
- /library/tests/daily_bounded_outdegree_orientation.cpp
- /library/tests/daily_bounded_outdegree_orientation.cpp.html
title: tests/daily_bounded_outdegree_orientation.cpp
---
