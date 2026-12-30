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
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/tree_decomposition_width_2
    links:
    - https://judge.yosupo.jp/problem/tree_decomposition_width_2
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-tree-decomposition-width-2.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/tree_decomposition_width_2\"\
    \n#line 2 \"fast/graph/WidthOrder.hpp\"\n// https://28q.github.io/eezCPLibrary/fast/graph/WidthOrder.hpp.html\n\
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
    \ namespace eez::fast::width_order\n#line 3 \"verify/verify-yosupo-graph/yosupo-tree-decomposition-width-2.test.cpp\"\
    \n#include <iostream>\n#include <string>\n#line 6 \"verify/verify-yosupo-graph/yosupo-tree-decomposition-width-2.test.cpp\"\
    \nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n std::string\
    \ p,tw;int n,m;\n if(!(std::cin>>p>>tw>>n>>m))return 0;\n std::vector<std::pair<int,int>>\
    \ e(m);\n for(auto&[u,v]:e){std::cin>>u>>v;--u;--v;}\n const auto a=eez::fast::width_order::find(n,e,2);\n\
    \ if(a.status==eez::fast::width_order::Status::impossible){std::cout<<\"-1\\n\"\
    ;return 0;}\n if(a.status!=eez::fast::width_order::Status::found)throw std::logic_error(\"\
    width 2 must be exact\");\n std::cout<<\"s td \"<<n<<\" 2 \"<<n<<'\\n';\n for(int\
    \ i=0;i<n;i++){\n  std::cout<<\"b \"<<i+1;\n  for(int v:a.bags[i])std::cout<<'\
    \ '<<v+1;\n  std::cout<<'\\n';\n }\n for(int i=0;i<n;i++)if(a.parent[i]>=0)std::cout<<i+1<<'\
    \ '<<a.parent[i]+1<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/tree_decomposition_width_2\"\
    \n#include \"../../fast/graph/WidthOrder.hpp\"\n#include <iostream>\n#include\
    \ <string>\n#include <algorithm>\nint main(){\n std::ios::sync_with_stdio(false);std::cin.tie(nullptr);\n\
    \ std::string p,tw;int n,m;\n if(!(std::cin>>p>>tw>>n>>m))return 0;\n std::vector<std::pair<int,int>>\
    \ e(m);\n for(auto&[u,v]:e){std::cin>>u>>v;--u;--v;}\n const auto a=eez::fast::width_order::find(n,e,2);\n\
    \ if(a.status==eez::fast::width_order::Status::impossible){std::cout<<\"-1\\n\"\
    ;return 0;}\n if(a.status!=eez::fast::width_order::Status::found)throw std::logic_error(\"\
    width 2 must be exact\");\n std::cout<<\"s td \"<<n<<\" 2 \"<<n<<'\\n';\n for(int\
    \ i=0;i<n;i++){\n  std::cout<<\"b \"<<i+1;\n  for(int v:a.bags[i])std::cout<<'\
    \ '<<v+1;\n  std::cout<<'\\n';\n }\n for(int i=0;i<n;i++)if(a.parent[i]>=0)std::cout<<i+1<<'\
    \ '<<a.parent[i]+1<<'\\n';\n}\n"
  dependsOn:
  - fast/graph/WidthOrder.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-tree-decomposition-width-2.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-tree-decomposition-width-2.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-tree-decomposition-width-2.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-tree-decomposition-width-2.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-tree-decomposition-width-2.test.cpp
---
