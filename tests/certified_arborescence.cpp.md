---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/CertifiedArborescence.hpp
    title: "\u6700\u9069\u6027\u8A3C\u660E\u4ED8\u304D\u6709\u5411\u6700\u5C0F\u5168\
      \u57DF\u6728"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/CertifiedArborescence.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/CertifiedArborescence.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast::arborescence\
    \ {\nusing Wide = __int128_t;\nstruct Edge { int from,to; long long cost; };\n\
    struct Result {\n    bool feasible;\n    Wide cost;\n    std::vector<int> incoming,\
    \ parent;\n    std::vector<Wide> price;\n    std::vector<int> blocked;\n};\n\n\
    namespace detail {\nstruct Heap {\n    struct Node { Wide key = 0, shift = 0;\
    \ int l = 0, r = 0, rank = 0; };\n    std::vector<Node> a;\n    explicit Heap(std::size_t\
    \ m): a(m+1) {}\n    void add(int v,Wide change) {\n        if (v) { a[v].key\
    \ += change; a[v].shift += change; }\n    }\n    void push(int v) {\n        add(a[v].l,a[v].shift);\n\
    \        add(a[v].r,a[v].shift);\n        a[v].shift = 0;\n    }\n    int meld(int\
    \ x,int y) {\n        if (!x || !y) return x ? x : y;\n        if (a[x].key >\
    \ a[y].key || (a[x].key == a[y].key && x > y))\n            std::swap(x,y);\n\
    \        push(x);\n        auto& t = a[x];\n        t.r = meld(t.r,y);\n     \
    \   if (a[t.l].rank < a[t.r].rank) std::swap(t.l,t.r);\n        t.rank = a[t.r].rank+1;\n\
    \        return x;\n    }\n    int pop(int x) {\n        push(x);\n        return\
    \ meld(a[x].l,a[x].r);\n    }\n};\n\n// Original vertices use union-by-size. A\
    \ representative records the\n// current node of the laminar contraction forest,\
    \ not its DSU index.\nstruct Components {\n    std::vector<int> p, owner, rep;\n\
    \    explicit Components(int n): p(n,-1), owner(n), rep(2*n) {\n        for (int\
    \ v = 0; v < n; ++v) owner[v] = rep[v] = v;\n    }\n    int current(int x) {\n\
    \        while (p[x] >= 0) {\n            if (p[p[x]] >= 0) p[x] = p[p[x]];\n\
    \            x = p[x];\n        }\n        return owner[x];\n    }\n    void unite(int\
    \ node,int child,bool first) {\n        int b = rep[child];\n        if (!first)\
    \ {\n            int a = rep[node];\n            if (p[b] > p[a]) std::swap(a,b);\n\
    \            p[b] += p[a];\n            p[a] = b;\n        }\n        rep[node]\
    \ = b;\n        owner[b] = node;\n    }\n};\n} // namespace detail\n\n// Out-arborescence\
    \ rooted at root. Loops and edges to root are ignored,\n// including in the dual\
    \ certificate. Internal IDs represent contracted cycles.\ninline Result solve(int\
    \ n,int root,const std::vector<Edge>& edges) {\n    if (n <= 0) throw std::invalid_argument(\"\
    empty graph\");\n    if (root < 0 || root >= n) throw std::out_of_range(\"root\"\
    );\n    if (n > std::numeric_limits<int>::max()/2 ||\n        edges.size() >=\
    \ std::size_t(std::numeric_limits<int>::max()))\n        throw std::length_error(\"\
    graph too large\");\n\n    detail::Heap pq(edges.size());\n    detail::Components\
    \ dsu(n);\n    std::vector<int> heap(2*n), parent(2*n,-1), pick(2*n,-1);\n   \
    \ std::vector<int> head(2*n,-1), next(2*n,-1), size(2*n), seen(2*n);\n    std::vector<Wide>\
    \ price(2*n);\n    for (int v = 0; v < n; ++v) size[v] = 1;\n    for (int i =\
    \ 0; i < int(edges.size()); ++i) {\n        auto [u,v,w] = edges[i];\n       \
    \ if (u < 0 || u >= n || v < 0 || v >= n) throw std::out_of_range(\"edge endpoint\"\
    );\n        if (u == v || v == root) continue;\n        pq.a[i+1].key = w;\n \
    \       pq.a[i+1].rank = 1;\n        heap[v] = pq.meld(heap[v],i+1);\n    }\n\n\
    \    seen[root] = -1;\n    int count = n;\n    std::vector<int> path;\n    for\
    \ (int start = 0; start < n; ++start) {\n        int v = dsu.current(start);\n\
    \        path.clear();\n        while (!seen[v]) {\n            path.push_back(v);\n\
    \            seen[v] = start+1;\n            // Each discarded arc is permanently\
    \ internal to a contraction.\n            int h = heap[v];\n            while\
    \ (h && dsu.current(edges[h-1].from) == v) h = pq.pop(h);\n            if (!h)\
    \ {\n                std::vector<int> blocked;\n                for (int x = 0;\
    \ x < n; ++x)\n                    if (dsu.current(x) == v) blocked.push_back(x);\n\
    \                return {false,0,{},{},{},std::move(blocked)};\n            }\n\
    \            pick[v] = h-1;\n            price[v] = pq.a[h].key;\n           \
    \ heap[v] = pq.pop(h);\n            pq.add(heap[v],-price[v]);\n            int\
    \ u = dsu.current(edges[h-1].from);\n            if (seen[u] != start+1) {\n \
    \               v = u;\n                continue;\n            }\n           \
    \ // The selected incoming arcs close a cycle on the path suffix.\n          \
    \  int c = count++;\n            while (true) {\n                int x = path.back();\n\
    \                path.pop_back();\n                dsu.unite(c,x,head[c] < 0);\n\
    \                parent[x] = c;\n                next[x] = head[c];\n        \
    \        head[c] = x;\n                size[c] += size[x];\n                heap[c]\
    \ = pq.meld(heap[c],heap[x]);\n                if (x == u) break;\n          \
    \  }\n            v = c;\n        }\n    }\n\n    // Number each tree's leaves\
    \ consecutively. The incoming arc of a cycle\n    // replaces precisely the selected\
    \ arc at the child containing its target.\n    std::vector<int> lo(count);\n \
    \   for (int x = count-1; x >= n; --x) {\n        int pos = lo[x];\n        for\
    \ (int y = head[x]; y >= 0; y = next[y]) {\n            lo[y] = pos;\n       \
    \     pos += size[y];\n        }\n    }\n    for (int x = count-1; x >= n; --x)\
    \ {\n        int target = lo[edges[pick[x]].to];\n        for (int y = head[x];\
    \ y >= 0; y = next[y])\n            if (lo[y] <= target && target < lo[y]+size[y])\
    \ {\n                pick[y] = pick[x];\n                break;\n            }\n\
    \    }\n    pick.resize(n);\n    parent.resize(count);\n    price.resize(count);\n\
    \    Wide cost = 0;\n    for (int id : pick) if (id >= 0) cost += edges[id].cost;\n\
    \    return {true,cost,std::move(pick),std::move(parent),std::move(price),{}};\n\
    }\n} // namespace eez::fast::arborescence\n#line 2 \"tests/certified_arborescence.cpp\"\
    \n#include <cassert>\n#include <climits>\n#include <optional>\n#include <random>\n\
    \nnamespace A = eez::fast::arborescence;\nusing Edges = std::vector<A::Edge>;\n\
    using W = A::Wide;\n\nstatic std::optional<W> enumerate(int n,int root,const Edges&\
    \ e) {\n    std::vector<std::vector<int>> adj(n);\n    for (int i = 0; i < int(e.size());\
    \ ++i) if (e[i].from != e[i].to) adj[e[i].to].push_back(i);\n    std::vector<int>\
    \ pred(n,-1);\n    std::optional<W> best;\n    auto dfs = [&](auto&& self,int\
    \ i,W total)->void {\n        if (i == n) {\n            for (int v = 0; v < n;\
    \ ++v) {\n                int x = v, step = 0;\n                while (x != root\
    \ && step < n) { x = pred[x]; ++step; }\n                if (x != root) return;\n\
    \            }\n            if (!best || total < *best) best = total;\n      \
    \  } else if (i == root) self(self,i+1,total);\n        else for (int id : adj[i])\
    \ {\n            pred[i] = e[id].from;\n            self(self,i+1,total+e[id].cost);\n\
    \        }\n    };\n    dfs(dfs,0,0);\n    return best;\n}\n\nstatic void check(int\
    \ n,int root,const Edges& e) {\n    auto d = A::solve(n,root,e);\n    auto best\
    \ = enumerate(n,root,e);\n    assert(d.feasible == best.has_value());\n    if\
    \ (!best) {\n        assert(!d.blocked.empty() && d.incoming.empty() && d.price.empty()\
    \ && d.parent.empty());\n        std::vector<bool> z(n);\n        for (int v :\
    \ d.blocked) { assert(v >= 0 && v < n && v != root && !z[v]); z[v] = true; }\n\
    \        for (auto a : e) if (z[a.to]) assert(z[a.from]);\n        return;\n \
    \   }\n    assert(d.blocked.empty() && d.cost == *best && d.incoming[root] ==\
    \ -1);\n    assert(int(d.incoming.size()) == n && d.price.size() == d.parent.size());\n\
    \    assert(d.price[root] == 0 && d.parent[root] == -1);\n    const int count\
    \ = int(d.parent.size());\n    W sum = 0, dual = 0;\n    for (int x = 0; x < count;\
    \ ++x) {\n        int p = d.parent[x];\n        assert(p == -1 || (n <= p && x\
    \ < p && p < count));\n        if (x >= n) assert(d.price[x] >= 0);\n        dual\
    \ += d.price[x];\n    }\n    for (int v = 0; v < n; ++v) if (v != root) {\n  \
    \      int x = v, step = 0;\n        while (x != root && step < n) {\n       \
    \     int id = d.incoming[x];assert(id >= 0 && id < int(e.size()) && e[id].to\
    \ == x);\n            x = e[id].from;\n            ++step;\n        }\n      \
    \  assert(x == root);\n        sum += e[d.incoming[v]].cost;\n    }\n    assert(sum\
    \ == dual && sum == d.cost);\n    for (int i = 0; i < int(e.size()); ++i) {\n\
    \        auto [u,v,w] = e[i];\n        if (u == v || v == root) continue;\n  \
    \      std::vector<bool> seen(count);\n        for (int j = u; j != -1; j = d.parent[j])\
    \ seen[j] = true;\n        W z = 0;\n        for (int j = v; j != -1 && !seen[j];\
    \ j = d.parent[j]) z += d.price[j];\n        assert(z <= w);\n        if (d.incoming[v]\
    \ == i) assert(z == w);\n    }\n}\ntemplate<class E,class F> static void rejects(F\
    \ f) {\n    try { f(); } catch (const E&) { return; }\n    assert(false);\n}\n\
    int main() {\n    std::mt19937 rng(745819);\n    for (int t = 0; t < 3800; ++t)\
    \ {\n        int n = 1+int(rng()%7), m = int(rng()%20), root = int(rng()%n);\n\
    \        Edges e;\n        for (int j = 0; j < m; ++j)\n            e.push_back({int(rng()%n),int(rng()%n),int(rng()%51)-25});\n\
    \        check(n,root,e);\n    }\n    check(4,0,{{0,1,LLONG_MAX},{1,2,LLONG_MIN},{2,1,LLONG_MIN},{1,3,LLONG_MAX}});\n\
    \    check(3,0,{{1,2,-1},{2,1,-1},{1,0,LLONG_MIN},{2,2,LLONG_MIN}});\n    check(1,0,{{0,0,LLONG_MIN}});\n\
    \    const int n = 100000;\n    Edges e;\n    for (int i = 2; i < n; ++i) { e.push_back({i-1,i,0});\
    \ e.push_back({i,1,i-2}); }\n    e.push_back({0,1,n});\n    auto d = A::solve(n,0,e);\n\
    \    assert(d.feasible && d.cost == n && int(d.parent.size()) == 2*n-2);\n   \
    \ for (int i = 2; i < n; ++i) assert(e[d.incoming[i]].from == i-1);\n    rejects<std::invalid_argument>([]{A::solve(0,0,{});});\n\
    \    rejects<std::out_of_range>([]{A::solve(2,-1,{});});\n    rejects<std::out_of_range>([]{A::solve(2,1,{{0,2,0}});});\n\
    \    rejects<std::length_error>([]{A::solve(INT_MAX,0,{});});\n}\n"
  code: "#include \"../fast/graph/CertifiedArborescence.hpp\"\n#include <cassert>\n\
    #include <climits>\n#include <optional>\n#include <random>\n\nnamespace A = eez::fast::arborescence;\n\
    using Edges = std::vector<A::Edge>;\nusing W = A::Wide;\n\nstatic std::optional<W>\
    \ enumerate(int n,int root,const Edges& e) {\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (int i = 0; i < int(e.size()); ++i) if (e[i].from != e[i].to)\
    \ adj[e[i].to].push_back(i);\n    std::vector<int> pred(n,-1);\n    std::optional<W>\
    \ best;\n    auto dfs = [&](auto&& self,int i,W total)->void {\n        if (i\
    \ == n) {\n            for (int v = 0; v < n; ++v) {\n                int x =\
    \ v, step = 0;\n                while (x != root && step < n) { x = pred[x]; ++step;\
    \ }\n                if (x != root) return;\n            }\n            if (!best\
    \ || total < *best) best = total;\n        } else if (i == root) self(self,i+1,total);\n\
    \        else for (int id : adj[i]) {\n            pred[i] = e[id].from;\n   \
    \         self(self,i+1,total+e[id].cost);\n        }\n    };\n    dfs(dfs,0,0);\n\
    \    return best;\n}\n\nstatic void check(int n,int root,const Edges& e) {\n \
    \   auto d = A::solve(n,root,e);\n    auto best = enumerate(n,root,e);\n    assert(d.feasible\
    \ == best.has_value());\n    if (!best) {\n        assert(!d.blocked.empty() &&\
    \ d.incoming.empty() && d.price.empty() && d.parent.empty());\n        std::vector<bool>\
    \ z(n);\n        for (int v : d.blocked) { assert(v >= 0 && v < n && v != root\
    \ && !z[v]); z[v] = true; }\n        for (auto a : e) if (z[a.to]) assert(z[a.from]);\n\
    \        return;\n    }\n    assert(d.blocked.empty() && d.cost == *best && d.incoming[root]\
    \ == -1);\n    assert(int(d.incoming.size()) == n && d.price.size() == d.parent.size());\n\
    \    assert(d.price[root] == 0 && d.parent[root] == -1);\n    const int count\
    \ = int(d.parent.size());\n    W sum = 0, dual = 0;\n    for (int x = 0; x < count;\
    \ ++x) {\n        int p = d.parent[x];\n        assert(p == -1 || (n <= p && x\
    \ < p && p < count));\n        if (x >= n) assert(d.price[x] >= 0);\n        dual\
    \ += d.price[x];\n    }\n    for (int v = 0; v < n; ++v) if (v != root) {\n  \
    \      int x = v, step = 0;\n        while (x != root && step < n) {\n       \
    \     int id = d.incoming[x];assert(id >= 0 && id < int(e.size()) && e[id].to\
    \ == x);\n            x = e[id].from;\n            ++step;\n        }\n      \
    \  assert(x == root);\n        sum += e[d.incoming[v]].cost;\n    }\n    assert(sum\
    \ == dual && sum == d.cost);\n    for (int i = 0; i < int(e.size()); ++i) {\n\
    \        auto [u,v,w] = e[i];\n        if (u == v || v == root) continue;\n  \
    \      std::vector<bool> seen(count);\n        for (int j = u; j != -1; j = d.parent[j])\
    \ seen[j] = true;\n        W z = 0;\n        for (int j = v; j != -1 && !seen[j];\
    \ j = d.parent[j]) z += d.price[j];\n        assert(z <= w);\n        if (d.incoming[v]\
    \ == i) assert(z == w);\n    }\n}\ntemplate<class E,class F> static void rejects(F\
    \ f) {\n    try { f(); } catch (const E&) { return; }\n    assert(false);\n}\n\
    int main() {\n    std::mt19937 rng(745819);\n    for (int t = 0; t < 3800; ++t)\
    \ {\n        int n = 1+int(rng()%7), m = int(rng()%20), root = int(rng()%n);\n\
    \        Edges e;\n        for (int j = 0; j < m; ++j)\n            e.push_back({int(rng()%n),int(rng()%n),int(rng()%51)-25});\n\
    \        check(n,root,e);\n    }\n    check(4,0,{{0,1,LLONG_MAX},{1,2,LLONG_MIN},{2,1,LLONG_MIN},{1,3,LLONG_MAX}});\n\
    \    check(3,0,{{1,2,-1},{2,1,-1},{1,0,LLONG_MIN},{2,2,LLONG_MIN}});\n    check(1,0,{{0,0,LLONG_MIN}});\n\
    \    const int n = 100000;\n    Edges e;\n    for (int i = 2; i < n; ++i) { e.push_back({i-1,i,0});\
    \ e.push_back({i,1,i-2}); }\n    e.push_back({0,1,n});\n    auto d = A::solve(n,0,e);\n\
    \    assert(d.feasible && d.cost == n && int(d.parent.size()) == 2*n-2);\n   \
    \ for (int i = 2; i < n; ++i) assert(e[d.incoming[i]].from == i-1);\n    rejects<std::invalid_argument>([]{A::solve(0,0,{});});\n\
    \    rejects<std::out_of_range>([]{A::solve(2,-1,{});});\n    rejects<std::out_of_range>([]{A::solve(2,1,{{0,2,0}});});\n\
    \    rejects<std::length_error>([]{A::solve(INT_MAX,0,{});});\n}\n"
  dependsOn:
  - fast/graph/CertifiedArborescence.hpp
  isVerificationFile: false
  path: tests/certified_arborescence.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/certified_arborescence.cpp
layout: document
redirect_from:
- /library/tests/certified_arborescence.cpp
- /library/tests/certified_arborescence.cpp.html
title: tests/certified_arborescence.cpp
---
