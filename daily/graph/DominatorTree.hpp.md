---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':warning:'
    path: daily/graph/DirectedStrongBridges.hpp
    title: "\u6709\u5411\u30B0\u30E9\u30D5\u306E\u5F37\u6A4B (DirectedStrongBridges)"
  - icon: ':warning:'
    path: daily/graph/DirectedVertexFailureSCC.hpp
    title: "\u9802\u70B91\u3064\u3092\u9664\u3044\u305F\u5F8C\u306E\u5F37\u9023\u7D50\
      \u6027"
  - icon: ':warning:'
    path: daily/graph/ShortestPathCriticality.hpp
    title: "\u6700\u77ED\u7D4C\u8DEF\u306E\u5FC5\u9808\u9802\u70B9\u30FB\u8FBA (ShortestPathCriticality)"
  - icon: ':warning:'
    path: tests/daily_directed_strong_bridges.cpp
    title: tests/daily_directed_strong_bridges.cpp
  - icon: ':warning:'
    path: tests/daily_graph_constrained_spanning.cpp
    title: tests/daily_graph_constrained_spanning.cpp
  - icon: ':warning:'
    path: tests/directed_vertex_failure_scc.cpp
    title: tests/directed_vertex_failure_scc.cpp
  - icon: ':warning:'
    path: tests/dominator_tree.cpp
    title: tests/dominator_tree.cpp
  - icon: ':warning:'
    path: verify/custom/directed_vertex_failure_scc.cpp
    title: verify/custom/directed_vertex_failure_scc.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-graph/yosupo-dominator-tree.test.cpp
    title: verify/verify-yosupo-graph/yosupo-dominator-tree.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/graph/DominatorTree.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DominatorTree.hpp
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
    \    return result;\n}\n\n} // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DominatorTree.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/graph/DominatorTree.hpp.html\n\n#include\
    \ <algorithm>\n#include <cassert>\n#include <cstddef>\n#include <limits>\n#include\
    \ <numeric>\n#include <utility>\n#include <vector>\n\nnamespace eez::daily {\n\
    \n// Immediate dominators in a directed graph. Root maps to itself;\n// unreachable\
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
    \    return result;\n}\n\n} // namespace eez::daily\n"
  dependsOn: []
  isVerificationFile: false
  path: daily/graph/DominatorTree.hpp
  requiredBy:
  - tests/dominator_tree.cpp
  - tests/directed_vertex_failure_scc.cpp
  - tests/daily_graph_constrained_spanning.cpp
  - tests/daily_directed_strong_bridges.cpp
  - verify/custom/directed_vertex_failure_scc.cpp
  - daily/graph/DirectedStrongBridges.hpp
  - daily/graph/ShortestPathCriticality.hpp
  - daily/graph/DirectedVertexFailureSCC.hpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-graph/yosupo-dominator-tree.test.cpp
documentation_of: daily/graph/DominatorTree.hpp
layout: document
title: "\u652F\u914D\u6728 (DominatorTree)"
---

有向グラフと始点に対して、各到達可能な頂点へのすべての経路が通る頂点を、支配木として求める。

## API

`std::vector<int> eez::daily::dominator_tree(const std::vector<std::vector<int>>& graph, int root)`:
各頂点の直接支配頂点を返します。始点の値は自分自身、到達不能な頂点は `-1` です。
`graph[v]` には v から出る辺の行き先を入れます。
頂点番号と `root` は 0 以上 N 未満とし、自己ループや平行辺は許します。
頂点数は `INT_MAX` 未満。有効な始点が必要なので空グラフは対象外です。
不正な始点・端点を例外で検査する API ではありません。

到達可能な頂点について、u が v を支配することと、
u が支配木上で v の祖先であることは同値です（自身も含みます）。
例えば、始点からの到達に必須となる頂点を調べるのに使えます。

## 計算量

単純版 Lengauer–Tarjan 法を使う。頂点総数を $N$、始点から到達可能な頂点数を $R$、
到達可能な頂点から出る辺数を $A$ とすると、$R\ge2$ では時間 $O(N+A\log R)$。$R=1$ では $O(N+A)$。
入力の隣接リストを除く領域は $O(N+A)$。到達不能な頂点の出辺は走査しない。
DFS と補助木のパス圧縮は反復処理で、深い入力でも再帰を使いません。
C++20 で動作し、AVX2 は不要です。
