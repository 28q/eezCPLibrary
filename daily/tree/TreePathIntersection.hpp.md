---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: daily/tree/TreePathLift.hpp
    title: "\u9759\u7684\u306A\u68EE\u306E\u7956\u5148\u30FB\u7D4C\u8DEF\u96C6\u7D04\
      \u30C0\u30D6\u30EA\u30F3\u30B0"
  _extendedRequiredBy:
  - icon: ':warning:'
    path: tests/daily_graph_witnesses.cpp
    title: tests/daily_graph_witnesses.cpp
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links:
    - https://28q.github.io/eezCPLibrary/daily/tree/TreePathIntersection.hpp.html
    - https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathIntersection.hpp
  bundledCode: "#line 2 \"daily/tree/TreePathIntersection.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathIntersection.hpp.html\n\
    #line 2 \"daily/tree/TreePathLift.hpp\"\n// https://28q.github.io/eezCPLibrary/daily/tree/TreePathLift.hpp.html\n\
    #include <algorithm>\n#include <bit>\n#include <cstddef>\n#include <optional>\n\
    #include <span>\n#include <stdexcept>\n#include <utility>\n#include <vector>\n\
    \nnamespace eez::daily {\n\n// Binary lifting with an independently labelled value\
    \ in each edge direction.\ntemplate<class T,class Op>\nclass TreePathLift {\n\
    public:\n    struct Edge { int a,b; T a_to_b,b_to_a; };\n\nprivate:\n    T one_;\n\
    \    Op op_;\n    std::vector<int> component_,depth_;\n    std::vector<std::vector<int>>\
    \ up_;\n    std::vector<std::vector<T>> asc_,desc_;\n\n    void check(int v) const\
    \ {\n        if (v<0 || std::size_t(v)>=depth_.size()) throw std::out_of_range(\"\
    tree lifting vertex\");\n    }\n\npublic:\n    TreePathLift(int n,std::span<const\
    \ Edge> edges,T one,Op op,std::span<const int> preferred_roots={})\n        :one_(std::move(one)),op_(std::move(op))\
    \ {\n        using Id=std::size_t;\n        if (n<0) throw std::invalid_argument(\"\
    negative forest size\");\n        const auto levels=std::max(1,int(std::bit_width(static_cast<unsigned>(n))));\n\
    \        component_.assign(n,-1); depth_.assign(n,0);\n        up_.assign(levels,std::vector<int>(n));\n\
    \        asc_.assign(levels,std::vector<T>(n,one_));\n        desc_.assign(levels,std::vector<T>(n,one_));\n\
    \        std::vector<std::vector<Id>> adj(n);\n        for (Id i=0;i<edges.size();++i)\
    \ {\n            int a=edges[i].a,b=edges[i].b;\n            check(a); check(b);\n\
    \            adj[a].push_back(i); adj[b].push_back(i);\n        }\n        std::vector<Id>\
    \ incoming(n,edges.size());\n        std::vector<int> queue;\n        const auto\
    \ visit=[&](int root) {\n            if (component_[root]!=-1) return;\n     \
    \       queue.clear(); queue.push_back(root);\n            component_[root]=up_[0][root]=root;\n\
    \            for (Id i=0;i<queue.size();++i) {\n                int u=queue[i];\n\
    \                for (Id j:adj[u]) {\n                    if (j==incoming[u])\
    \ continue;\n                    const auto& e=edges[j];\n                   \
    \ bool forward=e.a==u;\n                    int v=forward ? e.b:e.a;\n       \
    \             if (component_[v]!=-1) throw std::invalid_argument(\"tree lifting\
    \ input is not a forest\");\n                    component_[v]=root; up_[0][v]=u;\
    \ depth_[v]=depth_[u]+1;\n                    asc_[0][v]=forward ? e.b_to_a:e.a_to_b;\n\
    \                    desc_[0][v]=forward ? e.a_to_b:e.b_to_a;\n              \
    \      incoming[v]=j;\n                    queue.push_back(v);\n             \
    \   }\n            }\n        };\n        for (int root:preferred_roots) { check(root);\
    \ visit(root); }\n        for (int root=0;root<n;++root) visit(root);\n      \
    \  for (int k=1;k<levels;++k) for (int v=0;v<n;++v) {\n            int middle=up_[k-1][v];\n\
    \            up_[k][v]=up_[k-1][middle];\n            asc_[k][v]=op_(asc_[k-1][v],asc_[k-1][middle]);\n\
    \            desc_[k][v]=op_(desc_[k-1][middle],desc_[k-1][v]);\n        }\n \
    \   }\n\n    int depth(int v) const { check(v); return depth_[v]; }\n    int root(int\
    \ v) const { check(v); return component_[v]; }\n    int ancestor(int v,int k)\
    \ const {\n        check(v);\n        if (k<0) throw std::invalid_argument(\"\
    negative tree ancestor distance\");\n        if (k>depth_[v]) return -1;\n   \
    \     for (int i=0;k;++i,k>>=1) if (k&1) v=up_[i][v];\n        return v;\n   \
    \ }\n    int lca(int a,int b) const {\n        check(a); check(b);\n        if\
    \ (component_[a]!=component_[b]) return -1;\n        if (depth_[a]<depth_[b])\
    \ std::swap(a,b);\n        a=ancestor(a,depth_[a]-depth_[b]);\n        if (a==b)\
    \ return a;\n        for (int k=int(up_.size());k-->0;) if (up_[k][a]!=up_[k][b])\
    \ {\n            a=up_[k][a]; b=up_[k][b];\n        }\n        return up_[0][a];\n\
    \    }\n    int kth_on_path(int a,int b,int k) const {\n        if (k<0) throw\
    \ std::invalid_argument(\"negative path position\");\n        int w=lca(a,b);\n\
    \        if (w<0) return -1;\n        int x=depth_[a]-depth_[w],y=depth_[b]-depth_[w];\n\
    \        if (k>x+y) return -1;\n        return k<=x ? ancestor(a,k):ancestor(b,x+y-k);\n\
    \    }\n    std::optional<T> fold_up(int v,int k) const {\n        check(v);\n\
    \        if (k<0) throw std::invalid_argument(\"negative tree ancestor distance\"\
    );\n        if (k>depth_[v]) return std::nullopt;\n        T acc=one_;\n     \
    \   for (int i=0;k;++i,k>>=1) if (k&1) { acc=op_(acc,asc_[i][v]); v=up_[i][v];\
    \ }\n        return acc;\n    }\n    std::optional<T> fold(int a,int b) const\
    \ {\n        int w=lca(a,b);\n        if (w<0) return std::nullopt;\n        T\
    \ left=*fold_up(a,depth_[a]-depth_[w]),right=one_;\n        for (int i=0,k=depth_[b]-depth_[w];k;++i,k>>=1)\
    \ if (k&1) {\n            right=op_(desc_[i][b],right); b=up_[i][b];\n       \
    \ }\n        return op_(left,right);\n    }\n};\n\n} // namespace eez::daily\n\
    #line 4 \"daily/tree/TreePathIntersection.hpp\"\n#include <array>\n#include <cstdint>\n\
    #line 8 \"daily/tree/TreePathIntersection.hpp\"\n\nnamespace eez::daily {\n\n\
    // Endpoints are ordered along a -> b. A common singleton is returned twice.\n\
    template<class T,class Op>\nstd::optional<std::pair<int,int>> tree_path_intersection(\n\
    \    const TreePathLift<T,Op>& tree,int a,int b,int c,int d) {\n    const int\
    \ r=tree.root(a);\n    if (r!=tree.root(b) || r!=tree.root(c) || r!=tree.root(d))\
    \ return std::nullopt;\n    auto dist=[&](int x,int y) {\n        return std::int64_t(tree.depth(x))+tree.depth(y)-2LL*tree.depth(tree.lca(x,y));\n\
    \    };\n    const auto ab=dist(a,b),cd=dist(c,d);\n    std::array<int,10> candidate{a,b,c,d};\n\
    \    int k=4;\n    for (int i=0;i<4;++i)\n        for (int j=i+1;j<4;++j) candidate[k++]=tree.lca(candidate[i],candidate[j]);\n\
    \    int from=-1,to=-1;\n    std::int64_t lo=0,hi=0;\n    for (int v:candidate)\
    \ {\n        const auto av=dist(a,v);\n        if (av+dist(v,b)!=ab || dist(c,v)+dist(v,d)!=cd)\
    \ continue;\n        if (from==-1 || av<lo) { from=v; lo=av; }\n        if (to==-1\
    \ || av>hi) { to=v; hi=av; }\n    }\n    if (from==-1) return std::nullopt;\n\
    \    return std::pair{from,to};\n}\n}  // namespace eez::daily\n"
  code: "#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathIntersection.hpp\n\
    // https://28q.github.io/eezCPLibrary/daily/tree/TreePathIntersection.hpp.html\n\
    #include \"TreePathLift.hpp\"\n#include <array>\n#include <cstdint>\n#include\
    \ <optional>\n#include <utility>\n\nnamespace eez::daily {\n\n// Endpoints are\
    \ ordered along a -> b. A common singleton is returned twice.\ntemplate<class\
    \ T,class Op>\nstd::optional<std::pair<int,int>> tree_path_intersection(\n   \
    \ const TreePathLift<T,Op>& tree,int a,int b,int c,int d) {\n    const int r=tree.root(a);\n\
    \    if (r!=tree.root(b) || r!=tree.root(c) || r!=tree.root(d)) return std::nullopt;\n\
    \    auto dist=[&](int x,int y) {\n        return std::int64_t(tree.depth(x))+tree.depth(y)-2LL*tree.depth(tree.lca(x,y));\n\
    \    };\n    const auto ab=dist(a,b),cd=dist(c,d);\n    std::array<int,10> candidate{a,b,c,d};\n\
    \    int k=4;\n    for (int i=0;i<4;++i)\n        for (int j=i+1;j<4;++j) candidate[k++]=tree.lca(candidate[i],candidate[j]);\n\
    \    int from=-1,to=-1;\n    std::int64_t lo=0,hi=0;\n    for (int v:candidate)\
    \ {\n        const auto av=dist(a,v);\n        if (av+dist(v,b)!=ab || dist(c,v)+dist(v,d)!=cd)\
    \ continue;\n        if (from==-1 || av<lo) { from=v; lo=av; }\n        if (to==-1\
    \ || av>hi) { to=v; hi=av; }\n    }\n    if (from==-1) return std::nullopt;\n\
    \    return std::pair{from,to};\n}\n}  // namespace eez::daily\n"
  dependsOn:
  - daily/tree/TreePathLift.hpp
  isVerificationFile: false
  path: daily/tree/TreePathIntersection.hpp
  requiredBy:
  - tests/daily_graph_witnesses.cpp
  timestamp: '2026-12-21 16:47:17+09:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: daily/tree/TreePathIntersection.hpp
layout: document
title: "\u6728\u306E\u4E8C\u3064\u306E\u30D1\u30B9\u306E\u5171\u901A\u90E8\u5206"
---

根付き森上の二つの単純パスに対し、共通部分の両端の頂点を求める。

共通部分が 1 頂点なら両端に同じ頂点を返します。辺を共有しない場合でも、その一点を共有していれば共通部分です。
端点が同じパスはその頂点一つからなる。四端点が同じ連結成分にない、または二つのパスに共通頂点がない場合は `nullopt`。

## API

`tree_path_intersection(tree, a, b, c, d)` に構築済みの `TreePathLift` と端点を渡す。結果は `optional<pair<int,int>>` で、第一のパスを $a$ から $b$ に辿る順に返す。辺に付いたモノイド値は使わず、辺数でパス上の位置を判定する。四つの頂点番号はすべて有効であること。連結成分の不一致で早く返るため、後ろの頂点番号まで必ず検査する API ではない。

## 計算量

構築済みの索引に対する1回の照会は時間 $O(\log N)$（$N\ge1$）、追加領域 $O(1)$。連結成分が異なる場合は定数時間。4 端点とその各対の LCA から候補を列挙し、両パスに乗るもののうち第一のパスで最初と最後の頂点を選ぶ。

頂点数 $1$ 以下では、構築と有効な各操作の時間・領域は定数。

```cpp
#include "daily/tree/TreePathIntersection.hpp"
int main() {
    auto op = [](int,int){return 0;};
    using T = eez::daily::TreePathLift<int,decltype(op)>;
    std::vector<T::Edge> e = { {0,1,0,0},{1,2,0,0},{1,3,0,0}};
    T t(4,e,0,op);
    return eez::daily::tree_path_intersection(t,2,0,3,2) != std::pair{2,1};
}
```
