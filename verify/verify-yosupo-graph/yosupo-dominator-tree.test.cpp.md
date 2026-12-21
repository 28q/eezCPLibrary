---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/graph/DominatorTree.hpp
    title: "\u652F\u914D\u6728 (DominatorTree)"
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    '*NOT_SPECIAL_COMMENTS*': ''
    PROBLEM: https://judge.yosupo.jp/problem/dominatortree
    links:
    - https://judge.yosupo.jp/problem/dominatortree
  bundledCode: "#line 1 \"verify/verify-yosupo-graph/yosupo-dominator-tree.test.cpp\"\
    \n#define PROBLEM \"https://judge.yosupo.jp/problem/dominatortree\"\n#line 2 \"\
    daily/graph/DominatorTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DominatorTree.hpp.html\n\
    \n#include <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n\
    #include <numeric>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily\
    \ {\n\n// Immediate dominators in a directed graph. Root maps to itself;\n// unreachable\
    \ vertices map to -1. Vertices are indexed from zero.\ninline std::vector<int>\
    \ dominator_tree(const std::vector<std::vector<int>>& graph,\n               \
    \                       int root) {\n    assert(graph.size() < std::size_t(std::numeric_limits<int>::max()));\n\
    \    const int n=int(graph.size());\n    assert(0<=root && root<n);\n    std::vector<int>\
    \ number(n,0), vertex{0,root}, parent{0,0};\n    number[root]=1;\n    {\n    \
    \    std::vector<std::pair<int,std::size_t>> stack;\n        stack.emplace_back(root,0);\n\
    \        while (!stack.empty()) {\n            auto& [v,i]=stack.back();\n   \
    \         if (i==graph[v].size()) { stack.pop_back(); continue; }\n          \
    \  const int u=graph[v][i++];\n            assert(0<=u && u<n);\n            if\
    \ (number[u]) continue;\n            number[u]=int(vertex.size());\n         \
    \   vertex.push_back(u);\n            parent.push_back(number[v]);\n         \
    \   stack.emplace_back(u,0);\n        }\n    }\n    const int size=int(vertex.size());\n\
    \    std::vector<std::vector<int>> pred(size), bucket(size);\n    for(int i=1;i<size;++i)\
    \ for(int u:graph[vertex[i]])\n        pred[number[u]].push_back(i); // every\
    \ successor of a reachable vertex is reachable\n\n    std::vector<int> semi(size),label(size),ancestor(size),idom(size),path;\n\
    \    std::iota(semi.begin(),semi.end(),0);\n    std::iota(label.begin(),label.end(),0);\n\
    \    auto eval = [&](int v) {\n        int x=v;\n        path.clear();\n     \
    \   while (ancestor[ancestor[x]] != 0) {\n            path.push_back(x);\n   \
    \         x=ancestor[x];\n        }\n        while (!path.empty()) {\n       \
    \     x=path.back();\n            path.pop_back();\n            int p=ancestor[x];\n\
    \            if (semi[label[p]]<semi[label[x]]) label[x]=label[p];\n         \
    \   ancestor[x]=ancestor[p];\n        }\n        return label[v];\n    };\n  \
    \  for (int v=size-1;v>1;--v) {\n        for (int p : pred[v]) semi[v]=std::min(semi[v],semi[eval(p)]);\n\
    \        bucket[semi[v]].push_back(v);\n        int p=parent[v];\n        ancestor[v]=p;\n\
    \        for (int u : bucket[p]) {\n            int a=eval(u);\n            idom[u]=semi[a]<semi[u]\
    \ ? a : p;\n        }\n        bucket[p].clear();\n    }\n    for (int v=2;v<size;++v)\n\
    \        if (idom[v]!=semi[v]) idom[v]=idom[idom[v]];\n    std::vector<int> result(n,-1);\n\
    \    result[root]=root;\n    for (int v=2;v<size;++v) result[vertex[v]]=vertex[idom[v]];\n\
    \    return result;\n}\n\n} // namespace eez::daily\n#line 3 \"verify/verify-yosupo-graph/yosupo-dominator-tree.test.cpp\"\
    \n\n#include <iostream>\n\nint main() {\n    std::ios::sync_with_stdio(false);\n\
    \    std::cin.tie(nullptr);\n    int n,m,s;\n    if (!(std::cin>>n>>m>>s)) return\
    \ 0;\n    std::vector<std::vector<int>> graph(n);\n    for(int i=0;i<m;++i) {\n\
    \        int a,b;\n        std::cin>>a>>b;\n        graph[a].push_back(b);\n \
    \   }\n    auto idom=eez::daily::dominator_tree(graph,s);\n    for(int v=0;v<n;++v)\
    \ std::cout<<idom[v]<<(v+1==n?'\\n':' ');\n}\n"
  code: "#define PROBLEM \"https://judge.yosupo.jp/problem/dominatortree\"\n#include\
    \ \"../../daily/graph/DominatorTree.hpp\"\n\n#include <iostream>\n\nint main()\
    \ {\n    std::ios::sync_with_stdio(false);\n    std::cin.tie(nullptr);\n    int\
    \ n,m,s;\n    if (!(std::cin>>n>>m>>s)) return 0;\n    std::vector<std::vector<int>>\
    \ graph(n);\n    for(int i=0;i<m;++i) {\n        int a,b;\n        std::cin>>a>>b;\n\
    \        graph[a].push_back(b);\n    }\n    auto idom=eez::daily::dominator_tree(graph,s);\n\
    \    for(int v=0;v<n;++v) std::cout<<idom[v]<<(v+1==n?'\\n':' ');\n}\n"
  dependsOn:
  - daily/graph/DominatorTree.hpp
  isVerificationFile: true
  path: verify/verify-yosupo-graph/yosupo-dominator-tree.test.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: TEST_ACCEPTED
  verifiedWith: []
documentation_of: verify/verify-yosupo-graph/yosupo-dominator-tree.test.cpp
layout: document
redirect_from:
- /verify/verify/verify-yosupo-graph/yosupo-dominator-tree.test.cpp
- /verify/verify/verify-yosupo-graph/yosupo-dominator-tree.test.cpp.html
title: verify/verify-yosupo-graph/yosupo-dominator-tree.test.cpp
---
