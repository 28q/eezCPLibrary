---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/TopologicalSort.hpp
    title: "\u30C8\u30DD\u30ED\u30B8\u30AB\u30EB\u9806\u5E8F\u3068\u6709\u5411\u9589\
      \u8DEF"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/cycle_detection
    links:
    - https://judge.yosupo.jp/problem/cycle_detection
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-cycle-detection.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/cycle_detection\"\n#line 2\
    \ \"daily/graph/TopologicalSort.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/TopologicalSort.hpp.html\n\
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
    }\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/yosupo-cycle-detection.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);\n\
    \    int n,m; std::cin>>n>>m;\n    std::vector<std::vector<int>> g(n), ids(n);\n\
    \    for(int i=0;i<m;++i) { int u,v; std::cin>>u>>v; g[u].push_back(v); ids[u].push_back(i);\
    \ }\n    auto cycle=eez::daily::topological_sort(g).cycle;\n    if (cycle.empty())\
    \ { std::cout<<\"-1\\n\"; return 0; }\n    std::cout<<cycle.size()<<'\\n';\n \
    \   for (std::size_t i=0;i<cycle.size();++i) {\n        int u=cycle[i], v=cycle[(i+1)%cycle.size()];\n\
    \        auto pos=std::find(g[u].begin(),g[u].end(),v)-g[u].begin();\n       \
    \ std::cout<<ids[u][pos]<<'\\n';\n    }\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/cycle_detection\"\n#include\
    \ \"../../daily/graph/TopologicalSort.hpp\"\n#include <iostream>\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);\n    int n,m;\
    \ std::cin>>n>>m;\n    std::vector<std::vector<int>> g(n), ids(n);\n    for(int\
    \ i=0;i<m;++i) { int u,v; std::cin>>u>>v; g[u].push_back(v); ids[u].push_back(i);\
    \ }\n    auto cycle=eez::daily::topological_sort(g).cycle;\n    if (cycle.empty())\
    \ { std::cout<<\"-1\\n\"; return 0; }\n    std::cout<<cycle.size()<<'\\n';\n \
    \   for (std::size_t i=0;i<cycle.size();++i) {\n        int u=cycle[i], v=cycle[(i+1)%cycle.size()];\n\
    \        auto pos=std::find(g[u].begin(),g[u].end(),v)-g[u].begin();\n       \
    \ std::cout<<ids[u][pos]<<'\\n';\n    }\n}\n"
  dependsOn:
  - daily/graph/TopologicalSort.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-cycle-detection.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-cycle-detection.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-cycle-detection.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-cycle-detection.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-cycle-detection.test.cpp
---
