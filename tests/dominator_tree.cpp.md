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
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 2 \"daily/graph/DominatorTree.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/graph/DominatorTree.hpp.html\n\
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
    \    return result;\n}\n\n} // namespace eez::daily\n#line 2 \"tests/dominator_tree.cpp\"\
    \n\n#line 4 \"tests/dominator_tree.cpp\"\n#include <queue>\n#include <random>\n\
    \nusing Graph=std::vector<std::vector<int>>;\nstatic std::vector<bool> reachable(const\
    \ Graph& g,int root,int removed) {\n    std::vector<bool> seen(g.size());\n  \
    \  if(root==removed) return seen;\n    std::queue<int> q;\n    seen[root]=true;\n\
    \    q.push(root);\n    while(!q.empty()) {\n        int v=q.front();\n      \
    \  q.pop();\n        for(int x:g[v]) if(x!=removed && !seen[x]) { seen[x]=true;\
    \ q.push(x); }\n    }\n    return seen;\n}\nstatic void check(const Graph& g,int\
    \ root) {\n    const int n=int(g.size());\n    auto got=eez::daily::dominator_tree(g,root);\n\
    \    auto original=reachable(g,root,-1);\n    std::vector<std::vector<bool>> without;\n\
    \    for(int u=0;u<n;++u) without.push_back(reachable(g,root,u));\n    for(int\
    \ v=0;v<n;++v) {\n        if(!original[v]) { assert(got[v]==-1); continue; }\n\
    \        if(v==root) { assert(got[v]==root); continue; }\n        int chosen=-1;\n\
    \        for(int u=0;u<n;++u) if(u!=v && !without[u][v]) {\n            // Every\
    \ other strict dominator must itself dominate u.\n            bool deepest=true;\n\
    \            for(int z=0;z<n;++z) if(z!=v && z!=u && !without[z][v])\n       \
    \         deepest &= !without[z][u];\n            if(deepest) { assert(chosen==-1);\
    \ chosen=u; }\n        }\n        assert(chosen>=0 && got[v]==chosen);\n    }\n\
    }\nint main() {\n    for(int bits=0;bits<(1<<9);++bits) {\n        Graph g(3);\n\
    \        for(int a=0;a<3;++a) for(int b=0;b<3;++b)\n            if((bits>>(3*a+b))&1)\
    \ g[a].push_back(b);\n        for(int root=0;root<3;++root) check(g,root);\n \
    \   }\n    std::mt19937 rng(89216);\n    for(int t=0;t<4500;++t) {\n        int\
    \ n=1+rng()%14,m=rng()%(2*n*n+1);\n        Graph g(n);\n        for(int i=0;i<m;++i)\
    \ g[rng()%n].push_back(rng()%n);\n        check(g,rng()%n);\n    }\n    const\
    \ int n=200000;\n    Graph deep(n);\n    for(int v=0;v+1<n;++v) deep[v].push_back(v+1);\n\
    \    for(int v=1;v<n;++v) deep[v].push_back(0);\n    auto d=eez::daily::dominator_tree(deep,0);\n\
    \    assert(d[0]==0);\n    for(int v=1;v<n;++v) assert(d[v]==v-1);\n    deep[0].push_back(n-1);\n\
    \    assert(eez::daily::dominator_tree(deep,0)[n-1]==0);\n}\n"
  code: "#include \"../daily/graph/DominatorTree.hpp\"\n\n#include <cassert>\n#include\
    \ <queue>\n#include <random>\n\nusing Graph=std::vector<std::vector<int>>;\nstatic\
    \ std::vector<bool> reachable(const Graph& g,int root,int removed) {\n    std::vector<bool>\
    \ seen(g.size());\n    if(root==removed) return seen;\n    std::queue<int> q;\n\
    \    seen[root]=true;\n    q.push(root);\n    while(!q.empty()) {\n        int\
    \ v=q.front();\n        q.pop();\n        for(int x:g[v]) if(x!=removed && !seen[x])\
    \ { seen[x]=true; q.push(x); }\n    }\n    return seen;\n}\nstatic void check(const\
    \ Graph& g,int root) {\n    const int n=int(g.size());\n    auto got=eez::daily::dominator_tree(g,root);\n\
    \    auto original=reachable(g,root,-1);\n    std::vector<std::vector<bool>> without;\n\
    \    for(int u=0;u<n;++u) without.push_back(reachable(g,root,u));\n    for(int\
    \ v=0;v<n;++v) {\n        if(!original[v]) { assert(got[v]==-1); continue; }\n\
    \        if(v==root) { assert(got[v]==root); continue; }\n        int chosen=-1;\n\
    \        for(int u=0;u<n;++u) if(u!=v && !without[u][v]) {\n            // Every\
    \ other strict dominator must itself dominate u.\n            bool deepest=true;\n\
    \            for(int z=0;z<n;++z) if(z!=v && z!=u && !without[z][v])\n       \
    \         deepest &= !without[z][u];\n            if(deepest) { assert(chosen==-1);\
    \ chosen=u; }\n        }\n        assert(chosen>=0 && got[v]==chosen);\n    }\n\
    }\nint main() {\n    for(int bits=0;bits<(1<<9);++bits) {\n        Graph g(3);\n\
    \        for(int a=0;a<3;++a) for(int b=0;b<3;++b)\n            if((bits>>(3*a+b))&1)\
    \ g[a].push_back(b);\n        for(int root=0;root<3;++root) check(g,root);\n \
    \   }\n    std::mt19937 rng(89216);\n    for(int t=0;t<4500;++t) {\n        int\
    \ n=1+rng()%14,m=rng()%(2*n*n+1);\n        Graph g(n);\n        for(int i=0;i<m;++i)\
    \ g[rng()%n].push_back(rng()%n);\n        check(g,rng()%n);\n    }\n    const\
    \ int n=200000;\n    Graph deep(n);\n    for(int v=0;v+1<n;++v) deep[v].push_back(v+1);\n\
    \    for(int v=1;v<n;++v) deep[v].push_back(0);\n    auto d=eez::daily::dominator_tree(deep,0);\n\
    \    assert(d[0]==0);\n    for(int v=1;v<n;++v) assert(d[v]==v-1);\n    deep[0].push_back(n-1);\n\
    \    assert(eez::daily::dominator_tree(deep,0)[n-1]==0);\n}\n"
  dependsOn:
  - daily/graph/DominatorTree.hpp
  isVerificationFile: false
  path: tests/dominator_tree.cpp
  requiredBy: []
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: tests/dominator_tree.cpp
layout: document
redirect_from:
- /library/tests/dominator_tree.cpp
- /library/tests/dominator_tree.cpp.html
title: tests/dominator_tree.cpp
---
