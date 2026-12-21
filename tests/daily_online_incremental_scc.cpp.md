---
data:
  _extendedDependsOn:
  - icon: ':warning:'
    path: daily/graph/OnlineIncrementalSCC.hpp
    title: "\u8FBA\u8FFD\u52A0\u306B\u5BFE\u5FDC\u3059\u308B\u30AA\u30F3\u30E9\u30A4\
      \u30F3\u5F37\u9023\u7D50\u6210\u5206 (OnlineIncrementalSCC)"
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
  bundledCode: "#line 2 \"daily/graph/OnlineIncrementalSCC.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/OnlineIncrementalSCC.hpp.html\n\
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
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/OnlineIncrementalSCC.hpp\"\
    \n#include <numeric>\n#include <span>\n#include <stdexcept>\n#include <utility>\n\
    #line 11 \"daily/graph/OnlineIncrementalSCC.hpp\"\n\nnamespace eez::daily {\n\n\
    // Insertion-only SCC maintenance. An SCC's representative is an original\n//\
    \ vertex, and can change on a merge.\nclass OnlineIncrementalSCC {\n    std::vector<int>\
    \ rep,topo,rank;\n    std::vector<std::vector<int>> members_,out,in;\n    std::vector<std::pair<int,int>>\
    \ arcs; // Current condensation arcs, with duplicates.\n    std::vector<bool>\
    \ seen_f,seen_b;\n    std::vector<int> f,b,positions;\n    int count;\n\n    static\
    \ std::size_t checked(int n) {\n        if (n < 0) throw std::invalid_argument(\"\
    negative incremental SCC size\");\n        return n;\n    }\n    void check(int\
    \ v) const {\n        if (v < 0 || static_cast<std::size_t>(v) >= rep.size())\n\
    \            throw std::out_of_range(\"incremental SCC vertex\");\n    }\n   \
    \ void add(int u,int v) {\n        out[u].push_back(v); in[v].push_back(u);\n\
    \        arcs.emplace_back(u,v);\n    }\n    void rebuild() {\n        out = std::vector<std::vector<int>>(rep.size());\n\
    \        in = std::vector<std::vector<int>>(rep.size());\n        std::vector<std::pair<int,int>>\
    \ kept;\n        for (auto [u,v] : arcs) {\n            u = rep[u]; v = rep[v];\n\
    \            if (u != v) {\n                kept.emplace_back(u,v);\n        \
    \        out[u].push_back(v); in[v].push_back(u);\n            }\n        }\n\
    \        arcs = std::move(kept);\n        auto order = topological_sort(out);\n\
    \        if (!order.acyclic()) throw std::logic_error(\"cyclic SCC condensation\"\
    );\n        topo = std::move(order.order);\n        for (std::size_t i = 0; i\
    \ < topo.size(); ++i) rank[topo[i]] = static_cast<int>(i);\n    }\n\npublic:\n\
    \    explicit OnlineIncrementalSCC(int n)\n        : rep(checked(n)),topo(n),rank(n),members_(n),out(n),in(n),seen_f(n),seen_b(n),count(n)\
    \ {\n        std::iota(rep.begin(),rep.end(),0);\n        std::iota(topo.begin(),topo.end(),0);\n\
    \        std::iota(rank.begin(),rank.end(),0);\n        for (int v = 0; v < n;\
    \ ++v) members_[v].push_back(v);\n    }\n    int representative(int v) const {\
    \ check(v); return rep[v]; }\n    int component_count() const { return count;\
    \ }\n    int component_size(int v) const { return static_cast<int>(members_[representative(v)].size());\
    \ }\n    bool same(int u,int v) const { return representative(u) == representative(v);\
    \ }\n    std::span<const int> members(int v) const { return members_[representative(v)];\
    \ }\n\n    // Return the number of old components merged, or 0 if none.\n    int\
    \ insert(int u,int v) {\n        u = representative(u); v = representative(v);\n\
    \        if (u == v) return 0;\n        const int lo = rank[v],hi = rank[u];\n\
    \        if (hi < lo) { add(u,v); return 0; }\n\n        f.assign(1,v); seen_f[v]\
    \ = true;\n        for (std::size_t i = 0; i < f.size(); ++i)\n            for\
    \ (int w : out[f[i]]) if (rank[w] <= hi && !seen_f[w]) {\n                seen_f[w]\
    \ = true; f.push_back(w);\n            }\n        b.assign(1,u); seen_b[u] = true;\n\
    \        for (std::size_t i = 0; i < b.size(); ++i)\n            for (int w :\
    \ in[b[i]]) if (rank[w] >= lo && !seen_b[w]) {\n                seen_b[w] = true;\
    \ b.push_back(w);\n            }\n\n        if (seen_f[u]) {\n            int\
    \ start = u,merged = 0;\n            for (int x : b) if (seen_f[x] && members_[x].size()\
    \ > members_[start].size()) start = x;\n            for (int x : b) if (seen_f[x])\
    \ {\n                ++merged;\n                if (x == start) continue;\n  \
    \              for (int w : members_[x]) { rep[w] = start; members_[start].push_back(w);\
    \ }\n                std::vector<int>().swap(members_[x]);\n            }\n  \
    \          count -= merged-1;\n            for (int x : f) seen_f[x] = false;\n\
    \            for (int x : b) seen_b[x] = false;\n            // The new edge connects\
    \ two members of the merged SCC, so it\n            // does not need to be stored\
    \ in the new condensation.\n            rebuild();\n            return merged;\n\
    \        }\n        auto before = [&](int x,int y) { return rank[x] < rank[y];\
    \ };\n        std::sort(b.begin(),b.end(),before);\n        std::sort(f.begin(),f.end(),before);\n\
    \        positions.clear();\n        std::size_t i = 0,j = 0;\n        while (i\
    \ < b.size() || j < f.size()) {\n            if (j == f.size() || (i < b.size()\
    \ && before(b[i],f[j]))) positions.push_back(rank[b[i++]]);\n            else\
    \ positions.push_back(rank[f[j++]]);\n        }\n        i = 0;\n        for (int\
    \ x : b) { seen_b[x] = false; rank[x] = positions[i++]; topo[rank[x]] = x; }\n\
    \        for (int x : f) { seen_f[x] = false; rank[x] = positions[i++]; topo[rank[x]]\
    \ = x; }\n        add(u,v);\n        return 0;\n    }\n\n    std::vector<int>\
    \ component_order() const {\n        std::vector<int> answer;\n        answer.reserve(count);\n\
    \        for (int x : topo) if (rep[x] == x) answer.push_back(x);\n        return\
    \ answer;\n    }\n    std::vector<std::pair<int,int>> condensation_edges() const\
    \ {\n        std::vector<int> stamp(rep.size(),-1);\n        std::vector<std::pair<int,int>>\
    \ answer;\n        for (int u : topo) for (int v : out[u]) if (stamp[v] != u)\
    \ {\n            stamp[v] = u; answer.emplace_back(u,v);\n        }\n        return\
    \ answer;\n    }\n};\n\n} // namespace eez::daily\n#line 2 \"tests/daily_online_incremental_scc.cpp\"\
    \n#include <cassert>\n#include <random>\n#include <set>\n\nusing namespace eez::daily;\n\
    int main() {\n    using E=std::pair<int,int>;\n    std::mt19937 rng(543182);\n\
    \    assert(OnlineIncrementalSCC(0).component_order().empty());\n    for(int trial=0;trial<4500;++trial)\
    \ {\n        const int n=1+rng()%31;\n        OnlineIncrementalSCC a(n);\n   \
    \     std::vector<std::vector<int>> graph(n);\n        std::vector<int> old(n);\n\
    \        std::iota(old.begin(),old.end(),0);\n        int old_count=n;\n     \
    \   for(int q=0;q<63;++q) {\n            int u=rng()%n,v=rng()%n;\n          \
    \  if(trial%3==0 && q<47 && u>v)std::swap(u,v);\n            graph[u].push_back(v);\n\
    \            const int merged=a.insert(u,v);\n            std::vector<std::vector<bool>>\
    \ reach(n,std::vector<bool>(n));\n            for(int r=0;r<n;++r) {\n       \
    \         std::vector<int> todo{r};reach[r][r]=true;\n                for(std::size_t\
    \ i=0;i<todo.size();++i)for(int w:graph[todo[i]])if(!reach[r][w]){\n         \
    \           reach[r][w]=true;todo.push_back(w);\n                }\n         \
    \   }\n            std::set<int> all;\n            for(int x=0;x<n;++x) {\n  \
    \              const int p=a.representative(x);\n                assert(a.representative(p)==p);\n\
    \                all.insert(p);\n                int size=0;\n               \
    \ for(int y=0;y<n;++y) {\n                    const bool together=reach[x][y]&&reach[y][x];\n\
    \                    size+=together;\n                    assert(a.same(x,y)==together);\n\
    \                }\n                assert(a.component_size(x)==size);\n     \
    \           auto group=a.members(x);\n                assert(static_cast<int>(group.size())==size);\n\
    \                for(int y:group)assert(reach[x][y]&&reach[y][x]);\n         \
    \   }\n            const int count=all.size();\n            assert(a.component_count()==count\
    \ && merged==(count==old_count?0:old_count-count+1));\n            old_count=count;\n\
    \            std::set<E> expected;\n            std::vector<int> rank(n,-1);\n\
    \            const auto order=a.component_order();\n            assert(order.size()==all.size());\n\
    \            for(std::size_t j=0;j<order.size();++j)rank[order[j]]=j;\n      \
    \      for(int x=0;x<n;++x)for(int y:graph[x])if(!a.same(x,y)) {\n           \
    \     const E e{a.representative(x),a.representative(y)};\n                expected.insert(e);assert(rank[e.first]>=0&&rank[e.first]<rank[e.second]);\n\
    \            }\n            const auto arcs=a.condensation_edges();\n        \
    \    assert(arcs.size()==expected.size() && std::set<E>(arcs.begin(),arcs.end())==expected);\n\
    \        }\n    }\n    constexpr int n=160000;\n    OnlineIncrementalSCC chain(n);\n\
    \    for(int v=1;v<n;++v)if(v!=n/2)assert(chain.insert(v-1,v)==0);\n    assert(chain.insert(n-1,0)==0);\n\
    \    assert(chain.insert(n/2-1,n/2)==n);\n    assert(chain.component_count()==1&&chain.component_size(0)==n&&chain.condensation_edges().empty());\n\
    }\n"
  code: "#include \"../daily/graph/OnlineIncrementalSCC.hpp\"\n#include <cassert>\n\
    #include <random>\n#include <set>\n\nusing namespace eez::daily;\nint main() {\n\
    \    using E=std::pair<int,int>;\n    std::mt19937 rng(543182);\n    assert(OnlineIncrementalSCC(0).component_order().empty());\n\
    \    for(int trial=0;trial<4500;++trial) {\n        const int n=1+rng()%31;\n\
    \        OnlineIncrementalSCC a(n);\n        std::vector<std::vector<int>> graph(n);\n\
    \        std::vector<int> old(n);\n        std::iota(old.begin(),old.end(),0);\n\
    \        int old_count=n;\n        for(int q=0;q<63;++q) {\n            int u=rng()%n,v=rng()%n;\n\
    \            if(trial%3==0 && q<47 && u>v)std::swap(u,v);\n            graph[u].push_back(v);\n\
    \            const int merged=a.insert(u,v);\n            std::vector<std::vector<bool>>\
    \ reach(n,std::vector<bool>(n));\n            for(int r=0;r<n;++r) {\n       \
    \         std::vector<int> todo{r};reach[r][r]=true;\n                for(std::size_t\
    \ i=0;i<todo.size();++i)for(int w:graph[todo[i]])if(!reach[r][w]){\n         \
    \           reach[r][w]=true;todo.push_back(w);\n                }\n         \
    \   }\n            std::set<int> all;\n            for(int x=0;x<n;++x) {\n  \
    \              const int p=a.representative(x);\n                assert(a.representative(p)==p);\n\
    \                all.insert(p);\n                int size=0;\n               \
    \ for(int y=0;y<n;++y) {\n                    const bool together=reach[x][y]&&reach[y][x];\n\
    \                    size+=together;\n                    assert(a.same(x,y)==together);\n\
    \                }\n                assert(a.component_size(x)==size);\n     \
    \           auto group=a.members(x);\n                assert(static_cast<int>(group.size())==size);\n\
    \                for(int y:group)assert(reach[x][y]&&reach[y][x]);\n         \
    \   }\n            const int count=all.size();\n            assert(a.component_count()==count\
    \ && merged==(count==old_count?0:old_count-count+1));\n            old_count=count;\n\
    \            std::set<E> expected;\n            std::vector<int> rank(n,-1);\n\
    \            const auto order=a.component_order();\n            assert(order.size()==all.size());\n\
    \            for(std::size_t j=0;j<order.size();++j)rank[order[j]]=j;\n      \
    \      for(int x=0;x<n;++x)for(int y:graph[x])if(!a.same(x,y)) {\n           \
    \     const E e{a.representative(x),a.representative(y)};\n                expected.insert(e);assert(rank[e.first]>=0&&rank[e.first]<rank[e.second]);\n\
    \            }\n            const auto arcs=a.condensation_edges();\n        \
    \    assert(arcs.size()==expected.size() && std::set<E>(arcs.begin(),arcs.end())==expected);\n\
    \        }\n    }\n    constexpr int n=160000;\n    OnlineIncrementalSCC chain(n);\n\
    \    for(int v=1;v<n;++v)if(v!=n/2)assert(chain.insert(v-1,v)==0);\n    assert(chain.insert(n-1,0)==0);\n\
    \    assert(chain.insert(n/2-1,n/2)==n);\n    assert(chain.component_count()==1&&chain.component_size(0)==n&&chain.condensation_edges().empty());\n\
    }\n"
  dependsOn:
  - daily/graph/OnlineIncrementalSCC.hpp
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: false
  path: tests/daily_online_incremental_scc.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/daily_online_incremental_scc.cpp
layout: document
redirect_from:
- /library/tests/daily_online_incremental_scc.cpp
- /library/tests/daily_online_incremental_scc.cpp.html
title: tests/daily_online_incremental_scc.cpp
---
