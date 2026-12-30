---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/DynamicStarCut.hpp
    title: "1\u9802\u70B9\u306B\u63A5\u7D9A\u3059\u308B\u8FBA\u306E\u5BB9\u91CF\u66F4\
      \u65B0\u3068\u5927\u57DF\u6700\u5C0F\u30AB\u30C3\u30C8"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/DynamicStarCut.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/DynamicStarCut.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <cstdint>\n#include <limits>\n\
    #include <stdexcept>\n#include <utility>\n#include <vector>\n\nnamespace eez::fast\
    \ {\n\n// Undirected nonnegative graph with one extra hub. Only spokes may change.\n\
    // Static candidates via Nagamochi's minimum degree ordering (TR 2007-006, Thm\
    \ 7).\nclass DynamicStarCut {\npublic:\n    struct Edge { int u, v; long long\
    \ weight; };\n    using Wide = __int128_t;\n\nprivate:\n    struct Node {\n  \
    \      int parent = -1, heavy = -1, light = -1;\n        int leaves = 1, head\
    \ = -1, in = -1;\n    };\n    struct Best { Wide cost; int id; };\n    std::vector<long\
    \ long> spoke_;\n    std::vector<Node> nodes_;\n    std::vector<int> order_;\n\
    \    std::vector<Best> best_;\n    std::vector<Wide> lazy_;\n\n    // Indexed\
    \ heap on residual weighted degree. Only decrease-key and pop.\n    struct Peeling\
    \ {\n        std::vector<Wide> d;\n        std::vector<int> q, pos, head, next;\n\
    \        Peeling(int n,int m): d(2*n), pos(2*n), head(2*n), next(2*m) {}\n   \
    \     void place(int i,int v) { q[i] = v; pos[v] = i; }\n        void down(int\
    \ i,int v) {\n            for (int j = i*2+1; j < int(q.size()); j = i*2+1) {\n\
    \                if (j+1 < int(q.size()) && d[q[j+1]] < d[q[j]]) ++j;\n      \
    \          if (d[v] <= d[q[j]]) break;\n                place(i,q[j]);\n     \
    \           i = j;\n            }\n            place(i,v);\n        }\n      \
    \  void decrease(int v,long long w) {\n            d[v] -= w;\n            int\
    \ i = pos[v];\n            while (i && d[v] < d[q[(i-1)/2]]) {\n             \
    \   place(i,q[(i-1)/2]);\n                i = (i-1)/2;\n            }\n      \
    \      place(i,v);\n        }\n        std::pair<int,int> flat_pair(const std::vector<int>&\
    \ live,\n                                     const std::vector<Edge>& edges,\n\
    \                                     const std::vector<Wide>& cut) {\n      \
    \      q = live;\n            for (int i = 0; i < int(q.size()); ++i) {\n    \
    \            int v = q[i];\n                d[v] = cut[v];\n                pos[v]\
    \ = i;\n                head[v] = -1;\n            }\n            for (int i =\
    \ 0; i < int(edges.size()); ++i) {\n                auto [u,v,w] = edges[i];\n\
    \                next[2*i] = std::exchange(head[u],2*i);\n                next[2*i+1]\
    \ = std::exchange(head[v],2*i+1);\n            }\n            for (int i = int(q.size())/2;\
    \ i-- > 0;) down(i,q[i]);\n            while (q.size() > 2) {\n              \
    \  int x = q[0], last = q.back();\n                q.pop_back();\n           \
    \     pos[x] = -1;\n                down(0,last);\n                for (int i\
    \ = head[x]; i >= 0; i = next[i]) {\n                    auto [u,v,w] = edges[i/2];\n\
    \                    int y = i%2 ? u : v;\n                    if (pos[y] >= 0)\
    \ decrease(y,w);\n                }\n            }\n            return {q[0],q[1]};\n\
    \        }\n    };\n\n    // Every smallest optimal shore lies in one positive-edge\
    \ component.\n    // A flat pair cannot split a nonsingleton extreme shore in\
    \ the quotient.\n    std::vector<Wide> candidates(const std::vector<Edge>& edges)\
    \ {\n        const int n = int(spoke_.size());\n        std::vector<int> p(n,-1);\n\
    \        auto root = [&](int v) {\n            while (p[v] >= 0) {\n         \
    \       if (p[p[v]] >= 0) p[v] = p[p[v]];\n                v = p[v];\n       \
    \     }\n            return v;\n        };\n        std::vector<Wide> cut(2*n),\
    \ value(spoke_.begin(),spoke_.end());\n        for (auto [u,v,w] : edges) {\n\
    \            check(u); check(v);\n            if (w < 0) throw std::invalid_argument(\"\
    negative edge\");\n            if (!w || u == v) continue;\n            cut[u]\
    \ += w;\n            cut[v] += w;\n            u = root(u); v = root(v);\n   \
    \         if (u == v) continue;\n            if (p[u] > p[v]) std::swap(u,v);\n\
    \            p[u] += p[v];\n            p[v] = u;\n        }\n        std::vector<std::vector<int>>\
    \ groups(n);\n        std::vector<std::vector<Edge>> buckets(n);\n        for\
    \ (int i = 0; i < n; ++i) groups[root(i)].push_back(i);\n        for (auto e :\
    \ edges) if (e.weight && e.u != e.v)\n            buckets[root(e.u)].push_back(e);\n\
    \n        nodes_.resize(n);\n        Peeling peel(n,int(edges.size()));\n    \
    \    for (int i = 0; i < n; ++i) {\n            auto& live = groups[i];\n    \
    \        auto& es = buckets[i];\n            while (live.size() > 1) {\n     \
    \           auto [a,b] = peel.flat_pair(live,es,cut);\n                if (nodes_[a].leaves\
    \ < nodes_[b].leaves) std::swap(a,b);\n                int t = int(nodes_.size());\n\
    \                nodes_[a].parent = nodes_[b].parent = t;\n                nodes_.push_back({-1,a,b,nodes_[a].leaves+nodes_[b].leaves});\n\
    \                value.push_back(value[a]+value[b]);\n                // In the\
    \ last two-vertex graph d[a] is the weight between a,b.\n                cut[t]\
    \ = cut[a]+cut[b]-2*peel.d[a];\n                std::size_t h = 0;\n         \
    \       for (int x : live) if (x != a && x != b) live[h++] = x;\n            \
    \    live.resize(h);\n                live.push_back(t);\n                h =\
    \ 0;\n                for (auto e : es) {\n                    if (e.u == a ||\
    \ e.u == b) e.u = t;\n                    if (e.v == a || e.v == b) e.v = t;\n\
    \                    if (e.u != e.v) es[h++] = e;\n                }\n       \
    \         es.resize(h);\n            }\n        }\n        for (std::size_t i\
    \ = 0; i < nodes_.size(); ++i) value[i] += cut[i];\n        return value;\n  \
    \  }\n\n    void check(int v) const {\n        if (v < 0 || v >= int(spoke_.size()))\
    \ throw std::out_of_range(\"vertex\");\n    }\n    void pull(int p) {\n      \
    \  Best x = best_[2*p], y = best_[2*p+1];\n        if (x.cost > y.cost ||\n  \
    \          (x.cost == y.cost && nodes_[x.id].leaves > nodes_[y.id].leaves)) x\
    \ = y;\n        x.cost += lazy_[p];\n        best_[p] = x;\n    }\n    void build(int\
    \ p,int l,int r,const std::vector<Wide>& value) {\n        if (l+1 == r) {\n \
    \           int id = order_[l];\n            best_[p] = {value[id],id};\n    \
    \        return;\n        }\n        int m = (l+r)/2;\n        build(2*p,l,m,value);\n\
    \        build(2*p+1,m,r,value);\n        pull(p);\n    }\n    // An unpushed\
    \ uniform shift does not change a segment's winner.\n    void add(int p,int l,int\
    \ r,int a,int b,Wide delta) {\n        if (a <= l && r <= b) {\n            best_[p].cost\
    \ += delta;\n            lazy_[p] += delta;\n            return;\n        }\n\
    \        int m = (l+r)/2;\n        if (a < m) add(2*p,l,m,a,b,delta);\n      \
    \  if (b > m) add(2*p+1,m,r,a,b,delta);\n        pull(p);\n    }\n\npublic:\n\
    \    DynamicStarCut(const std::vector<long long>& spokes,const std::vector<Edge>&\
    \ edges) {\n        if (spokes.empty()) throw std::invalid_argument(\"empty graph\"\
    );\n        constexpr auto lim = std::size_t(std::numeric_limits<int>::max());\n\
    \        if (spokes.size() > lim/8 || edges.size() > lim/2)\n            throw\
    \ std::length_error(\"graph too large\");\n        for (long long x : spokes)\
    \ if (x < 0) throw std::invalid_argument(\"negative spoke\");\n        spoke_\
    \ = spokes;\n        auto value = candidates(edges);\n        int count = int(nodes_.size());\n\
    \        std::vector<int> pending;\n        for (int i = 0; i < count; ++i) if\
    \ (nodes_[i].parent < 0) pending.push_back(i);\n        while (!pending.empty())\
    \ {\n            int head = pending.back();\n            pending.pop_back();\n\
    \            for (int v = head; v >= 0; v = nodes_[v].heavy) {\n             \
    \   nodes_[v].in = int(order_.size());\n                nodes_[v].head = head;\n\
    \                order_.push_back(v);\n                if (nodes_[v].light >=\
    \ 0) pending.push_back(nodes_[v].light);\n            }\n        }\n        best_.resize(4*count);\n\
    \        lazy_.resize(4*count);\n        build(1,0,count,value);\n    }\n\n  \
    \  void set(int v,long long weight) {\n        check(v);\n        if (weight <\
    \ 0) throw std::invalid_argument(\"negative spoke\");\n        Wide delta = weight-spoke_[v];\n\
    \        if (!delta) return;\n        spoke_[v] = weight;\n        while (v >=\
    \ 0) {\n            int head = nodes_[v].head;\n            add(1,0,int(nodes_.size()),nodes_[head].in,nodes_[v].in+1,delta);\n\
    \            v = nodes_[head].parent;\n        }\n    }\n    Wide minimum() const\
    \ { return best_[1].cost; }\n    int shore_size() const { return nodes_[best_[1].id].leaves;\
    \ }\n    // One minimum-cardinality optimum, opposite the hub. Order unspecified.\n\
    \    std::vector<int> shore() const {\n        std::vector<int> ans;\n       \
    \ ans.reserve(shore_size());\n        int l = nodes_[best_[1].id].in;\n      \
    \  for (int i = l; i < l+2*shore_size()-1; ++i)\n            if (order_[i] < int(spoke_.size()))\
    \ ans.push_back(order_[i]);\n        return ans;\n    }\n};\n} // namespace eez::fast\n\
    #line 2 \"tests/dynamic_star_cut.cpp\"\n#include <bit>\n#include <cassert>\n#include\
    \ <climits>\n#include <random>\n\nusing Cut = eez::fast::DynamicStarCut;\nusing\
    \ W = Cut::Wide;\nusing Edge = Cut::Edge;\n\nstatic W cost(const std::vector<long\
    \ long>& w,const std::vector<Edge>& e,unsigned mask) {\n    W z = 0;\n    for\
    \ (unsigned i = 0; i < w.size(); ++i) if (mask>>i&1u) z += w[i];\n    for (auto\
    \ [u,v,c] : e) if ((mask>>u&1u) != (mask>>v&1u)) z += c;\n    return z;\n}\n\n\
    static void check(const Cut& g,const std::vector<long long>& w,const std::vector<Edge>&\
    \ e) {\n    std::pair<W,int> b{W(1)<<120,0};\n    for (unsigned x = 1; x < (1u<<w.size());\
    \ ++x)\n        b = std::min(b,std::pair{cost(w,e,x),std::popcount(x)});\n   \
    \ assert(b.first == g.minimum() && b.second == g.shore_size());\n    const auto\
    \ s = g.shore();\n    assert(int(s.size()) == b.second);\n    unsigned mask =\
    \ 0;\n    for (int i : s) {\n        assert(i >= 0 && i < int(w.size()) && !(mask>>i&1u));\n\
    \        mask |= 1u<<i;\n    }\n    assert(cost(w,e,mask) == b.first);\n}\ntemplate<class\
    \ E,class F> static void rejects(F f) {\n    try { f(); } catch (const E&) { return;\
    \ }\n    assert(false);\n}\nint main() {\n    std::mt19937 rng(629191);\n    for\
    \ (int i = 0; i < 600; ++i) {\n        int n = int(rng()%10)+1, m = int(rng()%25);\n\
    \        std::vector<Edge> e;\n        for (int j = 0; j < m; ++j) e.push_back({int(rng()%n),int(rng()%n),int(rng()%8)});\n\
    \        std::vector<long long> w(n);\n        for (auto& x : w) x = int(rng()%8);\n\
    \        Cut g(w,e);\n        check(g,w,e);\n        for (int j = 0; j < 27; ++j)\
    \ {\n            int v = int(rng()%n);\n            w[v] = int(rng()%8);\n   \
    \         g.set(v,w[v]);\n            check(g,w,e);\n        }\n    }\n    {\n\
    \        std::vector<long long> w{LLONG_MAX,LLONG_MAX,LLONG_MAX};\n        std::vector<Edge>\
    \ e{{0,1,LLONG_MAX},{1,2,LLONG_MAX},{0,2,LLONG_MAX},{0,2,LLONG_MAX}};\n      \
    \  Cut g(w,e);\n        assert(g.minimum() == 3*W(LLONG_MAX));\n        assert(g.shore_size()\
    \ == 1);\n        for (int i = 0; i < 100000; ++i) g.set(1,(i%2)?LLONG_MAX:0);\n\
    \        check(g,w,e);\n        g.set(1,w[1] = 0);\n        check(g,w,e);\n  \
    \  }\n    {\n        const int n = 600;\n        std::vector<long long> w(n,0);\n\
    \        std::vector<Edge> e;\n        for (int i = 1; i < n; ++i) e.push_back({i-1,i,17});\n\
    \        Cut g(w,e);\n        auto full = g.shore();\n        std::sort(full.begin(),full.end());\n\
    \        assert(g.minimum() == 0 && g.shore_size() == n);\n        for (int i\
    \ = 0; i < n; ++i) assert(full[i] == i);\n        for (int i = n-1; i > 0; --i)\
    \ g.set(i,100);\n        assert(g.minimum() == 17 && g.shore() == std::vector<int>{0});\n\
    \    }\n    rejects<std::invalid_argument>([]{Cut({},{});});\n    rejects<std::invalid_argument>([]{Cut({-1},{});});\n\
    \    rejects<std::invalid_argument>([]{Cut({0},{{0,0,-1}});});\n    rejects<std::out_of_range>([]{Cut({0},{{0,1,0}});});\n\
    \    Cut s({0},{});\n    rejects<std::invalid_argument>([&]{s.set(0,-1);});\n\
    \    rejects<std::out_of_range>([&]{s.set(-1,0);});\n    assert(s.minimum() ==\
    \ 0 && s.shore() == std::vector<int>{0});\n}\n"
  code: "#include \"../fast/graph/DynamicStarCut.hpp\"\n#include <bit>\n#include <cassert>\n\
    #include <climits>\n#include <random>\n\nusing Cut = eez::fast::DynamicStarCut;\n\
    using W = Cut::Wide;\nusing Edge = Cut::Edge;\n\nstatic W cost(const std::vector<long\
    \ long>& w,const std::vector<Edge>& e,unsigned mask) {\n    W z = 0;\n    for\
    \ (unsigned i = 0; i < w.size(); ++i) if (mask>>i&1u) z += w[i];\n    for (auto\
    \ [u,v,c] : e) if ((mask>>u&1u) != (mask>>v&1u)) z += c;\n    return z;\n}\n\n\
    static void check(const Cut& g,const std::vector<long long>& w,const std::vector<Edge>&\
    \ e) {\n    std::pair<W,int> b{W(1)<<120,0};\n    for (unsigned x = 1; x < (1u<<w.size());\
    \ ++x)\n        b = std::min(b,std::pair{cost(w,e,x),std::popcount(x)});\n   \
    \ assert(b.first == g.minimum() && b.second == g.shore_size());\n    const auto\
    \ s = g.shore();\n    assert(int(s.size()) == b.second);\n    unsigned mask =\
    \ 0;\n    for (int i : s) {\n        assert(i >= 0 && i < int(w.size()) && !(mask>>i&1u));\n\
    \        mask |= 1u<<i;\n    }\n    assert(cost(w,e,mask) == b.first);\n}\ntemplate<class\
    \ E,class F> static void rejects(F f) {\n    try { f(); } catch (const E&) { return;\
    \ }\n    assert(false);\n}\nint main() {\n    std::mt19937 rng(629191);\n    for\
    \ (int i = 0; i < 600; ++i) {\n        int n = int(rng()%10)+1, m = int(rng()%25);\n\
    \        std::vector<Edge> e;\n        for (int j = 0; j < m; ++j) e.push_back({int(rng()%n),int(rng()%n),int(rng()%8)});\n\
    \        std::vector<long long> w(n);\n        for (auto& x : w) x = int(rng()%8);\n\
    \        Cut g(w,e);\n        check(g,w,e);\n        for (int j = 0; j < 27; ++j)\
    \ {\n            int v = int(rng()%n);\n            w[v] = int(rng()%8);\n   \
    \         g.set(v,w[v]);\n            check(g,w,e);\n        }\n    }\n    {\n\
    \        std::vector<long long> w{LLONG_MAX,LLONG_MAX,LLONG_MAX};\n        std::vector<Edge>\
    \ e{{0,1,LLONG_MAX},{1,2,LLONG_MAX},{0,2,LLONG_MAX},{0,2,LLONG_MAX}};\n      \
    \  Cut g(w,e);\n        assert(g.minimum() == 3*W(LLONG_MAX));\n        assert(g.shore_size()\
    \ == 1);\n        for (int i = 0; i < 100000; ++i) g.set(1,(i%2)?LLONG_MAX:0);\n\
    \        check(g,w,e);\n        g.set(1,w[1] = 0);\n        check(g,w,e);\n  \
    \  }\n    {\n        const int n = 600;\n        std::vector<long long> w(n,0);\n\
    \        std::vector<Edge> e;\n        for (int i = 1; i < n; ++i) e.push_back({i-1,i,17});\n\
    \        Cut g(w,e);\n        auto full = g.shore();\n        std::sort(full.begin(),full.end());\n\
    \        assert(g.minimum() == 0 && g.shore_size() == n);\n        for (int i\
    \ = 0; i < n; ++i) assert(full[i] == i);\n        for (int i = n-1; i > 0; --i)\
    \ g.set(i,100);\n        assert(g.minimum() == 17 && g.shore() == std::vector<int>{0});\n\
    \    }\n    rejects<std::invalid_argument>([]{Cut({},{});});\n    rejects<std::invalid_argument>([]{Cut({-1},{});});\n\
    \    rejects<std::invalid_argument>([]{Cut({0},{{0,0,-1}});});\n    rejects<std::out_of_range>([]{Cut({0},{{0,1,0}});});\n\
    \    Cut s({0},{});\n    rejects<std::invalid_argument>([&]{s.set(0,-1);});\n\
    \    rejects<std::out_of_range>([&]{s.set(-1,0);});\n    assert(s.minimum() ==\
    \ 0 && s.shore() == std::vector<int>{0});\n}\n"
  dependsOn:
  - fast/graph/DynamicStarCut.hpp
  isVerificationFile: false
  path: tests/dynamic_star_cut.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/dynamic_star_cut.cpp
layout: document
redirect_from:
- /library/tests/dynamic_star_cut.cpp
- /library/tests/dynamic_star_cut.cpp.html
title: tests/dynamic_star_cut.cpp
---
