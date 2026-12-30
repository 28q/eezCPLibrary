---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineLCA.hpp
    title: "\u30AA\u30D5\u30E9\u30A4\u30F3 LCA\uFF08\u6700\u8FD1\u5171\u901A\u7956\
      \u5148\uFF09\u306E\u4E00\u62EC\u8A08\u7B97"
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineTreePathPositions.hpp
    title: "\u6728\u30D1\u30B9\u306E k \u756A\u76EE\u306E\u9802\u70B9\u3092\u4E00\u62EC\
      \u53D6\u5F97"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/jump_on_tree
    links:
    - https://judge.yosupo.jp/problem/jump_on_tree
  bundledCode: "#line 1 \"verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/jump_on_tree\"\n#line 2 \"\
    daily/tree/OfflineTreePathPositions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineTreePathPositions.hpp.html\n\
    #line 2 \"daily/tree/OfflineLCA.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineLCA.hpp.html\n\
    #include <cstddef>\n#include <limits>\n#include <span>\n#include <stdexcept>\n\
    #include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\n// Parent -1\
    \ denotes a root. Answers are in input query order.\ninline std::vector<int> offline_lca(std::span<const\
    \ int> parent,\n                                    std::span<const std::pair<int,int>>\
    \ queries) {\n    using Id = std::size_t;\n    if (parent.size() > static_cast<Id>(std::numeric_limits<int>::max()))\
    \ throw std::length_error(\"too many vertices\");\n    const int n = static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    for (int v=0; v<n; ++v) {\n\
    \        const int p=parent[v];\n        if (p < -1 || p >= n) throw std::out_of_range(\"\
    parent vertex\");\n        if (p >= 0) children[p].push_back(v);\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0; i<queries.size(); ++i) {\n        const auto [u,v]=queries[i];\n\
    \        if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range(\"LCA query vertex\"\
    );\n        at[u].emplace_back(v,i);\n        at[v].emplace_back(u,i);\n    }\n\
    \    std::vector<int> ans(queries.size(),-1), dsu(n), size(n,1), ancestor(n),\
    \ root(n,-1);\n    std::vector<bool> done(n);\n    auto find=[&](int u) {\n  \
    \      while (u!=dsu[u]) { dsu[u]=dsu[dsu[u]]; u=dsu[u]; }\n        return u;\n\
    \    };\n    struct Frame { int vertex; Id next; };\n    std::vector<Frame> stack;\n\
    \    int seen=0;\n    auto enter=[&](int v,int r) { dsu[v]=ancestor[v]=v; root[v]=r;\
    \ ++seen; stack.push_back({v,0}); };\n    for (int r=0; r<n; ++r) if (parent[r]==-1)\
    \ {\n        enter(r,r);\n        while (!stack.empty()) {\n            auto&\
    \ [v,i]=stack.back();\n            if (i<children[v].size()) { enter(children[v][i++],r);\
    \ continue; }\n            done[v]=true;\n            for (auto [w,id]:at[v])\
    \ if (root[w]==r && done[w]) ans[id]=ancestor[find(w)];\n            const int\
    \ u=v;\n            stack.pop_back();\n            if (!stack.empty()) {\n   \
    \             const int p=stack.back().vertex;\n                int a=find(p),b=find(u);\n\
    \                if (size[a]<size[b]) std::swap(a,b);\n                dsu[b]=a;\
    \ size[a]+=size[b]; ancestor[a]=p;\n            }\n        }\n    }\n    if (seen!=n)\
    \ throw std::invalid_argument(\"parent array contains a cycle\");\n    return\
    \ ans;\n}\n}  // namespace eez::daily\n#line 8 \"daily/tree/OfflineTreePathPositions.hpp\"\
    \n\nnamespace eez::daily {\nstruct TreePathPositionQuery { int from,to,k; };\n\
    \n// Returns the vertex k edges after from on the path to to, or -1.\ninline std::vector<int>\
    \ offline_tree_path_positions(\n    std::span<const int> parent,std::span<const\
    \ TreePathPositionQuery> queries) {\n    using Id=std::size_t;\n    std::vector<std::pair<int,int>>\
    \ pairs;\n    pairs.reserve(queries.size());\n    for (auto [a,b,k]:queries) {\
    \ (void)k; pairs.emplace_back(a,b); }\n    const auto lca=offline_lca(parent,pairs);\n\
    \    const int n=static_cast<int>(parent.size());\n    std::vector<std::vector<int>>\
    \ children(n);\n    std::vector<int> roots, todo, depth(n);\n    for (int v=0;v<n;++v)\
    \ {\n        if (parent[v]==-1) roots.push_back(v);\n        else children[parent[v]].push_back(v);\n\
    \    }\n    todo=roots;\n    for (Id i=0;i<todo.size();++i) {\n        int v=todo[i];\n\
    \        for (int w:children[v]) { depth[w]=depth[v]+1; todo.push_back(w); }\n\
    \    }\n    std::vector<std::vector<std::pair<int,Id>>> at(n);\n    for (Id i=0;i<queries.size();++i)\
    \ if (lca[i]!=-1) {\n        const auto [a,b,k]=queries[i];\n        const int\
    \ x=depth[a]-depth[lca[i]], y=depth[b]-depth[lca[i]];\n        if (k<0 || k>x+y)\
    \ continue;\n        if (k<=x) at[a].emplace_back(depth[a]-k,i);\n        else\
    \ at[b].emplace_back(depth[b]-(x+y-k),i);\n    }\n    std::vector<int> ans(queries.size(),-1);\n\
    \    std::vector<int> path;\n    std::vector<std::pair<int,Id>> stack;\n    auto\
    \ enter=[&](int v) {\n        path.push_back(v); stack.emplace_back(v,0);\n  \
    \      for (auto [d,i]:at[v]) ans[i]=path[d];\n    };\n    for (int r:roots) {\n\
    \        enter(r);\n        while (!stack.empty()) {\n            auto& [u,i]=stack.back();\n\
    \            if (i==children[u].size()) { stack.pop_back(); path.pop_back(); }\n\
    \            else enter(children[u][i++]);\n        }\n    }\n    return ans;\n\
    }\n}  // namespace eez::daily\n#line 3 \"verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp\"\
    \n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n\
    \    std::vector<std::vector<int>> adj(n);\n    for (int i=1;i<n;++i) {\n    \
    \    int u,v;\n        std::cin>>u>>v; adj[u].push_back(v); adj[v].push_back(u);\n\
    \    }\n    std::vector<int> parent(n,-1), todo{0};\n    for (std::size_t i=0;i<todo.size();++i)\
    \ {\n        const int u=todo[i];\n        for (int v:adj[u]) if (v!=parent[u])\
    \ { parent[v]=u; todo.push_back(v); }\n    }\n    std::vector<eez::daily::TreePathPositionQuery>\
    \ qs(q);\n    for (auto& [a,b,k]:qs) std::cin>>a>>b>>k;\n    for (int v:eez::daily::offline_tree_path_positions(parent,qs))\
    \ std::cout<<v<<'\\n';\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/jump_on_tree\"\n#include\
    \ \"../../daily/tree/OfflineTreePathPositions.hpp\"\n#include <iostream>\n\nint\
    \ main() {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n\
    \    int n,q;\n    if (!(std::cin>>n>>q)) return 0;\n    std::vector<std::vector<int>>\
    \ adj(n);\n    for (int i=1;i<n;++i) {\n        int u,v;\n        std::cin>>u>>v;\
    \ adj[u].push_back(v); adj[v].push_back(u);\n    }\n    std::vector<int> parent(n,-1),\
    \ todo{0};\n    for (std::size_t i=0;i<todo.size();++i) {\n        const int u=todo[i];\n\
    \        for (int v:adj[u]) if (v!=parent[u]) { parent[v]=u; todo.push_back(v);\
    \ }\n    }\n    std::vector<eez::daily::TreePathPositionQuery> qs(q);\n    for\
    \ (auto& [a,b,k]:qs) std::cin>>a>>b>>k;\n    for (int v:eez::daily::offline_tree_path_positions(parent,qs))\
    \ std::cout<<v<<'\\n';\n}\n"
  dependsOn:
  - daily/tree/OfflineTreePathPositions.hpp
  - daily/tree/OfflineLCA.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp
- /verify/verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp.html
title: verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp
---
