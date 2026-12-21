---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/DirectedSimpleCycles.hpp
    title: "\u6709\u5411\u5358\u7D14\u9589\u8DEF\u306E\u5168\u5217\u6319"
  - icon: ':heavy_check_mark:'
    path: daily/graph/StronglyConnectedComponents.hpp
    title: "\u5F37\u9023\u7D50\u6210\u5206\u5206\u89E3\u3068\u7E2E\u7D04 DAG"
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
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-cycle-detection-johnson-first.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/cycle_detection\"\n#line 2\
    \ \"daily/graph/DirectedSimpleCycles.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DirectedSimpleCycles.hpp.html\n\
    #line 2 \"daily/graph/StronglyConnectedComponents.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/StronglyConnectedComponents.hpp.html\n\
    #include <algorithm>\n#include <cstddef>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n// Vertices are 0..n-1. IDs increase along every edge\
    \ between distinct SCCs.\nstruct SCCIds { int count; std::vector<int> id; };\n\
    \ninline SCCIds scc_ids(const std::vector<std::vector<int>>& g) {\n    const int\
    \ n = static_cast<int>(g.size());\n    std::vector<std::vector<int>> rev(n);\n\
    \    for (int v = 0; v < n; ++v) for (int u : g[v]) rev.at(u).push_back(v);\n\
    \    std::vector<int> order, stack, id(n, -1);\n    std::vector<unsigned char>\
    \ seen(n);\n    std::vector<std::size_t> next(n);\n    for (int s = 0; s < n;\
    \ ++s) if (!seen[s]) {\n        seen[s] = 1; stack.push_back(s);\n        while\
    \ (!stack.empty()) {\n            int v = stack.back();\n            if (next[v]\
    \ == g[v].size()) { order.push_back(v); stack.pop_back(); }\n            else\
    \ if (int u = g[v][next[v]++]; !seen[u]) {\n                seen[u] = 1; stack.push_back(u);\n\
    \            }\n        }\n    }\n    int k = 0;\n    std::reverse(order.begin(),\
    \ order.end());\n    for (int s : order) if (id[s] < 0) {\n        id[s] = k;\
    \ stack.push_back(s);\n        while (!stack.empty()) {\n            int v = stack.back();\
    \ stack.pop_back();\n            for (int u : rev[v]) if (id[u] < 0) { id[u] =\
    \ k; stack.push_back(u); }\n        }\n        ++k;\n    }\n    return {k, std::move(id)};\n\
    }\n\nstruct SCCDecomposition {\n    std::vector<int> id;\n    std::vector<std::vector<int>>\
    \ groups, dag;\n};\n\ninline SCCDecomposition strongly_connected_components(const\
    \ std::vector<std::vector<int>>& g) {\n    auto [k, id] = scc_ids(g);\n    std::vector<std::vector<int>>\
    \ groups(k), dag(k);\n    for (int v = 0; v < static_cast<int>(g.size()); ++v)\
    \ groups[id[v]].push_back(v);\n    std::vector<int> last(k, -1);\n    for (int\
    \ i = 0; i < k; ++i) for (int v : groups[i]) for (int u : g[v]) {\n        int\
    \ j = id[u];\n        if (j != i && last[j] != i) { dag[i].push_back(j); last[j]\
    \ = i; }\n    }\n    return {std::move(id), std::move(groups), std::move(dag)};\n\
    }\n} // namespace eez::daily\n#line 6 \"daily/graph/DirectedSimpleCycles.hpp\"\
    \n#include <limits>\n#include <set>\n#include <span>\n#include <stdexcept>\n#line\
    \ 11 \"daily/graph/DirectedSimpleCycles.hpp\"\n\nnamespace eez::daily {\n\n//\
    \ Johnson's cycle listing; emit receives a non-closed vertex sequence.\n// Returning\
    \ false from emit stops immediately and the function returns false.\ntemplate<class\
    \ Emit>\nbool enumerate_directed_simple_cycles(std::vector<std::vector<int>> graph,Emit\
    \ emit) {\n    if (graph.size()>static_cast<std::size_t>(std::numeric_limits<int>::max()))\n\
    \        throw std::length_error(\"too many directed cycle vertices\");\n    const\
    \ int n=static_cast<int>(graph.size());\n    for (auto& adj:graph) {\n       \
    \ for (int v:adj) if (v<0 || v>=n) throw std::out_of_range(\"directed cycle vertex\"\
    );\n        std::sort(adj.begin(),adj.end());\n        adj.erase(std::unique(adj.begin(),adj.end()),adj.end());\n\
    \    }\n    for (int low=0;low<n;) {\n        std::vector<std::vector<int>> rest(n);\n\
    \        for (int u=low;u<n;++u)\n            rest[u].assign(std::lower_bound(graph[u].begin(),graph[u].end(),low),graph[u].end());\n\
    \        const auto scc=scc_ids(rest);\n        std::vector<int> count(scc.count);\n\
    \        for (int u=low;u<n;++u) ++count[scc.id[u]];\n        int s=low;\n   \
    \     while (s<n && count[scc.id[s]]==1 && !std::binary_search(rest[s].begin(),rest[s].end(),s))\
    \ ++s;\n        if (s==n) break;\n        const int component=scc.id[s];\n   \
    \     std::vector<bool> blocked(n);\n        std::vector<std::set<int>> waits(n);\n\
    \        std::vector<int> path,pending;\n        auto unblock=[&](int v) {\n \
    \           pending.push_back(v);\n            while (!pending.empty()) {\n  \
    \              const int u=pending.back(); pending.pop_back();\n             \
    \   if (!blocked[u]) continue;\n                blocked[u]=false;\n          \
    \      for (int w:waits[u]) if (blocked[w]) pending.push_back(w);\n          \
    \      waits[u].clear();\n            }\n        };\n        struct Frame { int\
    \ v; std::size_t next=0; bool found=false; };\n        std::vector<Frame> stack;\n\
    \        auto add=[&](int v){ blocked[v]=true; path.push_back(v); stack.push_back({v,0,false});\
    \ };\n        add(s);\n        while (!stack.empty()) {\n            auto& frame=stack.back();\n\
    \            const int v=frame.v;\n            if (frame.next<rest[v].size())\
    \ {\n                const int w=rest[v][frame.next++];\n                if (scc.id[w]!=component)\
    \ continue;\n                if (w==s) {\n                    if (!emit(std::span<const\
    \ int>(path))) return false;\n                    frame.found=true;\n        \
    \        } else if (!blocked[w]) add(w);\n                continue;\n        \
    \    }\n            const bool found=frame.found;\n            if (found) unblock(v);\n\
    \            else for (int w:rest[v]) if (scc.id[w]==component) waits[w].insert(v);\n\
    \            stack.pop_back(); path.pop_back();\n            if (!stack.empty()\
    \ && found) stack.back().found=true;\n        }\n        low=s+1;\n    }\n   \
    \ return true;\n}\n}  // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/yosupo-cycle-detection-johnson-first.test.cpp\"\
    \n#include <iostream>\n#include <map>\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,m;\n    if (!(std::cin>>n>>m)) return 0;\n\
    \    std::vector<std::vector<int>> g(n);\n    std::map<std::pair<int,int>,int>\
    \ ids;\n    for (int i=0;i<m;++i) {\n        int a,b; std::cin>>a>>b;\n      \
    \  g[a].push_back(b); ids.try_emplace({a,b},i);\n    }\n    if (eez::daily::enumerate_directed_simple_cycles(std::move(g),[&](auto\
    \ c){\n        std::cout<<c.size()<<'\\n';\n        for (std::size_t i=0;i<c.size();++i)\
    \ std::cout<<ids.at({c[i],c[(i+1)%c.size()]})<<'\\n';\n        return false;\n\
    \    })) std::cout<<-1<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/cycle_detection\"\n#include\
    \ \"../../daily/graph/DirectedSimpleCycles.hpp\"\n#include <iostream>\n#include\
    \ <map>\nint main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,m;\n    if (!(std::cin>>n>>m)) return 0;\n    std::vector<std::vector<int>>\
    \ g(n);\n    std::map<std::pair<int,int>,int> ids;\n    for (int i=0;i<m;++i)\
    \ {\n        int a,b; std::cin>>a>>b;\n        g[a].push_back(b); ids.try_emplace({a,b},i);\n\
    \    }\n    if (eez::daily::enumerate_directed_simple_cycles(std::move(g),[&](auto\
    \ c){\n        std::cout<<c.size()<<'\\n';\n        for (std::size_t i=0;i<c.size();++i)\
    \ std::cout<<ids.at({c[i],c[(i+1)%c.size()]})<<'\\n';\n        return false;\n\
    \    })) std::cout<<-1<<'\\n';\n}\n"
  dependsOn:
  - daily/graph/DirectedSimpleCycles.hpp
  - daily/graph/StronglyConnectedComponents.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-cycle-detection-johnson-first.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-cycle-detection-johnson-first.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-cycle-detection-johnson-first.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-cycle-detection-johnson-first.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-cycle-detection-johnson-first.test.cpp
---
