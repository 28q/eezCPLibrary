---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/OfflineLCA.hpp
    title: "\u30AA\u30D5\u30E9\u30A4\u30F3 LCA\uFF08\u6700\u8FD1\u5171\u901A\u7956\
      \u5148\uFF09\u306E\u4E00\u62EC\u8A08\u7B97"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_queries_and_order.cpp
    title: tests/daily_graph_queries_and_order.cpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp
    title: verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/OfflineTreePathPositions.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineTreePathPositions.hpp
  bundledCode: "#line 2 \"daily/tree/OfflineTreePathPositions.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/OfflineTreePathPositions.hpp.html\n\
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
    }\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/OfflineTreePathPositions.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/OfflineTreePathPositions.hpp.html\n\
    #include \"OfflineLCA.hpp\"\n#include <cstddef>\n#include <span>\n#include <utility>\n\
    #include <vector>\n\nnamespace eez::daily {\nstruct TreePathPositionQuery { int\
    \ from,to,k; };\n\n// Returns the vertex k edges after from on the path to to,\
    \ or -1.\ninline std::vector<int> offline_tree_path_positions(\n    std::span<const\
    \ int> parent,std::span<const TreePathPositionQuery> queries) {\n    using Id=std::size_t;\n\
    \    std::vector<std::pair<int,int>> pairs;\n    pairs.reserve(queries.size());\n\
    \    for (auto [a,b,k]:queries) { (void)k; pairs.emplace_back(a,b); }\n    const\
    \ auto lca=offline_lca(parent,pairs);\n    const int n=static_cast<int>(parent.size());\n\
    \    std::vector<std::vector<int>> children(n);\n    std::vector<int> roots, todo,\
    \ depth(n);\n    for (int v=0;v<n;++v) {\n        if (parent[v]==-1) roots.push_back(v);\n\
    \        else children[parent[v]].push_back(v);\n    }\n    todo=roots;\n    for\
    \ (Id i=0;i<todo.size();++i) {\n        int v=todo[i];\n        for (int w:children[v])\
    \ { depth[w]=depth[v]+1; todo.push_back(w); }\n    }\n    std::vector<std::vector<std::pair<int,Id>>>\
    \ at(n);\n    for (Id i=0;i<queries.size();++i) if (lca[i]!=-1) {\n        const\
    \ auto [a,b,k]=queries[i];\n        const int x=depth[a]-depth[lca[i]], y=depth[b]-depth[lca[i]];\n\
    \        if (k<0 || k>x+y) continue;\n        if (k<=x) at[a].emplace_back(depth[a]-k,i);\n\
    \        else at[b].emplace_back(depth[b]-(x+y-k),i);\n    }\n    std::vector<int>\
    \ ans(queries.size(),-1);\n    std::vector<int> path;\n    std::vector<std::pair<int,Id>>\
    \ stack;\n    auto enter=[&](int v) {\n        path.push_back(v); stack.emplace_back(v,0);\n\
    \        for (auto [d,i]:at[v]) ans[i]=path[d];\n    };\n    for (int r:roots)\
    \ {\n        enter(r);\n        while (!stack.empty()) {\n            auto& [u,i]=stack.back();\n\
    \            if (i==children[u].size()) { stack.pop_back(); path.pop_back(); }\n\
    \            else enter(children[u][i++]);\n        }\n    }\n    return ans;\n\
    }\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/tree/OfflineLCA.hpp
  isVerificationFile: false
  path: daily/tree/OfflineTreePathPositions.hpp
  requiredBy:
  - tests/daily_graph_queries_and_order.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - verify/verify-yosupo-tree/yosupo-jump-on-tree-offline.test.cpp
documentation_of: daily/tree/OfflineTreePathPositions.hpp
layout: document
title: "\u6728\u30D1\u30B9\u306E k \u756A\u76EE\u306E\u9802\u70B9\u3092\u4E00\u62EC\
  \u53D6\u5F97"
---

親配列で表した根付き森と頂点対・移動距離の質問列に対し、パス上で指定距離だけ進んだ頂点を求める。

距離は辺の本数で、0 は始点を表す。負の距離、パスの長さ超過、別の木をまたぐ質問は `-1`。

## API

`offline_tree_path_positions(parent, queries)`。親は $0$ 始まりの頂点番号または根を表す `-1`。質問型は `TreePathPositionQuery{from,to,k}`。
`vector<int>` を照会の入力順に返します。質問の端点が範囲外なら、$k$ の値にかかわらず例外です。親の番号が範囲外なら `std::out_of_range`、親に循環があれば `std::invalid_argument`。照会が空でも親配列は検査・走査する。
この一括 API の負の $k$ は $-1$ ですが、`TreePathLift` の負の $k$ は例外です。

## 計算量

頂点数 $N\ge1$、照会数 $Q$ として時間 $O((N+Q)\alpha(N))$、領域 $O(N+Q)$。空の森に有効な照会はなく、両入力とも空なら定数時間。一括 LCA で折り返し点を知り、各質問を片端点の祖先位置に変換する。DFS で保持する現在の根からの経路を添字で直接読む。

```cpp
#include "daily/tree/OfflineTreePathPositions.hpp"
int main() {
    std::vector<int> p={-1,0,0,1};
    std::vector<eez::daily::TreePathPositionQuery> q={ {3,2,2},{2,3,3} };
    return eez::daily::offline_tree_path_positions(p,q) != std::vector<int>{0,3};
}
```
