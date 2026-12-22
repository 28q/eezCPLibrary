---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  - icon: ':warning:'
    path: fast/graph/PathCoverReachability.hpp
    title: "\u5C11\u6570\u306E\u30D1\u30B9\u306B\u5206\u304B\u308C\u305F DAG \u306E\
      \u5230\u9054\u5224\u5B9A\u30FB\u63A8\u79FB\u7C21\u7D04"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/PathCoverReachability.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/PathCoverReachability.hpp.html\n\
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
    }\n} // namespace eez::daily\n#line 6 \"fast/graph/PathCoverReachability.hpp\"\
    \n#include <limits>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #line 11 \"fast/graph/PathCoverReachability.hpp\"\n\nnamespace eez::fast {\n\n\
    // Reflexive reachability in a DAG partitioned into supplied directed paths.\n\
    // For each (source,path) store the first reachable position on that path.\nclass\
    \ PathCoverReachability {\n    int k_=0;\n    std::vector<int> path_, pos_, start_,\
    \ vertices_, first_, count_;\n    std::vector<std::pair<int,int>> reduction_;\n\
    \    static constexpr int none=std::numeric_limits<int>::max();\n    void vertex(int\
    \ u) const {\n        if (u<0 || static_cast<std::size_t>(u)>=path_.size())\n\
    \            throw std::out_of_range(\"path reachability vertex\");\n    }\n \
    \   std::size_t row(int u) const { return static_cast<std::size_t>(u)*k_; }\n\n\
    public:\n    PathCoverReachability(int n,std::span<const std::pair<int,int>> edges,\n\
    \                          std::span<const std::vector<int>> paths,\n        \
    \                  std::size_t max_table_bytes=std::numeric_limits<std::size_t>::max())\
    \ {\n        if (n<0 || paths.size()>static_cast<std::size_t>(n))\n          \
    \  throw std::invalid_argument(\"invalid DAG size or path count\");\n        k_=static_cast<int>(paths.size());\
    \ path_.assign(n,-1); pos_.resize(n);\n        std::vector<int> successor(n,-1);\n\
    \        start_.push_back(0);\n        for (int c=0;c<k_;++c) {\n            if\
    \ (paths[c].empty()) throw std::invalid_argument(\"empty cover path\");\n    \
    \        int previous=-1;\n            for (int v:paths[c]) {\n              \
    \  vertex(v);\n                if (path_[v]!=-1) throw std::invalid_argument(\"\
    duplicate cover vertex\");\n                path_[v]=c; pos_[v]=static_cast<int>(vertices_.size())-start_.back();\n\
    \                if (previous!=-1) successor[previous]=v;\n                vertices_.push_back(v);\
    \ previous=v;\n            }\n            start_.push_back(static_cast<int>(vertices_.size()));\n\
    \        }\n        if (vertices_.size()!=static_cast<std::size_t>(n))\n     \
    \       throw std::invalid_argument(\"incomplete path partition\");\n\n      \
    \  std::vector<std::vector<int>> out(n);\n        std::vector<int> backwards;\n\
    \        {\n            std::vector<std::vector<int>> incoming(n);\n         \
    \   for (auto [u,v]:edges) {\n                vertex(u); vertex(v); incoming[v].push_back(u);\n\
    \                if (successor[u]==v) successor[u]=-1;\n            }\n      \
    \      if (std::any_of(successor.begin(),successor.end(),[](int x){return x!=-1;}))\n\
    \                throw std::invalid_argument(\"missing cover path arc\");\n  \
    \          auto topo=eez::daily::topological_sort(incoming);\n            if (!topo.acyclic())\
    \ throw std::invalid_argument(\"cyclic path reachability input\");\n         \
    \   backwards=std::move(topo.order);\n            // Append destinations in topological\
    \ order, deduplicating equal arcs.\n            for (auto i=backwards.rbegin();i!=backwards.rend();++i)\
    \ for(int u:incoming[*i])\n                if (out[u].empty() || out[u].back()!=*i)\
    \ out[u].push_back(*i);\n        }\n        const std::size_t limit=std::min(first_.max_size(),max_table_bytes/sizeof(int));\n\
    \        if (k_ && static_cast<std::size_t>(n)>limit/static_cast<std::size_t>(k_))\n\
    \            throw std::length_error(\"path reachability table exceeds budget\"\
    );\n        first_.assign(static_cast<std::size_t>(n)*k_,none);\n        count_.resize(n);\n\
    \        for (int u:backwards) {\n            int* dest=first_.data()+row(u);\n\
    \            for (int v:out[u]) {\n                if (dest[path_[v]]<=pos_[v])\
    \ continue; // reached via earlier neighbor\n                reduction_.emplace_back(u,v);\n\
    \                const int* source=first_.data()+row(v);\n                for(int\
    \ c=0;c<k_;++c) dest[c]=std::min(dest[c],source[c]);\n            }\n        \
    \    // Adding the self-position too early would skip an essential own-path arc.\n\
    \            dest[path_[u]]=pos_[u];\n            for (int c=0;c<k_;++c) if (dest[c]!=none)\n\
    \                count_[u]+=start_[c+1]-start_[c]-dest[c];\n        }\n    }\n\
    \n    int path_count() const noexcept { return k_; }\n    bool reachable(int u,int\
    \ v) const {\n        vertex(u); vertex(v);\n        return first_[row(u)+path_[v]]<=pos_[v];\n\
    \    }\n    int reachable_count(int u) const { vertex(u); return count_[u]; }\n\
    \    std::span<const int> reachable_suffix(int u,int c) const {\n        vertex(u);\n\
    \        if (c<0 || c>=k_) throw std::out_of_range(\"cover path\");\n        const\
    \ int p=first_[row(u)+c];\n        if (p==none) return {};\n        return std::span<const\
    \ int>(vertices_).subspan(\n            static_cast<std::size_t>(start_[c]+p),static_cast<std::size_t>(start_[c+1]-start_[c]-p));\n\
    \    }\n    const std::vector<std::pair<int,int>>& reduction_edges() const noexcept\
    \ { return reduction_; }\n};\n\n} // namespace eez::fast\n#line 3 \"tests/path_cover_reachability.cpp\"\
    \n#include <cassert>\n#line 5 \"tests/path_cover_reachability.cpp\"\n#include\
    \ <numeric>\n#include <random>\n#line 9 \"tests/path_cover_reachability.cpp\"\n\
    \nusing Index=eez::fast::PathCoverReachability;\nusing Edges=std::vector<std::pair<int,int>>;\n\
    using Paths=std::vector<std::vector<int>>;\n\nstatic void check(int n,const Edges&\
    \ edges,const Paths& paths) {\n    const Index index(n,edges,paths);\n    assert(index.path_count()==static_cast<int>(paths.size()));\n\
    \    std::vector<std::vector<bool>> connected(n,std::vector<bool>(n));\n    for(auto\
    \ [u,v]:edges) connected[u][v]=true;\n    auto reach=connected;\n    for(int i=0;i<n;++i)\
    \ reach[i][i]=true;\n    for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)\n\
    \        reach[i][j]=reach[i][j] || (reach[i][k] && reach[k][j]);\n    Edges essential;\n\
    \    for(int i=0;i<n;++i) {\n        int count=0;\n        for(int j=0;j<n;++j)\
    \ {\n            assert(index.reachable(i,j)==reach[i][j]); count+=reach[i][j];\n\
    \            if (connected[i][j]) {\n                bool necessary=true;\n  \
    \              for(int k=0;k<n;++k) if(i!=k && k!=j && reach[i][k] && reach[k][j])\
    \ necessary=false;\n                if (necessary) essential.emplace_back(i,j);\n\
    \            }\n        }\n        assert(index.reachable_count(i)==count);\n\
    \        for (std::size_t c=0;c<paths.size();++c) {\n            std::vector<int>\
    \ expected;\n            for(int v:paths[c]) if(reach[i][v]) expected.push_back(v);\n\
    \            auto suffix=index.reachable_suffix(i,static_cast<int>(c));\n    \
    \        assert(std::equal(expected.begin(),expected.end(),suffix.begin(),suffix.end()));\n\
    \        }\n    }\n    auto got=index.reduction_edges(); std::sort(got.begin(),got.end());\n\
    \    assert(got==essential);\n}\n\ntemplate<class Error,class Fn> static void\
    \ rejects(Fn f) {\n    bool bad=false;\n    try { f(); } catch (const Error&)\
    \ { bad=true; } assert(bad);\n}\nint main() {\n    check(0,{},{}); check(3,{},{{1},{0},{2}});\n\
    \    check(4,{{1,3},{3,2},{1,2},{2,0},{1,0},{3,0},{3,0}},{{1,3,2},{0}});\n   \
    \ // The first vertex's second path becomes reachable only via the next vertex\
    \ on its own path.\n    check(4,{{0,2},{2,3},{3,1}},{{0,2},{3,1}});\n    rejects<std::invalid_argument>([]{Index\
    \ k(-1,{},{});});\n    rejects<std::invalid_argument>([]{Index k(2,Edges{{0,1}},Paths{{},{0,1}});});\n\
    \    rejects<std::invalid_argument>([]{Index k(2,{},Paths{{0}});});\n    rejects<std::invalid_argument>([]{Index\
    \ k(2,{},Paths{{0},{0}});});\n    rejects<std::invalid_argument>([]{Index k(2,{},Paths{{0,1}});});\n\
    \    rejects<std::invalid_argument>([]{Index k(2,Edges{{0,1},{1,0}},Paths{{0,1}});});\n\
    \    rejects<std::out_of_range>([]{Index k(2,Edges{{0,2}},Paths{{0},{1}});});\n\
    \    rejects<std::out_of_range>([]{Index k(1,{},Paths{{-1}});});\n    rejects<std::length_error>([]{Index\
    \ k(2,{},Paths{{0},{1}},4*sizeof(int)-1);});\n    const Index one(2,Edges{{0,1}},Paths{{0},{1}},4*sizeof(int));\n\
    \    rejects<std::out_of_range>([&]{one.reachable(0,2);});\n    rejects<std::out_of_range>([&]{one.reachable_count(-1);});\n\
    \    rejects<std::out_of_range>([&]{one.reachable_suffix(1,-1);});\n    std::mt19937\
    \ g(16049);\n    for(int t=0;t<500;++t) {\n        const int n=1+int(g()%22),\
    \ k=1+int(g()%n);\n        std::vector<int> topo(n); std::iota(topo.begin(),topo.end(),0);\
    \ std::shuffle(topo.begin(),topo.end(),g);\n        Paths paths(k);\n        for(int\
    \ i=0;i<n;++i) paths[(i<k?i:static_cast<int>(g()%k))].push_back(topo[i]);\n  \
    \      Edges e;\n        for(const auto& p:paths) for(std::size_t j=1;j<p.size();++j)\
    \ e.emplace_back(p[j-1],p[j]);\n        const int rate=int(g()%80);\n        for(int\
    \ i=0;i<n;++i) for(int j=i+1;j<n;++j) if(int(g()%100)<rate) {\n            e.emplace_back(topo[i],topo[j]);\n\
    \            if ((g()&7)==0) e.push_back(e.back());\n        }\n        std::shuffle(paths.begin(),paths.end(),g);\
    \ std::shuffle(e.begin(),e.end(),g);\n        check(n,e,paths);\n    }\n    const\
    \ int n=150000;\n    Paths chain(1); chain[0].resize(n); std::iota(chain[0].begin(),chain[0].end(),0);\n\
    \    Edges arc;\n    for(int u=n-2;u>=0;--u) {if(u+2<n) arc.emplace_back(u,u+2);arc.emplace_back(u,u+1);}\n\
    \    Index index(n,arc,chain);\n    assert(index.reduction_edges().size()==static_cast<std::size_t>(n-1));\n\
    \    for(int i=0;i<n;i+=13) { assert(index.reachable_count(i)==n-i); assert(index.reachable_suffix(i,0).front()==i);\
    \ }\n}\n"
  code: "#include \"../fast/graph/PathCoverReachability.hpp\"\n#include <algorithm>\n\
    #include <cassert>\n#include <cstddef>\n#include <numeric>\n#include <random>\n\
    #include <stdexcept>\n#include <vector>\n\nusing Index=eez::fast::PathCoverReachability;\n\
    using Edges=std::vector<std::pair<int,int>>;\nusing Paths=std::vector<std::vector<int>>;\n\
    \nstatic void check(int n,const Edges& edges,const Paths& paths) {\n    const\
    \ Index index(n,edges,paths);\n    assert(index.path_count()==static_cast<int>(paths.size()));\n\
    \    std::vector<std::vector<bool>> connected(n,std::vector<bool>(n));\n    for(auto\
    \ [u,v]:edges) connected[u][v]=true;\n    auto reach=connected;\n    for(int i=0;i<n;++i)\
    \ reach[i][i]=true;\n    for(int k=0;k<n;++k) for(int i=0;i<n;++i) for(int j=0;j<n;++j)\n\
    \        reach[i][j]=reach[i][j] || (reach[i][k] && reach[k][j]);\n    Edges essential;\n\
    \    for(int i=0;i<n;++i) {\n        int count=0;\n        for(int j=0;j<n;++j)\
    \ {\n            assert(index.reachable(i,j)==reach[i][j]); count+=reach[i][j];\n\
    \            if (connected[i][j]) {\n                bool necessary=true;\n  \
    \              for(int k=0;k<n;++k) if(i!=k && k!=j && reach[i][k] && reach[k][j])\
    \ necessary=false;\n                if (necessary) essential.emplace_back(i,j);\n\
    \            }\n        }\n        assert(index.reachable_count(i)==count);\n\
    \        for (std::size_t c=0;c<paths.size();++c) {\n            std::vector<int>\
    \ expected;\n            for(int v:paths[c]) if(reach[i][v]) expected.push_back(v);\n\
    \            auto suffix=index.reachable_suffix(i,static_cast<int>(c));\n    \
    \        assert(std::equal(expected.begin(),expected.end(),suffix.begin(),suffix.end()));\n\
    \        }\n    }\n    auto got=index.reduction_edges(); std::sort(got.begin(),got.end());\n\
    \    assert(got==essential);\n}\n\ntemplate<class Error,class Fn> static void\
    \ rejects(Fn f) {\n    bool bad=false;\n    try { f(); } catch (const Error&)\
    \ { bad=true; } assert(bad);\n}\nint main() {\n    check(0,{},{}); check(3,{},{{1},{0},{2}});\n\
    \    check(4,{{1,3},{3,2},{1,2},{2,0},{1,0},{3,0},{3,0}},{{1,3,2},{0}});\n   \
    \ // The first vertex's second path becomes reachable only via the next vertex\
    \ on its own path.\n    check(4,{{0,2},{2,3},{3,1}},{{0,2},{3,1}});\n    rejects<std::invalid_argument>([]{Index\
    \ k(-1,{},{});});\n    rejects<std::invalid_argument>([]{Index k(2,Edges{{0,1}},Paths{{},{0,1}});});\n\
    \    rejects<std::invalid_argument>([]{Index k(2,{},Paths{{0}});});\n    rejects<std::invalid_argument>([]{Index\
    \ k(2,{},Paths{{0},{0}});});\n    rejects<std::invalid_argument>([]{Index k(2,{},Paths{{0,1}});});\n\
    \    rejects<std::invalid_argument>([]{Index k(2,Edges{{0,1},{1,0}},Paths{{0,1}});});\n\
    \    rejects<std::out_of_range>([]{Index k(2,Edges{{0,2}},Paths{{0},{1}});});\n\
    \    rejects<std::out_of_range>([]{Index k(1,{},Paths{{-1}});});\n    rejects<std::length_error>([]{Index\
    \ k(2,{},Paths{{0},{1}},4*sizeof(int)-1);});\n    const Index one(2,Edges{{0,1}},Paths{{0},{1}},4*sizeof(int));\n\
    \    rejects<std::out_of_range>([&]{one.reachable(0,2);});\n    rejects<std::out_of_range>([&]{one.reachable_count(-1);});\n\
    \    rejects<std::out_of_range>([&]{one.reachable_suffix(1,-1);});\n    std::mt19937\
    \ g(16049);\n    for(int t=0;t<500;++t) {\n        const int n=1+int(g()%22),\
    \ k=1+int(g()%n);\n        std::vector<int> topo(n); std::iota(topo.begin(),topo.end(),0);\
    \ std::shuffle(topo.begin(),topo.end(),g);\n        Paths paths(k);\n        for(int\
    \ i=0;i<n;++i) paths[(i<k?i:static_cast<int>(g()%k))].push_back(topo[i]);\n  \
    \      Edges e;\n        for(const auto& p:paths) for(std::size_t j=1;j<p.size();++j)\
    \ e.emplace_back(p[j-1],p[j]);\n        const int rate=int(g()%80);\n        for(int\
    \ i=0;i<n;++i) for(int j=i+1;j<n;++j) if(int(g()%100)<rate) {\n            e.emplace_back(topo[i],topo[j]);\n\
    \            if ((g()&7)==0) e.push_back(e.back());\n        }\n        std::shuffle(paths.begin(),paths.end(),g);\
    \ std::shuffle(e.begin(),e.end(),g);\n        check(n,e,paths);\n    }\n    const\
    \ int n=150000;\n    Paths chain(1); chain[0].resize(n); std::iota(chain[0].begin(),chain[0].end(),0);\n\
    \    Edges arc;\n    for(int u=n-2;u>=0;--u) {if(u+2<n) arc.emplace_back(u,u+2);arc.emplace_back(u,u+1);}\n\
    \    Index index(n,arc,chain);\n    assert(index.reduction_edges().size()==static_cast<std::size_t>(n-1));\n\
    \    for(int i=0;i<n;i+=13) { assert(index.reachable_count(i)==n-i); assert(index.reachable_suffix(i,0).front()==i);\
    \ }\n}\n"
  dependsOn:
  - fast/graph/PathCoverReachability.hpp
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: tests/path_cover_reachability.cpp
  requiredBy: []
  timestamp: '2026-12-22 12:15:46+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/path_cover_reachability.cpp
layout: document
redirect_from:
- /library/tests/path_cover_reachability.cpp
- /library/tests/path_cover_reachability.cpp.html
title: tests/path_cover_reachability.cpp
---
