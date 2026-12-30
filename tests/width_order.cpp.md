---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: fast/graph/WidthOrder.hpp
    title: "\u6728\u5E45\u5236\u9650\u4ED8\u304D\u9802\u70B9\u6D88\u53BB\u9806\u306E\
      \u63A2\u7D22"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"fast/graph/WidthOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/WidthOrder.hpp.html\n\
    #include <algorithm>\n#include <array>\n#include <bit>\n#include <cstddef>\n#include\
    \ <cstdint>\n#include <set>\n#include <stdexcept>\n#include <utility>\n#include\
    \ <vector>\n\nnamespace eez::fast::width_order {\nenum class Status { found, impossible,\
    \ unknown };\nstruct Result {\n    Status status;\n    std::vector<int> order;\
    \             // first eliminated to last\n    std::vector<std::vector<int>> bags;\
    \ // indexed by eliminated vertex\n    std::vector<int> parent;            //\
    \ -1 at root\n    std::size_t states;                 // expanded search nodes\
    \ after peeling\n};\n\nnamespace detail {\nusing Mask = std::uint64_t;\nusing\
    \ Graph = std::array<Mask,64>;\n\ninline Mask bit(int i) { return Mask(1) << i;\
    \ }\n\n// Test whether a neighborhood becomes a clique by deleting <=1 vertex.\n\
    // Any exceptional vertex must be an endpoint of the first missing edge.\ntemplate<class\
    \ Clique>\nint exception(int x,int y,Clique clique_without) {\n    if (clique_without(x))\
    \ return x;\n    if (clique_without(y)) return y;\n    return -1;\n}\n\nstruct\
    \ Search {\n    int k;\n    std::size_t limit, states = 0;\n    std::set<Mask>\
    \ failed;\n    std::vector<int> path;\n    Search(int k_,std::size_t limit_) :\
    \ k(k_), limit(limit_) {}\n\n    static bool complete(const Graph& g,Mask set)\
    \ {\n        for (Mask v = set; v; v &= v-1) {\n            int x = std::countr_zero(v);\n\
    \            if ((set & ~bit(x) & ~g[x]) != 0) return false;\n        }\n    \
    \    return true;\n    }\n\n    Status solve(const Graph& g,Mask live) {\n   \
    \     if (!live) return Status::found;\n        if (failed.contains(live)) return\
    \ Status::impossible;\n        if (states >= limit) return Status::unknown;\n\
    \        ++states;\n        int best = -1, score = 5000;\n        Mask choices\
    \ = 0;\n        for (Mask todo = live; todo; todo &= todo-1) {\n            int\
    \ v = std::countr_zero(todo);\n            Mask h = g[v];\n            if (std::popcount(h)\
    \ > k) continue;\n            // Equivalent by swapping twin vertices in the residual\
    \ graph.\n            bool twin = false;\n            for (Mask c = choices; c;\
    \ c &= c-1) {\n                int w = std::countr_zero(c);\n                if\
    \ ((h ^ g[w]) & ~(bit(v)|bit(w))) continue;\n                twin = true;\n  \
    \              break;\n            }\n            if (twin) continue;\n      \
    \      int fill = 0, x = -1, y = -1;\n            for (Mask a = h; a; a &= a-1)\
    \ {\n                int u = std::countr_zero(a);\n                Mask misses\
    \ = h & ~bit(u) & ~g[u];\n                fill += std::popcount(misses);\n   \
    \             if (x == -1 && misses) {\n                    x = u;\n         \
    \           y = std::countr_zero(misses);\n                }\n            }\n\
    \            if (!fill || exception(x,y,[&](int u) { return complete(g,h & ~bit(u));\
    \ }) >= 0) {\n                choices = bit(v);\n                best = v;\n \
    \               break;\n            }\n            choices |= bit(v);\n      \
    \      if (fill < score) best = v, score = fill;\n        }\n        while (choices)\
    \ {\n            int v = best == -1 ? std::countr_zero(choices) : best;\n    \
    \        best = -1;\n            choices ^= bit(v);\n            auto next = g;\n\
    \            for (Mask h = g[v]; h; h &= h-1) {\n                int w = std::countr_zero(h);\n\
    \                next[w] = (g[w] | g[v]) & ~bit(w) & ~bit(v);\n            }\n\
    \            path.push_back(v);\n            Status result = solve(next,live ^\
    \ bit(v));\n            if (result != Status::impossible) return result;\n   \
    \         path.pop_back();\n        }\n        // For a given live set, two vertices\
    \ are adjacent iff the input\n        // has a path between them with only eliminated\
    \ internal vertices.\n        failed.insert(live);\n        return Status::impossible;\n\
    \    }\n};\n} // namespace detail\n\n// Exact for k<=2. For larger k, \"unknown\"\
    \ is not a negative certificate.\ninline Result find(int n,const std::vector<std::pair<int,int>>&\
    \ edges,int k,\n                   std::size_t state_limit = 100000) {\n    if\
    \ (n < 0 || k < 0 || k > 63) throw std::invalid_argument(\"invalid size or width\"\
    );\n    using V = std::vector<int>;\n    std::vector<std::set<int>> adj(n);\n\
    \    for (auto [u,v] : edges) {\n        if (u < 0 || v < 0 || u >= n || v >=\
    \ n) throw std::out_of_range(\"vertex index\");\n        if (u == v || !adj[u].insert(v).second)\
    \ throw std::invalid_argument(\"not a simple graph\");\n        adj[v].insert(u);\n\
    \    }\n    Result answer{Status::found,{},std::vector<V>(n),V(n,-1),0};\n   \
    \ answer.order.reserve(n);\n    std::vector<unsigned char> removed(n), queued(n,1);\n\
    \    V work;\n    work.reserve(n);\n    for (int v = 0; v < n; ++v) work.push_back(v);\n\
    \n    auto eliminate = [&](int v,bool enqueue) {\n        answer.order.push_back(v);\n\
    \        auto& bag = answer.bags[v];\n        bag.reserve(1+adj[v].size());\n\
    \        bag.push_back(v);\n        for (int u : adj[v]) {\n            adj[u].erase(v);\n\
    \            for (int w : bag) if (w != v && !adj[u].contains(w)) {\n        \
    \        adj[u].insert(w);\n                adj[w].insert(u);\n            }\n\
    \            bag.push_back(u);\n            if (enqueue && !queued[u]) {\n   \
    \             queued[u] = 1;\n                work.push_back(u);\n           \
    \ }\n        }\n        adj[v].clear();\n        removed[v] = 1;\n    };\n   \
    \ auto missing = [&](int v,int omit)->std::pair<int,int> {\n        for (int a\
    \ : adj[v]) if (a != omit)\n            for (int b : adj[v]) if (b != omit &&\
    \ a < b && !adj[a].contains(b))\n                return {a,b};\n        return\
    \ {-1,-1};\n    };\n    while (!work.empty()) {\n        int v = work.back();\n\
    \        work.pop_back();\n        queued[v] = 0;\n        if (int(adj[v].size())\
    \ > k) continue;\n        if (adj[v].size() > 2) {\n            auto [x,y] = missing(v,-1);\n\
    \            if (x != -1 && detail::exception(x,y,[&](int z) {\n             \
    \       return missing(v,z).first == -1;\n                }) < 0) continue;\n\
    \        }\n        // If all missing edges meet one neighbor x, filling N(v)\
    \ and\n        // deleting v gives exactly the minor contracting v into x.\n \
    \       eliminate(v,true);\n    }\n\n    detail::Search solver(k,state_limit);\n\
    \    auto fail = [&](Status status) { return Result{status,{},{},{},solver.states};\
    \ };\n    V index(n,-1);\n    for (int start = 0; start < n; ++start) if (!removed[start])\
    \ {\n        V comp{start};\n        index[start] = 0;\n        bool candidate\
    \ = false;\n        for (std::size_t i = 0; i < comp.size(); ++i) {\n        \
    \    int v = comp[i];\n            candidate |= int(adj[v].size()) <= k;\n   \
    \         for (int u : adj[v]) if (index[u] < 0) {\n                index[u] =\
    \ int(comp.size());\n                comp.push_back(u);\n            }\n     \
    \   }\n        if (!candidate) return fail(Status::impossible);\n        if (comp.size()\
    \ > 64) return fail(Status::unknown);\n        detail::Graph g{};\n        for\
    \ (int v : comp) for (int u : adj[v]) g[index[v]] |= detail::bit(index[u]);\n\
    \        solver.failed.clear();\n        solver.path.clear();\n        detail::Mask\
    \ live = comp.size() == 64 ? ~detail::Mask(0) : detail::bit(int(comp.size()))-1;\n\
    \        auto status = solver.solve(g,live);\n        if (status != Status::found)\
    \ return fail(status);\n        for (int i : solver.path) eliminate(comp[i],false);\n\
    \    }\n    answer.states = solver.states;\n    for (int i = 0; i < n; ++i) index[answer.order[i]]\
    \ = i;\n    for (int v = 0; v < n; ++v) {\n        int p = answer.order.back();\n\
    \        for (int u : answer.bags[v]) if (u != v && index[u] < index[p]) p = u;\n\
    \        if (v != p) answer.parent[v] = p;\n    }\n    return answer;\n}\n} //\
    \ namespace eez::fast::width_order\n#line 3 \"tests/width_order.cpp\"\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n#line 7 \"tests/width_order.cpp\"\
    \n\nusing namespace eez::fast::width_order;\nusing Edges = std::vector<std::pair<int,int>>;\n\
    \nstatic int width(int n,const Edges& e,const std::vector<int>& p) {\n    std::vector\
    \ g(n,std::vector<bool>(n));\n    for (auto [u,v] : e) g[u][v] = g[v][u] = true;\n\
    \    int w = 0;\n    for (int i = 0; i < n; ++i) {\n        std::vector<int> next;\n\
    \        for (int j = i+1; j < n; ++j) if (g[p[i]][p[j]]) next.push_back(p[j]);\n\
    \        w = std::max(w,int(next.size()));\n        for (int v : next) for (int\
    \ u : next) if (u != v) g[v][u] = true;\n    }\n    return w;\n}\n\nstatic void\
    \ witness(int n,const Edges& e,int k,const Result& a) {\n    assert(a.status ==\
    \ Status::found);\n    assert(int(a.order.size()) == n && int(a.bags.size()) ==\
    \ n && int(a.parent.size()) == n);\n    std::vector<int> pos(n,-1), nodes(n),\
    \ links(n);\n    int roots = 0;\n    for (int i = 0; i < n; ++i) {\n        int\
    \ v = a.order[i];\n        assert(v >= 0 && v < n && pos[v] == -1);\n        pos[v]\
    \ = i;\n    }\n    for (int v = 0; v < n; ++v) {\n        int p = a.parent[v];\n\
    \        if (p == -1) ++roots;\n        else assert(p >= 0 && p < n && pos[p]\
    \ > pos[v]);\n        assert(int(a.bags[v].size()) <= k+1);\n        assert(!a.bags[v].empty()\
    \ && a.bags[v][0] == v);\n        for (int u : a.bags[v]) {\n            assert(u\
    \ >= 0 && u < n);\n            ++nodes[u];\n            if (p >= 0 && std::find(a.bags[p].begin(),a.bags[p].end(),u)\
    \ != a.bags[p].end())\n                ++links[u];\n        }\n    }\n    assert(roots\
    \ == (n != 0));\n    for (int v = 0; v < n; ++v) assert(nodes[v] == links[v]+1);\n\
    \    for (auto [u,v] : e) {\n        if (pos[u] > pos[v]) std::swap(u,v);\n  \
    \      assert(std::find(a.bags[u].begin(),a.bags[u].end(),v) != a.bags[u].end());\n\
    \    }\n    if (n <= 20) assert(width(n,e,a.order) <= k);\n}\n\nstatic void compare(int\
    \ n,const Edges& e) {\n    int best = n;\n    std::vector<int> p(n);\n    std::iota(p.begin(),p.end(),0);\n\
    \    do { best = std::min(best,width(n,e,p)); } while (std::next_permutation(p.begin(),p.end()));\n\
    \    for (int k = 0; k <= n; ++k) {\n        const auto a = find(n,e,k);\n   \
    \     if (best <= k) witness(n,e,k,a);\n        else assert(a.status == Status::impossible\
    \ && a.order.empty() && a.bags.empty() && a.parent.empty());\n    }\n}\n\ntemplate<class\
    \ Error,class F> static void rejects(F f) {\n    try { f(); } catch (const Error&)\
    \ { return; }\n    assert(false);\n}\n\nint main() {\n    for (int n = 0; n <=\
    \ 5; ++n) {\n        Edges all;\n        for (int u = 0; u < n; ++u) for (int\
    \ v = u+1; v < n; ++v) all.emplace_back(u,v);\n        for (unsigned s = 0; s\
    \ < (1u << all.size()); ++s) {\n            Edges e;\n            for (unsigned\
    \ i = 0; i < all.size(); ++i) if ((s >> i) & 1u) e.push_back(all[i]);\n      \
    \      compare(n,e);\n        }\n    }\n    std::mt19937 rng(19);\n    for (int\
    \ t = 0; t < 60; ++t) {\n        const unsigned density = rng()%101;\n       \
    \ Edges e;\n        for (int u = 0; u < 7; ++u) for (int v = u+1; v < 7; ++v)\n\
    \            if (rng()%100 < density) e.emplace_back(v,u);\n        std::shuffle(e.begin(),e.end(),rng);\n\
    \        compare(7,e);\n    }\n    Edges grid;\n    for (int i = 0; i < 81; ++i)\
    \ {\n        if (i%9) grid.emplace_back(i,i-1);\n        if (i >= 9) grid.emplace_back(i,i-9);\n\
    \    }\n    auto big = find(81,grid,9);\n    assert(big.status == Status::unknown\
    \ && big.states == 0);\n    Edges two;\n    for (int a : {0,6}) for (int i = 0;\
    \ i < 3; ++i) for (int j = 3; j < 6; ++j)\n        two.emplace_back(a+i,a+j);\n\
    \    auto one = find(12,two,3,1);\n    assert(one.status == Status::unknown &&\
    \ one.states == 1 && one.order.empty());\n    witness(12,two,3,find(12,two,3));\n\
    \    Edges long_cycle;\n    for (int i = 0; i < 100000; ++i) long_cycle.emplace_back(i,(i+1)%100000);\n\
    \    auto c = find(100000,long_cycle,2,0);\n    assert(c.states == 0);\n    witness(100000,long_cycle,2,c);\n\
    \    rejects<std::invalid_argument>([]{find(2,{},-1);});\n    rejects<std::invalid_argument>([]{find(2,{},64);});\n\
    \    rejects<std::invalid_argument>([]{find(-1,{},0);});\n    rejects<std::invalid_argument>([]{find(2,{{0,0}},2);});\n\
    \    rejects<std::invalid_argument>([]{find(2,{{0,1},{1,0}},2);});\n    rejects<std::out_of_range>([]{find(2,{{0,2}},2);});\n\
    }\n"
  code: "#include \"../fast/graph/WidthOrder.hpp\"\n#include <algorithm>\n#include\
    \ <cassert>\n#include <numeric>\n#include <random>\n#include <vector>\n\nusing\
    \ namespace eez::fast::width_order;\nusing Edges = std::vector<std::pair<int,int>>;\n\
    \nstatic int width(int n,const Edges& e,const std::vector<int>& p) {\n    std::vector\
    \ g(n,std::vector<bool>(n));\n    for (auto [u,v] : e) g[u][v] = g[v][u] = true;\n\
    \    int w = 0;\n    for (int i = 0; i < n; ++i) {\n        std::vector<int> next;\n\
    \        for (int j = i+1; j < n; ++j) if (g[p[i]][p[j]]) next.push_back(p[j]);\n\
    \        w = std::max(w,int(next.size()));\n        for (int v : next) for (int\
    \ u : next) if (u != v) g[v][u] = true;\n    }\n    return w;\n}\n\nstatic void\
    \ witness(int n,const Edges& e,int k,const Result& a) {\n    assert(a.status ==\
    \ Status::found);\n    assert(int(a.order.size()) == n && int(a.bags.size()) ==\
    \ n && int(a.parent.size()) == n);\n    std::vector<int> pos(n,-1), nodes(n),\
    \ links(n);\n    int roots = 0;\n    for (int i = 0; i < n; ++i) {\n        int\
    \ v = a.order[i];\n        assert(v >= 0 && v < n && pos[v] == -1);\n        pos[v]\
    \ = i;\n    }\n    for (int v = 0; v < n; ++v) {\n        int p = a.parent[v];\n\
    \        if (p == -1) ++roots;\n        else assert(p >= 0 && p < n && pos[p]\
    \ > pos[v]);\n        assert(int(a.bags[v].size()) <= k+1);\n        assert(!a.bags[v].empty()\
    \ && a.bags[v][0] == v);\n        for (int u : a.bags[v]) {\n            assert(u\
    \ >= 0 && u < n);\n            ++nodes[u];\n            if (p >= 0 && std::find(a.bags[p].begin(),a.bags[p].end(),u)\
    \ != a.bags[p].end())\n                ++links[u];\n        }\n    }\n    assert(roots\
    \ == (n != 0));\n    for (int v = 0; v < n; ++v) assert(nodes[v] == links[v]+1);\n\
    \    for (auto [u,v] : e) {\n        if (pos[u] > pos[v]) std::swap(u,v);\n  \
    \      assert(std::find(a.bags[u].begin(),a.bags[u].end(),v) != a.bags[u].end());\n\
    \    }\n    if (n <= 20) assert(width(n,e,a.order) <= k);\n}\n\nstatic void compare(int\
    \ n,const Edges& e) {\n    int best = n;\n    std::vector<int> p(n);\n    std::iota(p.begin(),p.end(),0);\n\
    \    do { best = std::min(best,width(n,e,p)); } while (std::next_permutation(p.begin(),p.end()));\n\
    \    for (int k = 0; k <= n; ++k) {\n        const auto a = find(n,e,k);\n   \
    \     if (best <= k) witness(n,e,k,a);\n        else assert(a.status == Status::impossible\
    \ && a.order.empty() && a.bags.empty() && a.parent.empty());\n    }\n}\n\ntemplate<class\
    \ Error,class F> static void rejects(F f) {\n    try { f(); } catch (const Error&)\
    \ { return; }\n    assert(false);\n}\n\nint main() {\n    for (int n = 0; n <=\
    \ 5; ++n) {\n        Edges all;\n        for (int u = 0; u < n; ++u) for (int\
    \ v = u+1; v < n; ++v) all.emplace_back(u,v);\n        for (unsigned s = 0; s\
    \ < (1u << all.size()); ++s) {\n            Edges e;\n            for (unsigned\
    \ i = 0; i < all.size(); ++i) if ((s >> i) & 1u) e.push_back(all[i]);\n      \
    \      compare(n,e);\n        }\n    }\n    std::mt19937 rng(19);\n    for (int\
    \ t = 0; t < 60; ++t) {\n        const unsigned density = rng()%101;\n       \
    \ Edges e;\n        for (int u = 0; u < 7; ++u) for (int v = u+1; v < 7; ++v)\n\
    \            if (rng()%100 < density) e.emplace_back(v,u);\n        std::shuffle(e.begin(),e.end(),rng);\n\
    \        compare(7,e);\n    }\n    Edges grid;\n    for (int i = 0; i < 81; ++i)\
    \ {\n        if (i%9) grid.emplace_back(i,i-1);\n        if (i >= 9) grid.emplace_back(i,i-9);\n\
    \    }\n    auto big = find(81,grid,9);\n    assert(big.status == Status::unknown\
    \ && big.states == 0);\n    Edges two;\n    for (int a : {0,6}) for (int i = 0;\
    \ i < 3; ++i) for (int j = 3; j < 6; ++j)\n        two.emplace_back(a+i,a+j);\n\
    \    auto one = find(12,two,3,1);\n    assert(one.status == Status::unknown &&\
    \ one.states == 1 && one.order.empty());\n    witness(12,two,3,find(12,two,3));\n\
    \    Edges long_cycle;\n    for (int i = 0; i < 100000; ++i) long_cycle.emplace_back(i,(i+1)%100000);\n\
    \    auto c = find(100000,long_cycle,2,0);\n    assert(c.states == 0);\n    witness(100000,long_cycle,2,c);\n\
    \    rejects<std::invalid_argument>([]{find(2,{},-1);});\n    rejects<std::invalid_argument>([]{find(2,{},64);});\n\
    \    rejects<std::invalid_argument>([]{find(-1,{},0);});\n    rejects<std::invalid_argument>([]{find(2,{{0,0}},2);});\n\
    \    rejects<std::invalid_argument>([]{find(2,{{0,1},{1,0}},2);});\n    rejects<std::out_of_range>([]{find(2,{{0,2}},2);});\n\
    }\n"
  dependsOn:
  - fast/graph/WidthOrder.hpp
  isVerificationFile: false
  path: tests/width_order.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/width_order.cpp
layout: document
redirect_from:
- /library/tests/width_order.cpp
- /library/tests/width_order.cpp.html
title: tests/width_order.cpp
---
